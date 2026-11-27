#include "pch.h"
#include <JCore/Initialize.h>
#include <JNet/Initialize.h>
#include <JDB/Initialize.h>
#include "CTopDownServer.h"
#include "CAppBuilder.h"
#include "DebugFlag.h"
#include <bitset>

class CTopdownBuilder : public CAppBuilder
{
public:
	CTopdownBuilder()
		: serverConfig()
		, systemConfig()
		, redisConfig()
		, gameDbConfig()
		, accountDbConfig()
		, server(nullptr)
	{

	}

	void DefineSection() override
	{
		DefineSystemSection();
		myServerSection = config.DefineSection<FTopdownServerConfig>("config")
			->FieldString("server_ip", &FTopdownServerConfig::serverIp, "0.0.0.0")
			->FieldString("server_port", &FTopdownServerConfig::serverPort, "0")
			->FieldInt("worker_thread_num", &FTopdownServerConfig::workerThreadNum, 0)
			->FieldInt("concurrent_thread_num", &FTopdownServerConfig::concurrentThreadNum, 0)
			->FieldInt("max_sessions", &FTopdownServerConfig::maxSessions, 0)
			->FieldInt("sendbuf_zero", &FTopdownServerConfig::sendBufZero, 0)
			->FieldInt("encoding", &FTopdownServerConfig::encoding, 0)
			->FieldInt("nagle", &FTopdownServerConfig::nagle, 0)
			->FieldString("dummy_ip", &FTopdownServerConfig::dummyIp, "127.0.0.1");
		DefineRedisSection();
		DefineDBSection();
	}

	bool LoadSection()
	{
		if (!LoadSystemConfig(&systemConfig))
		{
			return false;
		}

		if (!config.LoadOne(*myServerSection, serverConfig))
		{
			return false;
		}

		if (!LoadRedisConfig(&redisConfig))
		{
			return false;
		}

		if (!LoadDBConfig(&gameDbConfig, "gameDB"))
		{
			return false;
		}

		if (!LoadDBConfig(&accountDbConfig, "accountDB"))
		{
			return false;
		}

		return true;
	}

	bool Configure() override
	{
		CLogger::SetPrintLogLevel(systemConfig.printLogLevel);
		CLogger::SetFileLogLevel(systemConfig.fileLogLevel);

		PacketHeader::SetServerCode(119);
		PacketHeader::SetServerStaticKey(50);

		return true;
	}

	INetworkEntity* OnStart() override
	{
		server = new CTopDownServer(serverConfig, accountDbConfig, gameDbConfig, redisConfig);
		if (!server->Start())
		{
			printf("Topdown server can't start\n");
			return nullptr;
		}

		return server;
	}

	void OnExit() override
	{
		server->Stop();
		delete server;
	}

	void OnLibInit() override
	{
		JCoreInit::Initialize();
		JNetInit::Initialize();
		JDBInit::Initialize();
	}

	void OnLibRelease() override
	{
		JNetInit::Release();
		JCoreInit::Release();
		JDBInit::Release();
	}
	
	bool ControlExtension(char ch) override
	{
		if (ch == 'd')
		{
			printf("Current mode : %s\n", std::bitset<32>(FDebugFlags::GetFlags()).to_string().c_str());
			for (int i = 0; i < sizeof(DebugFlag::gFlagStr) / sizeof(DebugFlag::gFlagStr[0]); i++)
			{
				printf("%d:%s ", i, DebugFlag::gFlagStr[i]);
			}
			printf("\nSelect 1 ~ 32 (0): ");
			char buffer[256];
			fgets(buffer, sizeof(buffer), stdin);
			int num = atoi(buffer);
			if (num >= 0 && num < 32)
			{
				FDebugFlags::Toggle(num);
			}
			printf("Current mode : %s\n", std::bitset<32>(FDebugFlags::GetFlags()).to_string().c_str());
			return true;
		}

		return false;
	}

private:
	CTopDownServer* server;
	FDBConfig gameDbConfig;
	FDBConfig accountDbConfig;
	FTopdownServerConfig serverConfig;
	FSystemConfig systemConfig;
	FRedisConfig redisConfig;
	SectionMeta<FTopdownServerConfig>* myServerSection;
};

int main(int argc, char* argv[])
{
	CTopdownBuilder builder;
	builder.BuildAndStart(L"TopDownServer");
	return 0;
}

