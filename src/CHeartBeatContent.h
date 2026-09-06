#pragma once
#include <JNet/CContent.h>

class CTopDownServer;
class CPacketView;

class CHeartBeatContent : public CContent
{
public:
	CHeartBeatContent(CTopDownServer* server);
	~CHeartBeatContent();
	void OnRegister() override;
	void OnUnregister() override;
	void OnTick(int deltaTime) override;
	void OnRecv(FSessionId sessionId, CPacketView* packet) override;
	void OnEnter(FSessionId sessionId, void* userData) override;
	void OnLeave(FSessionId sessionId, void*& userData) override;

	void OnCollectExternal() override {}
	void OnPrintExternal(CMonitorTable* table) override {}

private:
	CTopDownServer* _server;
};
