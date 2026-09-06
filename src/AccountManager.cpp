#include "pch.h"
#include "AccountManager.h"
#include "CTopDownServer.h"
#include "LogTag.h"

//#define NODEBUG
#ifdef NODEBUG
#undef DLOGA
#define DLOGA(type, format, ...) 
#endif

CFreeList<Player> AccountManager::_pool("Player", false);
std::array<player_session_map, AccountManager::SESSION_SHARD> AccountManager::_sessions;
std::unique_ptr<std::array<CRWLock, AccountManager::SESSION_SHARD>> 
AccountManager::_sessionsLock = std::make_unique<std::array<CRWLock, AccountManager::SESSION_SHARD>>();

AccountManager::AccountManager(EPlayerType type, CTopDownServer* obj, int numShards)
{
	_type = type;
	_server = obj;
	_numLoginPlayers = 0;
	_accounts.resize(numShards);
	_accountsLock = new CRWLock[numShards];
	_numShards = numShards;
}

AccountManager::~AccountManager()
{
	delete[] _accountsLock;
}

Player* AccountManager::FindByAccountNo(long long accountNo, bool addref, bool noLock)
{
	player_account_map* accountMap;
	LockType lockFlag = ReadLock;
	if (noLock)
	{
		lockFlag = None;
	}

	auto& lock = GetAccountMap(lockFlag, accountNo, &accountMap);
	player_account_map::iterator iter = accountMap->find(accountNo);
	Player* player = nullptr;
	if (iter != accountMap->end())
	{
		player = iter->second;
		if (addref && !player->AddRef())
		{
			player = nullptr;
		}
	}

	Unlock(lockFlag, lock);

	return player;
}

Player* AccountManager::CreatePlayer(FSessionId sessionId, CTopDownServer* server)
{
	Player* player = Alloc();
	player->ReconnectLock();
	player->Reset(sessionId, server);
	player->ReconnectUnlock();

	player_session_map* sessionMap;
	CRWLock& lock = GetSessionMap(WriteLock, sessionId, &sessionMap);
	sessionMap->insert({ sessionId.total, player });
	Unlock(WriteLock, lock);

	return player;
}

