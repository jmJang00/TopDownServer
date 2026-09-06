#pragma once
#include <JNet/CContent.h>

class CTopDownServer;
class Player;
class CPacketView;

struct FChatMetrics
{
	int loop;
};

class CChatContent : public CContent
{
public:
	CChatContent(CTopDownServer* server, int frameMs);
	~CChatContent();

	void OnRegister() override;
	void OnUnregister() override;
	void OnTick(int deltaTime) override;
	void OnRecv(FSessionId sessionId, CPacketView* packet) override;
	void OnEnter(FSessionId sessionId, void* userData) override;
	void OnLeave(FSessionId sessionId, void*& userData) override;
	void OnUpdateBegin() override;
	void OnUpdateEnd() override;

	void OnCollectExternal() override;
	void OnPrintExternal(CMonitorTable* table) override;

	int GetLoopCount() { return InterlockedExchange(&_loop, 0); }

private:
	long _loop = 0;
	CTopDownServer* _server;
	FChatMetrics _metrics;
	std::unordered_map<FSessionId, Player*> _players;
};
