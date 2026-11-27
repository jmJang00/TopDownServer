#pragma once
#include <JNet/CContent.h>
#include <unordered_set>
#include <JCore/CFreeList.h>
#include "CGameContent.h"

class CTopDownServer;
class CPacketView;
class Player;
class PacketManager;

struct MatchRequest
{
    Player* player;
    int mmr;
    uint64_t enterTick;
};

class CMatchContent : public CContent
{
public:
	static constexpr int MAX_MATCH_PER_UPDATE = 10;
	static constexpr int MATCHING_NUM = 3;

	CMatchContent(CTopDownServer* server, Proxy* proxy, int frameMs);
	~CMatchContent();
	void OnRegister() override;
	void OnUnregister() override;
	void OnTick(int deltaTime) override;
	void OnRecv(FSessionId sessionId, CPacketView* packet) override;
	void OnPendingRecv(FSessionId sessionId, CPacketView* packet) override;
	void OnEnter(FSessionId sessionId, void* userData) override;
	void OnLeave(FSessionId sessionId, void*& userData) override;
	void OnUpdateBegin() override;
	void OnUpdateEnd() override;

	void OnCollectExternal() override;
	void OnPrintExternal(CMonitorTable* table) override;

	int GetGameCount() const { return (int)_playingGames.size(); }

private:
	CGameContent* AllocGame() { return _pool.Alloc(this, _server, 40); }
	void FreeGame(CGameContent* content) { _pool.Free(content); }

public:
	void RejoinGame(std::vector<Player*>& players);
	bool Enqueue(Player* player, int mmr, uint64_t enterTick);
    bool Cancel(Player* player);
	bool FindMatch(int matchPlayerCount, std::vector<MatchRequest>& outPlayers);
	void StartGame(CGameContent* game, std::vector<MatchRequest>& players);
	void EndGameExternal(CGameContent* game);
	int CalcMmrRange(uint64_t currentTick, uint64_t enterTick);

private:
	int _frameMs;
	long _matchGameCnt;
	long _createdMatchTotal;
    std::multimap<int, MatchRequest> _waiting;
    std::unordered_map<uint64_t, std::multimap<int, MatchRequest>::iterator> _players;
	std::vector<MatchRequest> _selected;
	uint64_t _currentTick;
	std::vector<CGameContent*> _playingGames;
	std::vector<Player*> _reservedPlayers;
	Proxy* _proxy;

	PacketManager* _packetMng;
	CFreeList<CGameContent> _pool;
	std::unordered_set<CGameContent*> _contents;
	CTopDownServer* _server;
};
