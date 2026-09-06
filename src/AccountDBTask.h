#pragma once
#include <JDB/CDBConnector.h>
#include <JCore/SLog.h>
#include <JDB/IDBTask.h>

class Player;

class CheckAccountTaskSync : public DBTask<CheckAccountTaskSync>
{
public:
	CheckAccountTaskSync(Player* player)
		: _player(player)
		, _result()
	{
	}

	void Execute(CDBConnector* conn) override;

	EDBResult _result;
	Player* _player;
};


