#include "pch.h"
#include "GameDBTask.h"
#include "Player.h"

void SaveLogTask::Execute(CDBConnector* conn) 
{
	time_t now = _timeStamp;
	struct tm t; 
	localtime_s(&t, &now);

	char datetimeStr[20];
	char dateStr[20];

	strftime(datetimeStr, sizeof(datetimeStr), "%Y-%m-%d %H:%M:%S", &t);
	strftime(dateStr, sizeof(dateStr), "%Y%m", &t);


	conn->WriteQuery(
		L"INSERT INTO logdb.monitorlog_%S (logtime, serverno, type, avr, min, max, cnt) " 
		L"VALUES('%S', %d, %d, %d, %d, %d, %d);", 
		dateStr, datetimeStr, _serverNo, _type, _avr, _min, _max, _cnt);

	//------------------------------------------------------------------
	// 테이블 없을시 생성 후 입력
	//------------------------------------------------------------------
	if (conn->GetLastError() == EDBError::TABLE_NOT_FOUND)
	{
		if (conn->WriteQuery(
			L"CREATE TABLE logdb.monitorlog_%S LIKE logdb.monitorlog_template;", dateStr) == 0)
		{
			printf("%d\n", conn->GetLastError());
		}

		if (conn->WriteQuery(
			L"INSERT INTO logdb.monitorlog_%S (logtime, serverno, type, avr, min, max, cnt)"
			L"VALUES('%S', %d, %d, %d, %d, %d, %d);",
			dateStr, datetimeStr, _serverNo, _type, _avr, _min, _max, _cnt) == 0)
		{
			printf("%d\n", conn->GetLastError());
			ELOG(AppLog::Content, L"DB Write Fail");
			CRASH(true);
		}
	}
}

void GetAccountTaskSync::Execute(CDBConnector* conn)
{
	CResultSet set = conn->ReadQuery(
		L"SELECT account_id, nickname, level, exp "
		L"FROM account WHERE account_id = %d;", _player->accountNo);

	if (conn->GetLastError() != EDBError::NONE)
	{
		_result = EDBResult::FAIL;
		return;
	}

	if (!set.IsEmpty())
	{
		_result = EDBResult::SUCCESS;
		_player->nickname = set.GetString("nickname");
		_player->level = set.GetInt("level");
		_player->exp = set.GetInt("exp");
	}
	else
	{
		_result = EDBResult::EMPTY;
	}
}

void CreateAccountTaskSync::Execute(CDBConnector* conn)
{
	long long cnt = conn->WriteQuery(
		L"INSERT INTO account (account_id, nickname, level, exp) "
		L"VALUES(%d, '%S', 0, 0);", _player->accountNo, conn->Escape(_player->nickname));

	if (conn->GetLastError() == EDBError::NONE)
	{
		if (cnt > 0)
		{
			_result = EDBResult::SUCCESS;
		}
		else
		{
			_result = EDBResult::EMPTY;
		}
	}
	else
	{
		_result = EDBResult::FAIL;
	}
}

void ModifyExpAndLevelTask::Execute(CDBConnector* conn)
{
	conn->WriteQuery(
		L"UPDATE account SET level = %d, exp = %d WHERE account_id = %d;"
		, _level, _exp, _player->accountNo);

	if (conn->GetLastError() != EDBError::NONE)
	{
		ELOG(AppLog::Content, L"ModifyExpAndLevelTask Fail");
		CRASH(true);
	}

	_player->Release();
}
