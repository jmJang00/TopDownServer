#pragma once
#include <map>
#include <array>
#include <unordered_map>
#include <vector>
#include <queue>
#include <atomic>
#include <JCore/ScopedLock.h>
#include <JNet/CSession.h>
#include <JNet/CPacket.h>
#include <JNet/FContentHandle.h>
#include <JNet/CContent.h>
#include "StateMachine.h"

class CTopDownServer;
class CEntityManager;
class CEntity;
class Character;
class AccountManager;
class CGamePlayer;

enum ENetworkState : long
{
    PLAYER_CONNECTED,
    PLAYER_WAITING_RECONNECT,
    PLAYER_DISCONNECTED,
};

enum class EMatchState : long
{
	NONE,
	IN_GAME,
	IN_LOBBY,
	REJOINING,
	REJOINING_MATCH_PENDING,
	MATCH_PENDING,
	MATCH_CANCELED,
	QUIT_GAME,
};

struct FPlayerMatchInfo
{
	uint64_t lastContent;
	bool returnToLobby;
	bool pendingRequest;
};

enum class EPlayerType
{
	None,
	Game,
	Chat,
};

// 연결을 끊으면 더이상 수정이 일어나지 않음
// 세션이 연결되어 있지 않으면 수정이 일어나지 않는다
// 세션과 동급 객체 하지만 수명은 여전히 살아있는
class Player
{
public:
	Player();

	~Player();

	const FSessionId& GetSessionId() { return sessionId; }

	bool AddRef();

	bool Release();

	void SetContent(FContentHandle contentHandle) { matchInfo.lastContent = contentHandle.handle; }

	FContentHandle GetLastContent() { return (FContentHandle)matchInfo.lastContent; }

	void ReconnectLock() { _reconnectLock.Lock(); }

	void ReconnectUnlock() { _reconnectLock.Unlock(); }

	void OnLoginCompleted();

	int GetLevel();

	void AddExp(int gainedExp);

	bool LoadData();

	void Reset(FSessionId id, CTopDownServer* server);

	void Clear();

	int GetMMR();

	bool IsLoggedIn() { return accountNo != -1; };

	void UpdateHeartBeat();

	AccountManager* GetOwner() { return _accountMng; }

	void SetLoginInfo(AccountManager* mng, EPlayerType type, int accountNo);

	void CheckTimeout(unsigned int current, unsigned int timeout);

public:
	FSessionId sessionId;
	int accountNo; 
	unsigned int updateTime;
	FPlayerMatchInfo matchInfo;
	std::wstring nickname;
	int level;
	int exp;
	FSessionId pendingSessionId;
	bool isDummy;
	StateMachine<ENetworkState> netState;
	StateMachine<EMatchState> matchState;

private:
	CTopDownServer* _server;
	AccountManager* _accountMng;
	CCSLock _reconnectLock;
	std::atomic<long> _refCnt;
	EPlayerType _type;
};

