#include "pch.h"
#include <algorithm>
#include <JCore/DebugTypeRegistry.h>
#include <JNet/CPacket.h>
#include <JNet/CContentManager.h>
#include "CTopDownServer.h"
#include "CGameContent.h"
#include "Player.h"
#include "PacketManager.h"
#include "PH_GameContent.h"
#include "CEntityManager.h"
#include "Proxy.h"
#include "CTickScheduler.h"
#include "GridMap.h"
#include "Character.h"
#include "CollisionManager.h"
#include "CBullet.h"
#include "CMatchContent.h"
#include "CJPS.h"
#include "CChest.h"
#include "CItem.h"
#include "CSectorManager.h"
#include "CSpawnManager.h"
#include "Packet.h"
#include "Vector.h"

CFreeList<CGamePlayer> CGameContent::_gamePlayerPool("GamePlayer", true);

CGameContent::CGameContent(CMatchContent* match, CTopDownServer* server, int frameRate)
	: CContent(server, 1000 / frameRate, false)
	, _metrics()
	, _server(server)
	, _endReason(EGameEndReason::None)
{
	_packet = new PacketManager();
	_proxy = server->GetProxy();
	_collision = new CollisionManager();
	_grid = new GridMap();
	if (!_grid->Load("Data/GridMap.bytes"))
	{
		ELOGA(L"Content", L"Load GridMap Failed!!!");
	}
	_collision->Initialize(_grid);
	_entity = new CEntityManager(this);
	_sector = new CSectorManager(_proxy, _server, _entity);
	_packet->Attach(new PH_GameContent(this, _server, _sector));
	_tickScheduler = new CTickScheduler(this, _collision, _sector, frameRate);
	_pathFinder = new CJPS(_grid->GetCollisionMap().data(), _grid->GetWidth(), _grid->GetHeight());
	_spawn = new CSpawnManager(this);
	_loop = 0;
	_stateElapsedTime = 0;
	_match = match;
	_state = RoomState::None;
}

CGameContent::~CGameContent()
{
	delete _sector;
	delete _grid;
	delete _packet;
	delete _tickScheduler;
	delete _collision;
	delete _pathFinder;
	delete _entity;
}

void CGameContent::OnCollectExternal()
{
	_metrics.loop = InterlockedExchange(&_loop, 0);
}

void CGameContent::OnPrintExternal(CMonitorTable* table)
{
	table->PrintColumnFormat(2, L"Game Loop: %d", _metrics.loop);
	table->PrintColumnFormat(2, L"Tick: %d", _tickScheduler->GetCurrentTick());
	table->PrintColumnFormat(2, L"Player: %d", _playersBySessionId.size());
}

std::vector<FSessionId>& CGameContent::GetPlayerSessionIds()
{
	return _sessionIdBuf;
}

CGamePlayer* CGameContent::FindPlayer(FSessionId sessionId)
{
	auto it = _playersBySessionId.find(sessionId);
	if (it != _playersBySessionId.end())
	{
		return it->second;
	}
	return nullptr;
}

void CGameContent::TickWaitingPlayers(int deltaTime)
{
	_stateElapsedTime += deltaTime;

	// 약간 기다려주는 시간
	if (_stateElapsedTime > 5000 || _playersBySessionId.size() == _playersByAccountNo.size())
	{
		_stateElapsedTime = 0;

		DLOGA(AppLog::Content, L"Game Content Match Success");

		_state = RoomState::Loading;
	}
}

void CGameContent::TickLoading(int deltaTime)
{
	if (CheckGameEnd())
	{
		DLOGA(AppLog::Content, L"Game Content End Game while tick loading, cause there is no session %d", (int)_playersBySessionId.size());
		EndGame();
		return;
	}

	_stateElapsedTime += deltaTime;

	int cnt = 0;
	for (auto iter : _playersByAccountNo)
	{
		CGamePlayer* player = iter.second;
		if (player->ready)
		{
			cnt++;
		}
	}

	if (cnt != _playersByAccountNo.size())
	{
		if (_stateElapsedTime < 20000)
			return;

		_stateElapsedTime = 0;
		DLOGA(AppLog::Content, L"Game Content End Game While Tick Loading Cause Ready Time Limit");
		EndGame();
		return;
	}

	// 로딩에 쓴 시간이 무기 선택 시간에서 빠지지 않게 다시 센다
	_stateElapsedTime = 0;
	_state = RoomState::WeaponSelect;
}

