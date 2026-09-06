#pragma once
#include <JDB/CDBConnector.h>
#include <JCore/SLog.h>
#include <JDB/IDBTask.h>
#include "Player.h"

class Player;

class SaveLogTask : public DBTask<SaveLogTask>
{
public:
	SaveLogTask(int timeStamp, int serverNo, unsigned char type,
		unsigned int avr, unsigned int min, unsigned int max, unsigned int cnt)
		: _timeStamp(timeStamp)
		, _serverNo(serverNo)
		, _type(type)
		, _avr(avr)
		, _min(min)
		, _max(max)
		, _cnt(cnt)
	{
	}

	void Execute(CDBConnector* conn) override;

	int _timeStamp;
	int _serverNo;
	unsigned char _type;
	unsigned int _avr;
	unsigned int _min;
	unsigned int _max;
	unsigned int _cnt;
};

class GetAccountTaskSync : public DBTask<GetAccountTaskSync>
{
public:
	GetAccountTaskSync(Player* player)
		: _player(player)
		, _result()
	{
	}

	void Execute(CDBConnector* conn) override;

	EDBResult _result;
	Player* _player;
};

class CreateAccountTaskSync : public DBTask<CreateAccountTaskSync>
{
public:
	CreateAccountTaskSync(Player* player)
		: _player(player)
		, _result()
	{
	}

	void Execute(CDBConnector* conn) override;

	EDBResult _result;
	Player* _player;
};

class ModifyExpAndLevelTask : public DBTask<ModifyExpAndLevelTask>
{
public:
	ModifyExpAndLevelTask(Player* player, int exp, int level)
		: _player(player)
		, _exp(exp)
		, _level(level)
	{
		player->AddRef();
	}

	void Execute(CDBConnector* conn) override;

	Player* _player;
	int _exp;
	int _level;
};
