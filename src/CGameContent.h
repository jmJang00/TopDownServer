#pragma once
#include <unordered_map>
#include <JCore/CFreeList.h>
#include <JNet/CContent.h>
#include "CGamePlayer.h"
#include "CEntity.h"
#include "CChest.h"
#include "CSpectator.h"

class Player;
class CTopDownServer;
class CPacketView;
class PacketManager;
class PH_GameContent;
class CTickScheduler;
class GridMap;
class CEntityManager;
class CSectorManager;
class CollisionManager;
class CSpawnManager;
class Character;
class Proxy;
class CBullet;
class CMatchContent;
class CJPS;

struct FGameMetrics
{
	int loop;
};

enum class RoomState
{
	None,
    WaitingPlayers,
    Loading,
    WeaponSelect,
    Playing,
    Closing,
	Finished,
};

enum class EGameEndReason
{
	None,
	AllEnemyDead,
	AllPlayerDead,
	NoPlayer,
	TimeOver,
};

class CGameContent : public CContent
{
public:
	friend class PH_GameContent;
	template <typename T>
	using Map = std::unordered_map<T, CGamePlayer*>;

	CGameContent(CMatchContent* match, CTopDownServer* server, int frameRate);
	~CGameContent();

	void OnRegister() override;
	void OnUnregister() override;
	void OnTick(int deltaTime) override;
	void OnRecv(FSessionId sessionId, CPacketView* packet) override;
	void OnPendingRecv(FSessionId sessionId, CPacketView* packet) override;
	void OnEnter(FSessionId sessionId, void* userData) override;
	void OnLeave(FSessionId sessionId, void*& userData) override;
	void OnUpdateBegin() override;
	void OnUpdateEnd() override;

	void RegisterPlayerInfo(Player* player);
	Map<int>::iterator UnregisterPlayerInfo(Map<int>::iterator iter);
	bool UnregisterPlayerInfo(int accountNo);
	void ClearPlayerInfo();

	// 패킷 함수
	void NotifyCharacterHit(int tick, int damage, CBullet* bullet, Character* character);
	bool NotifyGameEndResults(bool winState);

	void OnCollectExternal();
	void OnPrintExternal(CMonitorTable* table);

	int GetLoopCount() { return InterlockedExchange(&_loop, 0); }

	RoomState GetState() { return _state; }
	std::vector<FSessionId>& GetPlayerSessionIds();

	Proxy* GetProxy() { return _proxy; }
	CTickScheduler* GetTickScheduler() { return _tickScheduler; }
	CEntityManager* GetEntityMng() { return _entity; }
	CSectorManager* GetSectorMng() { return _sector; }
	CollisionManager* GetCollisionMng() { return _collision; }
	CSpawnManager* GetSpawnMng() { return _spawn; }
	GridMap* GetGrid() { return _grid; }
	CJPS* GetPathFinder() { return _pathFinder; }
	CGamePlayer* FindPlayer(FSessionId sessionId);

private:
	// 게임 상태 업데이트 함수
	void TickWaitingPlayers(int deltaTime);
	void TickLoading(int deltaTime);
	void TickWeaponSelect(int deltaTime);
	void TickPlaying(int deltaTime);
	void TickClosing(int deltaTime);
	bool CheckGameEnd();
	void BeginGame(int tick);
	void EndGame();
	CGamePlayer* AllocGamePlayer() { return _gamePlayerPool.Alloc(); }
	void FreeGamePlayer(CGamePlayer* player) { return _gamePlayerPool.Free(player); }
	void ReturnToLobby(CGamePlayer* player);
	void QuitGame(CGamePlayer* player);

public:
	int GetCurrentTick();
	int GetNextTick();
	float GetDeltaTime();

private:
	long _loop;
	long _stateElapsedTime;
	EGameEndReason _endReason;
	RoomState _state;
	std::vector<FSessionId> _sessionIdBuf;
	std::vector<AccountInfo> _accountBuffer;
	CTickScheduler* _tickScheduler;
	CTopDownServer* _server;
	CMatchContent* _match;
	FGameMetrics _metrics;
	PacketManager* _packet;
	CEntityManager* _entity;
	CollisionManager* _collision;
	CSectorManager* _sector;
	CSpawnManager* _spawn;
	Proxy* _proxy;
	GridMap* _grid;
	CJPS* _pathFinder;
	Map<FSessionId> _playersBySessionId;
	Map<int> _playersByAccountNo;
	static CFreeList<CGamePlayer> _gamePlayerPool;
};