void CGameContent::TickWeaponSelect(int deltaTime)
{
	_stateElapsedTime += deltaTime;

	bool allReady = true;
	for (auto iter : _playersByAccountNo)
	{
		CGamePlayer* player = iter.second;
		if (!player->weaponSelected)
		{
			allReady = false;
			break;
		}
	}

	if (allReady || _stateElapsedTime > 10000)
	{
		_stateElapsedTime = 0;

		BeginGame(_tickScheduler->GetCurrentTick());
	}
}

void CGameContent::TickPlaying(int deltaTime)
{
	if (CheckGameEnd())
	{
		EndGame();
		return;
	}

	_stateElapsedTime += deltaTime;
	_spawn->Update();
	_tickScheduler->UpdateEntity();
	_tickScheduler->UpdateSector();
	_entity->FlushRemove();
	int serverTick = _tickScheduler->GetServerTick();
	if (serverTick % 5 == 0)
	{
		for (auto kv : _playersBySessionId)
		{
			CGamePlayer* player = kv.second;
			_proxy->S_TickSync(player->GetSessionId(), serverTick);
		}
	}
}

void CGameContent::TickClosing(int deltaTime)
{
	_entity->FlushRemove();
	_stateElapsedTime += deltaTime;
	if (_entity->GetSize() != 0)
	{
		return;
	}

	if (_stateElapsedTime > 30000 && _playersBySessionId.size() > 0)
	{
		for (auto it : _playersByAccountNo)
		{
			CGamePlayer* gamePlayer = it.second;
			Player* player = gamePlayer->player;
			if (gamePlayer->connected && player->matchState.GetState() == EMatchState::IN_GAME)
			{
				DLOGA(AppLog::Content, L"Game Content Kick Player %d To Lobby", player->accountNo);
				QuitGame(gamePlayer);
			}
		}
	}

	if (_playersBySessionId.size() == 0)
	{
		_state = RoomState::Finished;
		_stateElapsedTime = 0;
		DLOGA(AppLog::Content, L"Game Content Confirm No Entity, Request Delete");
		_match->EndGameExternal(this);
	}
}

void CGameContent::BeginGame(int tick)
{
	_proxy->S_GameStart(_sessionIdBuf.data(), _sessionIdBuf.size(), true, tick);

    _state = RoomState::Playing;

	_spawn->InitializeGame();

	for (int i = 0; i < 5; i++)
	{
		_spawn->SpawnEnemy(tick, _spawn->GetRandomWayPoint(), WeaponType::Rifle);
	}

	for (int i = 0; i < 5; i++)
	{
		_spawn->SpawnEnemy(tick, _spawn->GetRandomWayPoint(), WeaponType::Laser);
	}

	for (auto& it : _playersBySessionId)
	{
		CGamePlayer* gamePlayer = it.second;
		Character* ch = _spawn->SpawnPlayer(tick, gamePlayer, 
			_spawn->GetRandomPlayerSpawnPoint(2.0f), gamePlayer->weapon);
	}
}

void CGameContent::EndGame()
{
	_state = RoomState::Closing;
	int tick = _tickScheduler->GetCurrentTick();
	_spawn->DespawnAll(tick);

	for (auto player : _playersBySessionId)
	{
		CGamePlayer* gamePlayer = player.second;
		gamePlayer->exp += 20;
		if (_endReason == EGameEndReason::AllEnemyDead && gamePlayer->rank == 0)
		{
			gamePlayer->isWinner = true;
		}

		if (gamePlayer->connected)
		{
			gamePlayer->player->AddExp(gamePlayer->exp);
		}
	}

	DLOGA(AppLog::Content, L"Game Content End Game");
	_stateElapsedTime = 0;
	NotifyGameEndResults(true);
	NotifyGameEndResults(false);
}

