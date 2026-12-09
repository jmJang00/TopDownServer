#pragma once
#include <unordered_map>
#include <utility>
#include <vector>
#include <JCore/CTlsMemoryPool.h>
#include <JCore/CBucketPool.h>
#include <JNet/CSession.h>
#include "Player.h"

struct AccountInfo;
class Player;
class CTopDownServer;

using player_account_map = std::unordered_map<long long, Player*>;
using player_session_map = std::unordered_map<unsigned long long, Player*>;

class AccountManager
{
public:
	constexpr static int SESSION_SHARD = 5;

	enum ETimeout
	{
		TimeoutNotAuth = 10000,
		TimeoutAuth = 10000,
	};

	AccountManager(EPlayerType type, CTopDownServer* obj, int accountShard);

	~AccountManager();

	Player* FindByAccountNo(long long accountNo, bool addref = false, bool noLock = false);

	static Player* CreatePlayer(FSessionId sessionId, CTopDownServer* server);

	void TransferPlayer(Player* player, FSessionId sessionId);

	static void RemovePlayer(Player* player);

	static Player* Alloc();

	static void Free(Player* player);

	bool AddLoginPlayer(Player* player, int accountNo);

	bool RemoveLoginPlayer(long long accountNo);

	static void CheckTimeoutPlayer(unsigned int current);

	int GetLoginPlayerCount() const { return _numLoginPlayers; }

	void Clear();

private:
	enum LockType
	{
		WriteLock,
		ReadLock,
		None,
	};

	static CRWLock& GetSessionMap(LockType type, FSessionId sessionId, player_session_map** outMap);
	CRWLock& GetAccountMap(LockType type, long long accountNo, player_account_map** outMap);
	static void Unlock(LockType type, CRWLock& lock);

	CTopDownServer* _server;

	static CFreeList<Player> _pool;

	// 하트비트 용도임
	static std::array<player_session_map, AccountManager::SESSION_SHARD> _sessions;
	static std::unique_ptr<std::array<CRWLock, SESSION_SHARD>> _sessionsLock;

	std::vector<player_account_map> _accounts;
	CRWLock* _accountsLock;
	EPlayerType _type;
	std::hash<long long> _accountNoHasher;
	int _numShards;
	long _numLoginPlayers;
};