bool AccountManager::AddLoginPlayer(Player* player, int accountNo_)
{
	if (player->IsLoggedIn())
	{
		DLOGA(AppLog::Content, L"Player already is logged in");
		return false;
	}

	player_account_map* accountMap;
	LockType lockFlag = WriteLock;

	auto& lock = GetAccountMap(lockFlag, accountNo_, &accountMap);
	std::pair<player_account_map::iterator, bool> pair = accountMap->insert({ accountNo_, player });
	if (!pair.second)
	{
		player_account_map::iterator iter = pair.first;
		Player* originPlayer = iter->second;

		Unlock(lockFlag, lock);

		// 같은 세션이 보낸 중복 로그인
		if (player == originPlayer)
		{
			return false;
		}

		// AddLoginPlayer와 RemoveLoginPlayer 사이의 동시성을 해결
		// originPlayer의 AddRef는 임시 보호 목적만이 아니라
		// player가 소유하던 세션의 참조를 originPlayer로 이전하기 위한 것이다.
		// 따라서 originPlayer에 대한 Release는 수행하지 않는다.
		if (!originPlayer->AddRef())
		{
			DLOGA(AppLog::Content, L"Retry Login, accountNo:%d playerSessionID:%016llX", 
				accountNo_, player->sessionId.total);
			// 이미 제거된 경우로 어카운트 맵에서 제거되어 해제된 경우로 다시 시도
			return AddLoginPlayer(player, accountNo_);
		}

		originPlayer->ReconnectLock();
		if (originPlayer->accountNo != accountNo_)
		{
			DLOGA(AppLog::Content, L"Retry Login, accountNo:%d originPlayerAccountNo:%d", 
				accountNo_, originPlayer->accountNo);
			originPlayer->ReconnectUnlock();
			originPlayer->Release();
			// 플레이어가 재활용된 경우로 다시 시도
			return AddLoginPlayer(player, accountNo_);
		}

		// 세션 아이디를 캡쳐
		FSessionId pendingSessionId = originPlayer->pendingSessionId;
		FSessionId originSessionId = originPlayer->sessionId;
		FSessionId currentSessionId = player->sessionId;

		// 세션을 무조건 설정
		CSession* session = _server->GetSession(currentSessionId);
		// 무조건 성공해야 함, OnRelease에서 호출하면 안 됨
		// OnAccept나 OnRecv에서는 무조건 수명이 보장됨
		// 이전에 GetSession에 있던 invalid 체크 구문을 제거함
		// 디스커넥트 되어도 아직 해제 되지 않은 상태라면 접근 가능하도록
		// 현재 플레이어 맵을 제거해서 이미 남아있는 플레이어와 연결되기 전에 또 다른 패킷을 받는 걸 방지
		// 세션의 플레이어 유저 포인터는 그대로 남아있음 중간에 연결이 끊긴다면 일반적인 
		// OnRelease 경로를 통해 정리
		session->_userData = originPlayer;
		_server->FreeSession(session);

		// 원본 플레이어 객체의 세션의 생존 여부를 확인
		bool canRebind = true;
		ENetworkState prev;
		if (TRANSIT_STATE(originPlayer, netState, prev, PLAYER_CONNECTED, PLAYER_DISCONNECTED))
		{
			originPlayer->sessionId = currentSessionId;
			DLOGA(AppLog::Content, L"Has Rebinded, accountNo:%d originSessionID:%016llX sessionID:%016llX", 
				accountNo_, originSessionId.total, currentSessionId.total);
			originPlayer->OnLoginCompleted();
		}
		else
		{
			canRebind = false;
			if (TRANSIT_STATE(originPlayer, netState, prev, PLAYER_WAITING_RECONNECT, 
				PLAYER_CONNECTED, PLAYER_WAITING_RECONNECT))
			{
				originPlayer->pendingSessionId = currentSessionId;
				DLOGA(AppLog::Content, L"Will Rebind, accountNo:%d originSessionID:%016llX sessionID:%016llX",
					accountNo_, originSessionId.total, currentSessionId.total);
			}
			else
			{
				CRASH(true);
			}
		}

		originPlayer->ReconnectUnlock();

		// 이전 로그인 대기 세션을 끊음
		// 항상 마지막으로 로그인 인증을 받은 세션이 승계 권한을 가진다
		if (pendingSessionId != CSession::INVALID_SESSION_ID)
		{
			DLOGA(AppLog::Content, L"Disconnect By Another Relogin, accountNo:%d pendingSessionID:%016llX", 
				accountNo_, pendingSessionId.total);
			_server->Disconnect(pendingSessionId);
		}

		// 현재 세션 id를 바꿨기 때문에 기존 객체에 OnRelease가 호출되지 않음
		// 따라서 여기서 현재 플레이어를 release 해준다
		// 세션 아이디 맵에 추가된 건 이미 제거됨
		if (TRANSIT_STATE(player, netState, prev, PLAYER_DISCONNECTED, PLAYER_CONNECTED))
		{
			player->Release();
		}
		else
		{
			CRASH(true);
		}

		if (!canRebind)
		{
			// 원본 세션을 끊어준다
			// 원본 세션이 살아있기 때문에 이미 원본 세션이 카운트 1을 보유하고 있고 
			// Transfer 단계에서 해당 카운트를 그대로 유지하기 때문에 릴리즈를 해줄 수 있다
			// OnRelease에서 id가 다르기 때문에 내가 카운트를 내려줄 수 없음
			// 그래서 여기서 내려야 함
			originPlayer->Release();
			DLOGA(AppLog::Content, L"Disconnect By Relogin, accountNo:%d originSessionID:%016llX sessionID:%016llX", 
				accountNo_, originPlayer->sessionId.total, player->sessionId.total);
			_server->Disconnect(originSessionId);
		}
	}
	else
	{
		InterlockedIncrement(&_numLoginPlayers);
		player->SetLoginInfo(this, _type, accountNo_);
		DLOGA(AppLog::Content, L"Login Success, accountNo:%d sessionID:%016llX", accountNo_, player->sessionId.total);
		player->OnLoginCompleted();
		Unlock(lockFlag, lock);
	}

	return true;
}

void AccountManager::CheckTimeoutPlayer(unsigned int current)
{
	for (int i = 0; i < SESSION_SHARD; i++)
	{
		(*_sessionsLock)[i].SharedLock();
		for (auto& iter : _sessions[i])
		{
			Player* player = iter.second;
			if (player->IsLoggedIn())
			{
				player->ReconnectLock();
				player->CheckTimeout(current, TimeoutAuth);
				player->ReconnectUnlock();
			}
			else
			{
				player->ReconnectLock();
				player->CheckTimeout(current, TimeoutNotAuth);
				player->ReconnectUnlock();
			}
		}
		(*_sessionsLock)[i].SharedUnlock();
	}
}

CRWLock& AccountManager::GetSessionMap(LockType type, FSessionId sessionId, player_session_map** outMap)
{
	unsigned int idx = sessionId.internal.idx % SESSION_SHARD;
	CRWLock& lock = (*_sessionsLock)[idx];
	*outMap = &_sessions[idx];
	switch (type)
	{
	case WriteLock:
		lock.ExclusiveLock();
		break;
	case ReadLock:
		lock.SharedLock();
		break;
	case None:
		break;
	default:
		CRASH(true);
		break;
	}

	return lock;
}

CRWLock& AccountManager::GetAccountMap(LockType type, long long accountNo, player_account_map** outMap)
{
	unsigned int idx = _accountNoHasher(accountNo) % _numShards;
	CRWLock& lock = _accountsLock[idx];
	*outMap = &_accounts[idx];
	switch (type)
	{
	case WriteLock:
		lock.ExclusiveLock();
		break;
	case ReadLock:
		lock.SharedLock();
		break;
	case None:
		break;
	default:
		CRASH(true);
		break;
	}

	return lock;
}

