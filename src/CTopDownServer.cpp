#include "pch.h"
#include <JCore/CBucketPool.h>
#include <JCore/StringUtility.h>
#include <JNet/CPacket.h>
#include <JNet/CContentManager.h>
#include "AccountManager.h"
#include "CTopDownServer.h"
#include "Player.h"
#include "LogTag.h"
#include "CGameContent.h"
#include "CChatContent.h"
#include "CHeartBeatContent.h"
#include "Proxy.h"
#include "PacketManager.h"
#include "CMatchContent.h"
#include "MonitorInfo.h"

CTopDownServer::CTopDownServer(
	FTopdownServerConfig& config, 
	FDBConfig& accountDBConfig, 
	FDBConfig& gameDBConfig,
	FRedisConfig& redisConfig)
	: CAppServer(config.concurrentThreadNum,
		config.workerThreadNum, 3, config.maxSessions)
	, _gameAccountMng(nullptr)
	, _heartBeatContent(nullptr)
	, _chatContent(nullptr)
{
	_proxy = new Proxy(this);

	_config = config;
	_dummyIp = StringUtil::StringToWString(config.dummyIp);

	_gameAccountMng = new AccountManager(EPlayerType::Game, this, 5);
	_chatAccountMng = new AccountManager(EPlayerType::Chat, this, 5);

	_chatContent = new CChatContent(this, 50);
	_contents.push_back(_chatContent);
	_matchContent = new CMatchContent(this, _proxy, 200);
	_contents.push_back(_matchContent);
	_testAccountNo = 0;

	_accountDb = new CTlsDBConnector(accountDBConfig);
	_gameDb = new CDBAgent(gameDBConfig);

	_monitorInfo = new CMonitorInfo();

	_redis = new CTlsRedisConnector(redisConfig);

	class PH_TopDownServer : public Stub
	{
	public:
		PH_TopDownServer(CTopDownServer* server, CTlsRedisConnector* redis)
		{
			_redis = redis;
			_server = server;
		}

		int C_MatchStart(FSessionId sessionId) override
		{
			Player* player = _server->GetPlayer(sessionId);
			if (player == nullptr)
			{
				return PH_FAIL1;
			}

			EMatchState prev;
			if (!TRANSIT_STATE(player, matchState, prev, EMatchState::MATCH_PENDING, EMatchState::IN_LOBBY))
			{
				ELOGA(L"Content", L"Not Expected State");
				player->matchState.PrintHistory();
				return PH_FAIL2;
			}

			if (!_server->ContentMng()->MoveTo(sessionId, _server->MatchContent()->GetHandle()))
			{
				return PH_FAIL3;
			}

			return PH_SUCCESS;
		}

		int C_ReqLoginGameServer(FSessionId sessionId, const std::wstring_view& sessionKey) override
		{
			Player* player = _server->GetPlayer(sessionId);
			if (player == nullptr)
			{
				return PH_FAIL1;
			}

			_redis->Enable();
			std::wstring key = L"GameSession:";
			key += sessionKey;

			std::string k = StringUtil::WStringToString(key);
			std::string accountIdStr = _redis->Get(k);
			if (accountIdStr.empty())
			{
				return PH_FAIL2;
			}

			int accountId = stoi(accountIdStr);
			_redis->Delete(k);

			if (!_server->GameAccountMng()->AddLoginPlayer(player, accountId))
			{
				return PH_FAIL3;
			}

			return PH_SUCCESS;
		}

		int C_AccountInfoDebug(FSessionId sessionId, int64_t accountId) override
		{
			bool result = false;
			_server->KeepAlive(sessionId, [&result, this](CSession* session)
			{
				FSessionAddress* address = session->_address;
				if (std::wstring_view(address->ip) == _server->DummyIP())
				{
					result = true;
				}
			});

			if (!result)
			{
				return PH_FAIL1;
			}

			Player* player = _server->GetPlayer(sessionId);
			if (player == nullptr)
			{
				return PH_FAIL2;
			}

			player->isDummy = true;

			if (!_server->GameAccountMng()->AddLoginPlayer(player, (int)accountId))
			{
				return PH_FAIL3;
			}

			return PH_SUCCESS;
		}

		int C_ReqLoginChatServer(FSessionId sessionId, const std::wstring_view& sessionKey) override
		{
			Player* player = _server->GetPlayer(sessionId);
			if (player == nullptr)
			{
				return PH_FAIL1;
			}

			_redis->Enable();
			std::wstring key = L"ChatSession:";
			key += sessionKey;

			std::string k = StringUtil::WStringToString(key);
			std::string accountIdStr = _redis->Get(k);
			if (accountIdStr.empty())
			{
				return PH_FAIL2;
			}

			int accountId = stoi(accountIdStr);
			_redis->Delete(k);

			if (!_server->ChatAccountMng()->AddLoginPlayer(player, accountId))
			{
				return PH_FAIL3;
			}

			return PH_SUCCESS;
		}

		int C_ReturnToLobby(FSessionId id) override
		{
			// 요청이 늦게 도달할 수 있음
			return PH_SUCCESS;
		}

	private:
		CTopDownServer* _server;
		CTlsRedisConnector* _redis;
	};

	_packetMng = new PacketManager();
	_packetMng->Attach(new PH_TopDownServer(this, _redis));
	//_heartBeatContent = new CHeartBeatContent(this);

	class CNetWorkerObserver : public IWorkerObserver
	{
	public:
		CNetWorkerObserver()
			: _lastFlushTime(GetTickCount64())
		{
		}

		virtual ~CNetWorkerObserver() override
		{

		}

		IWorkerObserver* Clone() const override
		{
			return new CNetWorkerObserver();
		}

		void OnWorkerEnter() override
		{
			CProfiler::Register(GAME_PROFILE_CHAT_CONTENT, L"Game", L"ChatContent", 0.2);
			CProfiler::Register(GAME_PROFILE_MATCH_CONTENT, L"Game", L"MatchContent", 0.2);
			CProfiler::Register(GAME_PROFILE_GAME_CONTENT, L"Game", L"GameContent", 0.2);
		}

		void OnWorkerEnd() override
		{
			uint64_t now = GetTickCount64();

			if (now - _lastFlushTime >= 300'000)
			{
				_lastFlushTime = now;
				CProfiler::Flush();
			}
		}

		uint64_t _lastFlushTime;
	};

	AddWorkerObserver(new CNetWorkerObserver());
}

CTopDownServer::~CTopDownServer()
{
	delete _proxy;
	delete _chatAccountMng;
	delete _gameAccountMng;
	delete _packetMng;
	_redis->DisableAll();
	delete _redis;
	delete _matchContent;
	delete _gameDb;
	delete _accountDb;
	delete _monitorInfo;
	//delete _heartBeatContent;
}

bool CTopDownServer::Start()
{
	do
	{
		_gameDb->Initialize(1, 1, 1000, _workerObservers);

		if (!CAppServer::Start(_config.serverIp.c_str(),
			_config.serverPort.c_str(),
			_config.nagle,
			_config.encoding,
			_config.sendBufZero))
		{
			return false;
		}

		ContentMng()->Register(_matchContent);
		ContentMng()->Register(_chatContent);
		wchar_t buffer[256];
		wchar_t* bufferPtr = buffer;
		size_t size = 256;
		for (int i = 0; i < (int)EMonitorType::Count; i++)
		{
			_monitorInfo->Add((EMonitorType)i);
			APPEND_FORMAT(bufferPtr, size, L"%s / ", gMonitorTypeName[i]);
		}

		SLOGA(L"MonitorLog", L"%s", buffer);
		//ContentMng()->Register(_heartBeatContent);

		return true;

	} while (0);

	Stop();

	return false;
}

void CTopDownServer::Stop()
{
	//ContentMng()->Unregister(_heartBeatContent->GetHandle());
	ContentMng()->Unregister(_chatContent->GetHandle());
	ContentMng()->Unregister(_matchContent->GetHandle());

	CAppServer::Stop();

	_gameDb->Release();
	_accountDb->DisableAll();
	_redis->DisableAll();

	_gameAccountMng->Clear();
	_chatAccountMng->Clear();
}

bool CTopDownServer::OnConnectionRequest(const wchar_t* ip, unsigned short port)
{
	return true;
}

void CTopDownServer::OnAccept(FSessionId sessionId, const wchar_t* ip, unsigned short port, void*& userData)
{
	Player* player = AccountManager::CreatePlayer(sessionId, this);
	userData = player;
}

void CTopDownServer::OnRelease(FSessionId sessionId, void* userData)
{
	Player* player = (Player*)userData;
	//_gameAccountMng->RemoveConnectPlayer(player, sessionId);
	_gameAccountMng->TransferPlayer(player, sessionId);
}

void CTopDownServer::OnRecv(FSessionId sessionId, CPacketView* packet)
{
	unsigned short type = 0;
	*packet >> type;
	if (!_packetMng->PacketProc((PacketType)type, packet, sessionId))
	{
		DLOGA(AppLog::Content, L"Server Invalid packet type %d", type);
		// 정의되지 않은 패킷이라고 끊지는 않기
		if (_packetMng->GetLastError() != PH_NOT_DEFINED)
		{
			Disconnect(sessionId);
		}
	}
}

void CTopDownServer::OnPendingRecv(FSessionId sessionId, CPacketView* packet)
{
	unsigned short type;
	*packet >> type;

	DLOGA(AppLog::Content, L"Server Pending packet type %d", type);
}

void CTopDownServer::OnCollectExternal(MetricsCollector& collector)
{
	if (!_isRunning)
		return;

	CNetServer::OnCollectExternal(collector);

	_monitorInfo->Update(EMonitorType::KCpuUsage, collector.CPUTime.ProcessKernel());
	_monitorInfo->Update(EMonitorType::UCpuUsage, collector.CPUTime.ProcessUser());
	_monitorInfo->Update(EMonitorType::WorkingSet, collector.workingSetBytes / 1'000'000);
	_monitorInfo->Update(EMonitorType::PrivateBytes, collector.privateBytes / 1'000'000);

	_monitorInfo->Update(EMonitorType::SessionCount, _serverMetrics->sessionCnt);
	_monitorInfo->Update(EMonitorType::RoomCount, _matchContent->GetGameCount());
	_monitorInfo->Update(EMonitorType::RecvTps, _serverMetrics->recvMessageTPS);
	_monitorInfo->Update(EMonitorType::SendTps, _serverMetrics->sendMessageTPS);
	_monitorInfo->Update(EMonitorType::SendBytesPerSec, _serverMetrics->sendBytes / 1'000);
	_monitorInfo->Update(EMonitorType::RecvBytesPerSec, _serverMetrics->recvBytes / 1'000);
	_monitorInfo->Update(EMonitorType::AcceptCount, _serverMetrics->acceptTPS);
	_monitorInfo->Update(EMonitorType::DisconnectCount, _serverMetrics->disconnectCnt);
	int32 recordTime = (int32)collector.recordTime;

	int32 packetPool = CPacketBuffer::GetAllocCount() - CPacketBuffer::GetPoolCount();

	for (int i = 0; i < _contents.size(); i++)
	{
		_contents[i]->OnCollectExternal();
	}

	wchar_t buffer[512];
	wchar_t* bufferPtr = buffer;
	size_t bufferSize = 512;

	if (collector.counter % 300 == 0)
	{
		FMonitorRecord record;
		for (int i = 0; i < (int)EMonitorType::Count; i++)
		{
			_monitorInfo->Extract((EMonitorType)i, record);
			APPEND_FORMAT(bufferPtr, bufferSize, L"%d:%.2f:%d / ", record._min, record._avg, record._max);
		}
		SLOGA(L"MonitorLog", L"%s", buffer);
	}
}

void CTopDownServer::OnPrintExternal(CMonitorTable* table)
{
	if (!_isRunning)
		return;

	CNetServer::OnPrintExternal(table);
	table->PrintColumnStr(1, L"game >");
	table->PrintColumnFormat(1, L"%d", _gameAccountMng->GetLoginPlayerCount());
	table->PrintColumnStr(1, L"chat >");
	table->PrintColumnFormat(1, L"%d", _chatAccountMng->GetLoginPlayerCount());
	table->PrintLineFeed();
	for (int i = 0; i < _contents.size(); i++)
	{
		_contents[i]->OnPrintExternal(table);
	}
}

Player* CTopDownServer::GetPlayer(FSessionId id)
{
	CSession* session = GetSession(id);
	Player* player = (Player*)session->_userData;
	player->ReconnectLock();
	bool success = player->sessionId == id;
	player->ReconnectUnlock();
	FreeSession(session);
	if (success)
	{
		return player;
	}
	else
	{
		return nullptr;
	}
}