void CGameContent::ReturnToLobby(CGamePlayer* gamePlayer)
{
	Player* player = gamePlayer->player;
	EMatchState prev;
	if (TRANSIT_STATE(player, matchState, prev, EMatchState::IN_LOBBY,
		EMatchState::REJOINING, EMatchState::REJOINING_MATCH_PENDING, EMatchState::IN_GAME))
	{
		if (prev == EMatchState::REJOINING_MATCH_PENDING)
		{
			DLOGA(L"Content", L"Game Match Found Fail");
			_proxy->S_MatchFound(player->sessionId, false);
		}

		// conntected 플래그 때문에 GetSessionId가 Invalid값이 나올 수 있어서 직접 접근
		_server->ContentMng()->MoveTo(player->sessionId, FContentHandle::NONE);
	}
	else
	{
		DLOGA(L"Content", L"Not Expected State");
		player->matchState.PrintHistory();
	}
}

void CGameContent::QuitGame(CGamePlayer* gamePlayer)
{
	Player* player = gamePlayer->player;
	EMatchState prev;
	if (TRANSIT_STATE(player, matchState, prev, EMatchState::QUIT_GAME, EMatchState::IN_GAME))
	{
		// conntected 플래그 때문에 GetSessionId가 Invalid값이 나올 수 있어서 직접 접근
		_server->ContentMng()->MoveTo(player->sessionId, FContentHandle::NONE);
	}
	else
	{
		DLOGA(L"Content", L"Not Expected State");
		player->matchState.PrintHistory();
	}
}

bool CGameContent::NotifyGameEndResults(bool winState)
{
	CPacket* packet = CPacket::Alloc(false);
	*packet << (unsigned short)PacketType::S_GAME_END;
	*packet << winState;
	*packet << (unsigned short)_playersBySessionId.size();
	for (auto it : _playersBySessionId)
	{
		CGamePlayer* player = it.second;
		*packet << player->accountNo;
		*packet << player->score;
		*packet << player->exp;
		*packet << player->kill;
	}

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();
	for (const auto& iter : _playersByAccountNo)
	{
		CGamePlayer* player = iter.second;
		if (player->connected && player->isWinner == winState)
		{
			_server->SendPacket(player->GetSessionId(), packet->GetPacketBuffer());
		}
	}

	DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));

	CPacket::Free(packet);

	return true;
}

int CGameContent::GetCurrentTick()
{
	return _tickScheduler->GetCurrentTick();
}

int CGameContent::GetNextTick()
{
	return _tickScheduler->GetNextTick();
}

float CGameContent::GetDeltaTime()
{
	return _tickScheduler->GetDeltaTime();
}

