#include "pch.h"
#include "AccountDBTask.h"
#include "Player.h"

void CheckAccountTaskSync::Execute(CDBConnector* conn)
{
	CResultSet set = conn->ReadQuery(
		L"SELECT \"NickName\" "
		L"FROM public.\"Account\" WHERE \"AccountDbId\" = %d;", _player->accountNo);

	if (conn->GetLastError() != EDBError::NONE)
	{
		_result = EDBResult::FAIL;
		return;
	}

	if (!set.IsEmpty())
	{
		_result = EDBResult::SUCCESS;
		_player->nickname = set.GetString("NickName");
	}
	else
	{
		_result = EDBResult::EMPTY;
	}
}
