#include "pch.h"
#include <JNet/CPacketView.h>
#include "CHeartBeatContent.h"
#include "CTopDownServer.h"
#include "AccountManager.h"

CHeartBeatContent::CHeartBeatContent(CTopDownServer* server)
	: CContent(server, 1000)
	, _server(server)
{
}

CHeartBeatContent::~CHeartBeatContent()
{
}

void CHeartBeatContent::OnRegister()
{
}

void CHeartBeatContent::OnUnregister()
{
}

void CHeartBeatContent::OnTick(int deltaTime)
{
	unsigned int time = timeGetTime();
	//_server->AccountMng()->CheckTimeoutPlayer(time);
}

void CHeartBeatContent::OnRecv(FSessionId sessionId, CPacketView* packet)
{
	_server->Disconnect(sessionId);
}

void CHeartBeatContent::OnEnter(FSessionId sessionId, void* userData)
{
}

void CHeartBeatContent::OnLeave(FSessionId sessionId, void*& userData)
{
}