bool CGameContent::CheckGameEnd()
{
	if (_playersBySessionId.size() == 0)
	{
		_endReason = EGameEndReason::NoPlayer;
		return true;
	}

	if (_state == RoomState::Playing && _entity->GetEntityCount(EEntityType::Enemy) == 0)
	{
		_endReason = EGameEndReason::AllEnemyDead;
		return true;
	}

	if (_state == RoomState::Playing && _entity->GetEntityCount(EEntityType::Player) == 0)
	{
		_endReason = EGameEndReason::AllPlayerDead;
		return true;
	}

	if (_state == RoomState::Playing && _stateElapsedTime > 600'000)
	{
		_endReason = EGameEndReason::TimeOver;
		return true;
	}

    return false;
}

void CGameContent::OnTick(int deltaTime)
{
	++_loop;

	_tickScheduler->Tick();

	switch (_state)
    {
	case RoomState::WaitingPlayers:
		TickWaitingPlayers(deltaTime);
		break;
    case RoomState::Loading:
        TickLoading(deltaTime);
        break;
    case RoomState::WeaponSelect:
        TickWeaponSelect(deltaTime);
        break;
    case RoomState::Playing:
        TickPlaying(deltaTime);
        break;
	case RoomState::Closing:
		TickClosing(deltaTime);
		break;
	case RoomState::Finished:
		break;
    }
}

void CGameContent::OnRegister()
{
	_loop = 0;
	_stateElapsedTime = 0;
	_tickScheduler->Clear();
	_state = RoomState::WaitingPlayers;
	_metrics.loop = 0;
	_entity->ResetId();
	_endReason = EGameEndReason::None;
	CRASH(_collision->GetObjectsCount() != 0);
	CRASH(_entity->GetSize() != 0);
	CRASH(_playersBySessionId.size() != 0);
	// 외부에서 설정해주는 정보
	//CRASH(_playersByAccountNo.size() != 0);
	DLOGA(AppLog::Content, L"Game Content Registered");
}

void CGameContent::OnUnregister()
{
	_sessionIdBuf.clear();
	_playersBySessionId.clear();
	_state = RoomState::None;
	// 외부에서 해제해주는 정보
	// _playersByAccountNo.clear();
	DLOGA(AppLog::Content, L"Game Content Unregistered");
}

void CGameContent::OnRecv(FSessionId sessionId, CPacketView* packet)
{
	unsigned short type;
	*packet >> type;

	if (!_packet->PacketProc((PacketType)type, packet, sessionId))
	{
		DLOGA(AppLog::Content, L"Game Invalid packet type %d", type);
		_server->Disconnect(sessionId);
	}
}

void CGameContent::OnPendingRecv(FSessionId sessionId, CPacketView* packet)
{
	unsigned short type;
	*packet >> type;

	DLOGA(AppLog::Content, L"Game Pending packet type %d", type);

	if (!_packet->PacketProc((PacketType)type, packet, sessionId))
	{
		DLOGA(AppLog::Content, L"Game Invalid packet type %d", type);
		_server->Disconnect(sessionId);
	}
}

void CGameContent::OnEnter(FSessionId sessionId, void* userData)
{
	Player* player = (Player*)userData;
    DLOGA(AppLog::Content, L"Game Content Player Enter, "
		"sessionId:%016llX", sessionId.total);

	CGamePlayer* gamePlayer = nullptr;

	auto it = _playersByAccountNo.find(player->accountNo);
	if (it == _playersByAccountNo.end())
	{
		DLOGA(AppLog::Content, L"Game Content Unregistered Player, "
			"sessionId:%016llX, accountNo:%d", 
			sessionId.total, player->accountNo);
		_server->Disconnect(sessionId);
	}
	else
	{
		gamePlayer = it->second;
		if (_state == RoomState::Closing || _state == RoomState::Finished)
		{
			// 이건 재접속이므로 다시 로비로 돌려보낸다
			ReturnToLobby(gamePlayer);
		}
		else
		{
			if (gamePlayer->removed)
			{
				DLOGA(AppLog::Content, L"Game Content Unregistered Player, "
					"sessionId:%016llX, accountNo:%d",
					sessionId.total, player->accountNo);
				_server->Disconnect(sessionId);
				return;
			}

			EMatchState prev;
			if (TRANSIT_STATE(player, matchState, prev, EMatchState::IN_GAME, 
				EMatchState::REJOINING, EMatchState::REJOINING_MATCH_PENDING, EMatchState::IN_GAME))
			{
				// 연결 플래그 설정은 Ready 패킷을 보낸 이후로 미루기
				// 그 전까지는 GetSessionId로 보내면 안 됨
				//gamePlayer->connected = true;
				_proxy->S_MatchFound(sessionId, true);
				_playersBySessionId.insert({ sessionId, gamePlayer });
				_sessionIdBuf.push_back(sessionId);
				_proxy->S_NtfAccountInfo(sessionId, { _accountBuffer.data(), (int)_accountBuffer.size() });
			}
			else
			{
				ELOGA(L"Content", L"Not Expected State");
				player->matchState.PrintHistory();
			}
		}
	}
}

void CGameContent::OnLeave(FSessionId sessionId, void*& userData)
{
	Player* player = (Player*)userData;

    DLOGA(AppLog::Content, L"Game Content Player Leave %016llX", sessionId.total);

	CGamePlayer* gamePlayer = FindPlayer(sessionId);
	if (gamePlayer != nullptr)
	{
		CChest* chest = gamePlayer->openedChest;
		if (chest != nullptr)
		{
			chest->LeaveChest(gamePlayer);
		}

		// 패킷 핸들러에서 MoveTo가 호출되어 로비로 가는 경우
		// 이미 컨텐츠 플래그가 변경되어 패킷을 보내도 된다고 알려준다
		EMatchState prev;
		if (TRANSIT_STATE(gamePlayer->player, matchState, prev, EMatchState::IN_LOBBY, EMatchState::QUIT_GAME))
		{
			// 이 이후로 해당 게임 플레이어는 삭제되고 
			// 플레이어가 이 컨텐츠에 돌아올 가능성도 사라진다
			gamePlayer->player->SetContent(FContentHandle::NONE);
			_proxy->S_ReturnToLobby(gamePlayer->GetSessionId());
			gamePlayer->removed = true;
		}

		if (gamePlayer->spectator)
		{
			_spawn->Despawn(_tickScheduler->GetCurrentTick(), gamePlayer->spectator);
		}

		gamePlayer->connected = false;
		_playersBySessionId.erase(sessionId);
		Container::RemoveSwapIf(_sessionIdBuf, [sessionId](FSessionId id) { return id == sessionId; });
	}
}

void CGameContent::OnUpdateBegin()
{
	SMPL_PRO_BEGIN(GAME_PROFILE_GAME_CONTENT);
	PRO_BEGIN(L"GameContent");
}

void CGameContent::OnUpdateEnd()
{
	SMPL_PRO_END(GAME_PROFILE_GAME_CONTENT);
	PRO_END(L"GameContent");
}

void CGameContent::RegisterPlayerInfo(Player* player)
{
	DLOGA(AppLog::Content, L"Game Content Player Addref, "
		L"accountNo:%d", player->accountNo);
	if (!player->AddRef())
	{
		CRASH(true);
	}

	CGamePlayer* gamePlayer = AllocGamePlayer();
	gamePlayer->Reset(player, player->accountNo);
	_playersByAccountNo.insert({ player->accountNo, gamePlayer });
	AccountInfo info;
	info.id = player->accountNo;
	info.nickname = player->nickname;
	info.level = player->level;
	_accountBuffer.push_back(info);

	EMatchState prev;
	if (!TRANSIT_STATE(player, matchState, prev, EMatchState::IN_GAME, EMatchState::MATCH_PENDING))
	{
		ELOGA(L"Content", L"Not Expected State");
		player->matchState.PrintHistory();
	}
}

CGameContent::Map<int>::iterator CGameContent::UnregisterPlayerInfo(Map<int>::iterator iter)
{
	CGamePlayer* gamePlayer = iter->second;
	Player* player = gamePlayer->player;
	FreeGamePlayer(gamePlayer);

	Container::RemoveSwapIf(_accountBuffer, [gamePlayer](const AccountInfo& info) 
	{ 
		return info.id == gamePlayer->accountNo; 
	});

	DLOGA(AppLog::Content, L"Game Content Player Release, "
		"accoutNo:%d", player->accountNo);

	if (player->Release())
	{
		DLOGA(AppLog::Content, L"Player Release On Game Content");
	}
	return _playersByAccountNo.erase(iter);
}

bool CGameContent::UnregisterPlayerInfo(int accountNo)
{
	auto it = _playersByAccountNo.find(accountNo);
	if (it == _playersByAccountNo.end())
	{
		return false;
	}
	UnregisterPlayerInfo(it);
	return true;
}

void CGameContent::ClearPlayerInfo()
{
	for (auto it = _playersByAccountNo.begin(); it != _playersByAccountNo.end();)
	{
		it = UnregisterPlayerInfo(it);
	}
}


void CGameContent::NotifyCharacterHit(int tick, int damage, CBullet* bullet, Character* character)
{
	_sector->ClearAndGetSessionsAround(character, true);
	S_ProjectileHitArgs projectileHit(tick, damage, bullet->GetId(), character->GetId());
	_sector->SendPacket(projectileHit);
}
