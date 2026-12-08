#include "pch.h"
#include "GameDBTask.h"
#include "Player.h"
#include <JCore/StringUtility.h>

void SaveLogTask::Execute(CDBConnector* conn)
{
	time_t now = _timeStamp;
	struct tm t;
	localtime_s(&t, &now);

	char datetimeStr[20];
	char dateStr[20];
	strftime(datetimeStr, sizeof(datetimeStr), "%Y-%m-%d %H:%M:%S", &t);
	strftime(dateStr, sizeof(dateStr), "%Y%m", &t);

	const auto writeLog = [&]()
	{
		return conn->WriteQuery(
			L"INSERT INTO logdb.monitorlog_%hs (logtime, serverno, type, avr, min, max, cnt) "
			L"VALUES('%hs', %d, %d, %u, %u, %u, %u);",
			dateStr, datetimeStr, _serverNo, _type, _avr, _min, _max, _cnt);
	};

	auto count = writeLog();
	if (count < 0 && conn->GetLastError() == EDBError::TABLE_NOT_FOUND)
	{
		// DDL succeeds with zero affected rows; only a negative result is an error.
		if (conn->WriteQuery(
			L"CREATE TABLE IF NOT EXISTS logdb.monitorlog_%hs "
			L"(LIKE logdb.monitorlog_template INCLUDING ALL);", dateStr) < 0)
		{
			ELOG(AppLog::Content, L"DB log table creation failed");
			CRASH(true);
			return;
		}
		count = writeLog();
	}

	if (count != 1)
	{
		ELOG(AppLog::Content, L"DB Write Fail");
		CRASH(true);
	}
}

void GetAccountTaskSync::Execute(CDBConnector* conn)
{
	CResultSet set = conn->ReadQuery(
		L"SELECT account_id, nickname, level, exp "
		L"FROM public.account WHERE account_id = %d;", _player->accountNo);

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
	const auto escapedUtf8 = conn->Escape(_player->nickname);
	if (conn->GetLastError() != EDBError::NONE)
	{
		_result = EDBResult::FAIL;
		return;
	}
	// Escape returns UTF-8; narrow %S would decode it using the current C locale.
	const auto escapedNickname = StringUtil::StringToWString(escapedUtf8);
	if (!escapedUtf8.empty() && escapedNickname.empty())
	{
		_result = EDBResult::FAIL;
		return;
	}
	const long long count = conn->WriteQuery(
		L"INSERT INTO public.account (account_id, nickname, level, exp) "
		L"VALUES(%d, '%ls', 0, 0);", _player->accountNo, escapedNickname.c_str());

	if (conn->GetLastError() == EDBError::NONE)
	{
		_result = count > 0 ? EDBResult::SUCCESS : EDBResult::EMPTY;
	}
	else
	{
		_result = EDBResult::FAIL;
	}
}

void ModifyExpAndLevelTask::Execute(CDBConnector* conn)
{
	conn->WriteQuery(
		L"UPDATE public.account SET level = %d, exp = %d WHERE account_id = %d;"
		, _level, _exp, _player->accountNo);

	if (conn->GetLastError() != EDBError::NONE)
	{
		ELOG(AppLog::Content, L"ModifyExpAndLevelTask Fail");
		CRASH(true);
	}

	_player->Release();
}
