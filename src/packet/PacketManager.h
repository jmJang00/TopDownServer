#pragma once
#include <type_traits>
#include <JNet/CSession.h>
#include "Stub.h"
#include "Packet.h"

class CPacket;
class CPacketView;

class PacketManager
{
public:
	PacketManager()
	{
		_stub = new Stub();
	}

	~PacketManager()
	{
		delete _stub;
	}

	void Attach(Stub* stub)
	{
        delete _stub;
        _stub = stub;
	}

	int GetLastError() { return _lastError; }

	bool PacketProc(PacketType type, CPacketView* packet, FSessionId sessionId);

private:

	bool PP_C_ReqLoginGameServer(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqLoginChatServer(CPacketView* packet, FSessionId sessionId);
	bool PP_C_MatchStart(CPacketView* packet, FSessionId sessionId);
	bool PP_C_MatchCancel(CPacketView* packet, FSessionId sessionId);
	bool PP_C_SceneReady(CPacketView* packet, FSessionId sessionId);
	bool PP_C_WeaponSelect(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReturnToLobby(CPacketView* packet, FSessionId sessionId);
	bool PP_C_AccountInfoDebug(CPacketView* packet, FSessionId sessionId);
	bool PP_C_QuitGame(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqSpectateGame(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqSpectateNext(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqSpectatePrev(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ProjectileShootStart(CPacketView* packet, FSessionId sessionId);
	bool PP_C_HitscanShootStart(CPacketView* packet, FSessionId sessionId);
	bool PP_C_HitscanHit(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqReloadBullet(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqPickupItemPicker(CPacketView* packet, FSessionId sessionId);
	bool PP_C_OpenChest(CPacketView* packet, FSessionId sessionId);
	bool PP_C_CloseChest(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqInventoryInfo(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqInventoryToChest(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqChestToInventory(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqUseItem(CPacketView* packet, FSessionId sessionId);
	bool PP_C_ReqDropItem(CPacketView* packet, FSessionId sessionId);
	bool PP_C_MoveStart(CPacketView* packet, FSessionId sessionId);
	bool PP_C_RotateStart(CPacketView* packet, FSessionId sessionId);

	Stub* _stub;
	int _lastError;
};
