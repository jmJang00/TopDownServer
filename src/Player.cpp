#include "pch.h"
#include <stdio.h>
#include <map>
#include <vector>
#include <JCore/CTlsMemoryPool.h>
#include <JCore/Profiler.h>
#include <JNet/CContentManager.h>
#include "Player.h"
#include "CTopDownServer.h"
#include "LogTag.h"
#include "CEntity.h"
#include "CEntityManager.h"
#include "Character.h"
#include "AccountManager.h"
#include "Proxy.h"
#include "CMatchContent.h"
#include "CChatContent.h"
#include "GameDBTask.h"
#include "AccountDBTask.h"

Player::Player()
	: sessionId(CSession::INVALID_SESSION_ID)
	, updateTime(0)
	, accountNo(-1)
	, _server(nullptr)
	, _refCnt(0)
	, _accountMng(nullptr)
	, matchInfo({ FContentHandle::INVALID_HANDLE, false })
	, pendingSessionId(CSession::INVALID_SESSION_ID)
	, _type(EPlayerType::None)
	, exp(0)
	, level(0)
	, isDummy(false)
	, netState(PLAYER_DISCONNECTED)
	, matchState(EMatchState::NONE)
#ifdef PLAYER_DEBUG
	, _stateHistory()
#endif
{
}

Player::~Player()
{

}

void Player::OnLoginCompleted()
{
	if (_type == EPlayerType::Game)
	{
		EMatchState prev;
		if (TRANSIT_STATE(this, matchState, prev, EMatchState::REJOINING, EMatchState::IN_GAME))
		{
			bool success = matchInfo.lastContent != FContentHandle::NONE;
			if (_server->ContentMng()->MoveTo(sessionId, _server->MatchContent()->GetHandle()))
			{
				_server->GetProxy()->S_ResLoginGameServer(sessionId, true, {(int)accountNo, nickname, level });
			}
			else
			{
				ELOGA(L"Content", L"Not Expected State");
				matchState.PrintHistory();
				_server->Disconnect(sessionId);
				return;
			}
		}
		else
		{
			if (TRANSIT_STATE(this, matchState, prev, EMatchState::IN_LOBBY, EMatchState::IN_LOBBY, EMatchState::NONE))
			{
				if (prev == EMatchState::NONE && !LoadData())
				{
					ELOGA(L"Content", L"Failed to Load Data From DB");
					_server->Disconnect(sessionId);
					return;
				}
			}
			else
			{
				ELOGA(L"Content", L"Not Expected State");
				matchState.PrintHistory();
				_server->Disconnect(sessionId);
				return;
			}

			_server->GetProxy()->S_ResLoginGameServer(sessionId, true, {(int)accountNo, nickname, level });
		}
	}
	else if (_type == EPlayerType::Chat)
	{
		if (_server->ContentMng()->MoveTo(sessionId, _server->ChatContent()->GetHandle()))
		{
			_server->GetProxy()->S_ResLoginChatServer(sessionId, true);
		}
	}
}

int Player::GetLevel()
{
	return level;
}

void Player::AddExp(int gainedExp)
{
	exp += gainedExp;
	level = exp / 500;
	_server->GameDB()->PushTask(0, IDBTask::CreateTask<ModifyExpAndLevelTask>(this, exp, level));
}

bool Player::LoadData()
{
	// 존재하는지 확인겸 데이터 읽어오기
	GetAccountTaskSync getAccount(this);
	_server->GameDB()->PushTaskSync(0, &getAccount);
	if (getAccount._result == EDBResult::EMPTY)
	{
		// 닉네임 얻어오기
		CheckAccountTaskSync checkAccount(this);
		_server->AccountDB()->Enable();
		_server->AccountDB()->PushTaskSync(&checkAccount);
		if (checkAccount._result != EDBResult::SUCCESS)
		{
			return false;
		}

		// 어카운트 생성
		CreateAccountTaskSync createAccount(this);
		_server->GameDB()->PushTaskSync(0, &createAccount);
		if (createAccount._result != EDBResult::SUCCESS)
		{
			// 다시 읽어오기
			GetAccountTaskSync regetAccount(this);
			_server->GameDB()->PushTaskSync(0, &regetAccount);
			if (regetAccount._result != EDBResult::SUCCESS)
			{
				return false;
			}
		}
	}
	else if (getAccount._result != EDBResult::SUCCESS)
	{
		return false;
	}

	return true;
}

void Player::Reset(FSessionId id, CTopDownServer* server)
{
	ENetworkState prev;
	if (!TRANSIT_STATE(this, netState, prev, ENetworkState::PLAYER_CONNECTED, 
		ENetworkState::PLAYER_DISCONNECTED))
	{
		CRASH(true);
	}

	sessionId = id;
	pendingSessionId = CSession::INVALID_SESSION_ID;
	_refCnt = 0x00000001;
	updateTime = timeGetTime();
	_server = server;
	matchInfo.lastContent = FContentHandle::NONE;
	matchInfo.returnToLobby = false;
	_type = EPlayerType::None;
}

void Player::Clear()
{
	matchState.SetState(EMatchState::NONE);
	sessionId = CSession::INVALID_SESSION_ID;
	accountNo = -1;
}

int Player::GetMMR()
{
	return level;
}

void Player::CheckTimeout(unsigned int current, unsigned int timeout)
{
	if (current - updateTime > timeout)
	{
		DLOGA(AppLog::Content, L"Disconnected by timeout lastRecvTime:%d currentTime:%d\n", updateTime, current);
		_server->Disconnect(sessionId);
	}
}

void Player::UpdateHeartBeat()
{
	updateTime = timeGetTime();
}

void Player::SetLoginInfo(AccountManager* mng, EPlayerType type, int accountNo_)
{
	_accountMng = mng;
	_type = type;
	accountNo = accountNo_;
}

bool Player::AddRef()
{
	long refcnt = ++_refCnt;
	if (refcnt & 0x80000000)
	{
		DLOGA(AppLog::Player, L"Player Addref Fail, accountNo:%d, refcnt:%08X", accountNo, refcnt);
		Release();
		return false;
	}

	DLOGA(AppLog::Player, L"Player Addref, accountNo:%d, refcnt:%08X", accountNo, refcnt);

	return true;
}


bool Player::Release()
{
	long refcnt = --_refCnt;
	if (refcnt == 0)
	{
		long expected = 0;
		if (_refCnt.compare_exchange_strong(expected, 0x80000000))
		{
			AccountManager::RemovePlayer(this);
			return true;
		}
	}

	DLOGA(AppLog::Player, L"Player Release, accountNo:%d, refcnt:%08X", accountNo, refcnt);

	return false;
}

