#include "pch.h"
#include <JNet/CPacket.h>
#include <JNet/CContentManager.h>
#include "AccountManager.h"
#include "CTopDownServer.h"
#include "CChatContent.h"
#include "LogTag.h"
#include "Player.h"
#include "CGameContent.h"

CChatContent::CChatContent(CTopDownServer* server, int frameMs)
	: CContent(server, frameMs)
	, _server(server)
	, _metrics()
{
}

CChatContent::~CChatContent()
{
}

void CChatContent::OnRegister()
{
}

void CChatContent::OnUnregister()
{
}

void CChatContent::OnTick(int deltaTime)
{
	InterlockedIncrement(&_loop);
}

void CChatContent::OnRecv(FSessionId sessionId, CPacketView* packet)
{
}

void CChatContent::OnEnter(FSessionId sessionId, void* userData)
{
	Player* player = (Player*)userData;
	_players.insert({ sessionId, player });
}

void CChatContent::OnLeave(FSessionId sessionId, void*& userData)
{
	_players.erase(sessionId);
}

void CChatContent::OnUpdateBegin()
{
	// SMPL_PRO_BEGIN(GAME_PROFILE_CHAT_CONTENT);
}

void CChatContent::OnUpdateEnd()
{
	// SMPL_PRO_END(GAME_PROFILE_CHAT_CONTENT);
}

void CChatContent::OnCollectExternal()
{
	_metrics.loop = InterlockedExchange(&_loop, 0);
}

void CChatContent::OnPrintExternal(CMonitorTable* table)
{
	table->PrintColumnFormat(2, L"Auth Loop: %d", _metrics.loop);
}
