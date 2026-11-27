#pragma once
#include <JCore/MyConfigs.h>
#include <JNet/CAppServer.h>
#include <JDB/CTlsRedisConnector.h>
#include <JDB/CTlsDBConnector.h>
#include <JDB/CDBAgent.h>

struct FTopdownServerConfig : public FServerConfig
{
	std::string dummyIp;
};

class CGameContent;
class CChatContent;
class AccountManager;
class PacketManager;
class CHeartBeatContent;
class PacketManager;
class CContent;
class Proxy;
class CMatchContent;
class Player;
class CMonitorInfo;

class CTopDownServer : public CAppServer
{
public:
	CTopDownServer(
		FTopdownServerConfig& config, 
		FDBConfig& accountDBConfig, 
		FDBConfig& gameDBConfig, 
		FRedisConfig& redisConfig);

	~CTopDownServer();
	bool Start();
	void Stop() override;
	bool OnConnectionRequest(const wchar_t* ip, unsigned short port) override;
	void OnAccept(FSessionId sessionId, const wchar_t* ip, unsigned short port, void*& userData) override;
	void OnRelease(FSessionId sessionId, void* userData) override;
	void OnRecv(FSessionId sessionId, CPacketView* packet) override;
	void OnPendingRecv(FSessionId sessionId, CPacketView* packet) override;

	void OnCollectExternal(MetricsCollector& collector) override;
	void OnPrintExternal(CMonitorTable* table) override;

	Player* GetPlayer(FSessionId id);

	Proxy* GetProxy() { return _proxy; }
	AccountManager* GameAccountMng() { return _gameAccountMng; }
	AccountManager* ChatAccountMng() { return _chatAccountMng; }
	CMatchContent* MatchContent() { return _matchContent; }
	CChatContent* ChatContent() { return _chatContent; }
	CTlsDBConnector* AccountDB() { return _accountDb; }
	CDBAgent* GameDB() { return _gameDb; }
	const std::wstring DummyIP() { return _dummyIp; }

private: 
	long _testAccountNo;
	std::wstring _dummyIp;
	std::vector<CContent*> _contents;
	PacketManager* _packetMng;
	CChatContent* _chatContent;
	CMatchContent* _matchContent;
	CHeartBeatContent* _heartBeatContent;
	CMonitorInfo* _monitorInfo;
	Proxy* _proxy;
	AccountManager* _gameAccountMng;
	AccountManager* _chatAccountMng;
	FTopdownServerConfig _config;
	CTlsRedisConnector* _redis;
	CTlsDBConnector* _accountDb;
	CDBAgent* _gameDb;
};