void AccountManager::Unlock(LockType type, CRWLock& lock)
{
	switch (type)
	{
	case WriteLock:
		lock.ExclusiveUnlock();
		break;
	case ReadLock:
		lock.SharedUnlock();
		break;
	case None:
		break;
	default:
		CRASH(true);
		break;
	}
}


bool AccountManager::RemoveLoginPlayer(long long accountNo)
{
	if (accountNo != -1)
	{
		player_account_map* accountMap;
		LockType lockFlag = WriteLock;

		auto& lock = GetAccountMap(lockFlag, accountNo, &accountMap);
		if (accountMap->erase(accountNo) > 0)
		{
			InterlockedDecrement(&_numLoginPlayers);
		}

		Unlock(lockFlag, lock);
	}

	return true;
}

void AccountManager::TransferPlayer(Player* player, FSessionId sessionId)
{
	if (!player->AddRef())
	{
		return;
	}

	player->ReconnectLock();
	if (player->sessionId != sessionId)
	{
		// 플레이어에 접근할 수 없다
		player->ReconnectUnlock();
		player->Release();
		return;
	}

	// 내가 소유한 플레이어라는게 확정됨
	// 참조용 카운트를 다시 내림
	player->Release();

	if (!player->IsLoggedIn())
	{
		ENetworkState prev;
		if (TRANSIT_STATE(player, netState, prev, PLAYER_DISCONNECTED, PLAYER_CONNECTED))
		{
			DLOGA(AppLog::Content, L"Release Not Logined Player, sessionID:%016llX playerSessionID:%016llX",
				sessionId.total, player->sessionId.total);
			// 로그인이 없었다면 애초에 승계될 이유가 없다
			player->ReconnectUnlock();
			// 해제용 릴리즈
			player->Release();
		}
		else
		{
			CRASH(true);
		}

		return;
	}

	FSessionId pendingSessionId = player->pendingSessionId;
	FSessionId originSessionId = player->sessionId;
	if (pendingSessionId == CSession::INVALID_SESSION_ID)
	{
		ENetworkState prev;
		if (TRANSIT_STATE(player, netState, prev, PLAYER_DISCONNECTED, PLAYER_CONNECTED, PLAYER_DISCONNECTED))
		{
			DLOGA(AppLog::Content, L"Release Logined Player, accountNo:%d sessionID:%016llX playerSessionID:%016llX",
				player->accountNo, sessionId.total, player->sessionId.total);
			player->ReconnectUnlock();
			// 해제용 릴리즈
			player->Release();
		}
		else
		{
			CRASH(true);
		}

		return;
	}

	CSession* session = _server->GetSession(pendingSessionId);
	if (session == nullptr)
	{
		ENetworkState prev;
		if (TRANSIT_STATE(player, netState, prev, PLAYER_DISCONNECTED, PLAYER_WAITING_RECONNECT))
		{
			DLOGA(AppLog::Content, L"Transfer Fail By GetSession Fail, accountNo:%d sessionID:%016llX playerSessionID:%016llX pendingSessionId:%016llx",
				player->accountNo, sessionId.total, player->sessionId.total, pendingSessionId.total);
			player->ReconnectUnlock();

			// 해제용 릴리즈
			player->Release();
		}
		else
		{
			CRASH(true);
		}
	}
	else
	{
		ENetworkState prev;
		if (TRANSIT_STATE(player, netState, prev, PLAYER_CONNECTED, PLAYER_WAITING_RECONNECT))
		{
			DLOGA(AppLog::Content, L"Transfer Success, accountNo:%d sessionID:%016llX playerSessionID:%016llX pendingSessionID:%016llX",
				player->accountNo, sessionId.total, player->sessionId.total, pendingSessionId.total);
			player->sessionId = pendingSessionId;
			player->pendingSessionId = CSession::INVALID_SESSION_ID;

			player->OnLoginCompleted();
			player->ReconnectUnlock();
			_server->FreeSession(session);
		}
		else
		{
			CRASH(true);
		}
	}
}

void AccountManager::RemovePlayer(Player* player)
{
	AccountManager* accountMng = player->GetOwner();
	if (accountMng)
	{
		DLOGA(AppLog::Content, L"Player Remove, accountNo:%d playerSessionID:%016llX pendingSessionID:%016llX",
			player->accountNo, player->sessionId.total, player->pendingSessionId.total);
		accountMng->RemoveLoginPlayer(player->accountNo);
	}
	player_session_map* sessionMap;
	CRWLock& lock = GetSessionMap(WriteLock, player->sessionId, &sessionMap);
	sessionMap->erase(player->sessionId.total);
	Unlock(WriteLock, lock);
	player->ReconnectLock();
	player->Clear();
	player->ReconnectUnlock();
	AccountManager::Free(player);
}

void AccountManager::Clear()
{
	for (int i = 0; i < _numShards; i++)
	{
		_accountsLock[i].ExclusiveLock();
		_accounts[i].clear();
		_accountsLock[i].ExclusiveUnlock();
	}

	InterlockedExchange(&_numLoginPlayers, 0);
}

Player* AccountManager::Alloc()
{
	return _pool.Alloc();
}

void AccountManager::Free(Player* player)
{
	_pool.Free(player);
}
