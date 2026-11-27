#include "pch.h"
#include <JNet/CPacket.h>
#include <JNet/CPacketView.h>
#include <JNet/CSession.h>
//#include <JCore/SLog.h>
#include "PacketManager.h"
#include "Packet.h"

//#undef DLOGHA()
//#define DLOGHA()

bool PacketManager::PP_C_ReqLoginGameServer(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	std::wstring_view sessionKey;
	*packet >> sessionKey;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqLoginGameServer(sessionId, sessionKey);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqLoginChatServer(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	std::wstring_view sessionKey;
	*packet >> sessionKey;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqLoginChatServer(sessionId, sessionKey);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_MatchStart(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());


	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_MatchStart(sessionId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_MatchCancel(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());


	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_MatchCancel(sessionId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_SceneReady(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());


	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_SceneReady(sessionId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_WeaponSelect(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	uint16_t weaponId;
	*packet >> weaponId;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_WeaponSelect(sessionId, weaponId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReturnToLobby(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());


	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReturnToLobby(sessionId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_AccountInfoDebug(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int64_t accountId;
	*packet >> accountId;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_AccountInfoDebug(sessionId, accountId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_QuitGame(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());


	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_QuitGame(sessionId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqSpectateGame(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());


	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqSpectateGame(sessionId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqSpectateNext(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());


	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqSpectateNext(sessionId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqSpectatePrev(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());


	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqSpectatePrev(sessionId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ProjectileShootStart(CPacketView* packet, FSessionId sessionId)
{

	int32_t clientTick;
	*packet >> clientTick;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ProjectileShootStart(sessionId, clientTick);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_HitscanShootStart(CPacketView* packet, FSessionId sessionId)
{

	int32_t clientTick;
	*packet >> clientTick;
	Vector2 start;
	*packet >> start;
	Vector2 end;
	*packet >> end;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_HitscanShootStart(sessionId, clientTick, start, end);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_HitscanHit(CPacketView* packet, FSessionId sessionId)
{

	int32_t currentTick;
	*packet >> currentTick;
	uint32_t shooterId;
	*packet >> shooterId;
	uint32_t targetId;
	*packet >> targetId;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_HitscanHit(sessionId, currentTick, shooterId, targetId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqReloadBullet(CPacketView* packet, FSessionId sessionId)
{

	int32_t clientTick;
	*packet >> clientTick;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqReloadBullet(sessionId, clientTick);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqPickupItemPicker(CPacketView* packet, FSessionId sessionId)
{

	int32_t clientTick;
	*packet >> clientTick;
	uint32_t entityId;
	*packet >> entityId;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqPickupItemPicker(sessionId, clientTick, entityId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_OpenChest(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int32_t clientTick;
	*packet >> clientTick;
	uint32_t chestId;
	*packet >> chestId;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_OpenChest(sessionId, clientTick, chestId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_CloseChest(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int32_t clientTick;
	*packet >> clientTick;
	uint32_t chestId;
	*packet >> chestId;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_CloseChest(sessionId, clientTick, chestId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqInventoryInfo(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int32_t clientTick;
	*packet >> clientTick;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqInventoryInfo(sessionId, clientTick);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqInventoryToChest(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int32_t clientTick;
	*packet >> clientTick;
	int32_t lastUpdateTick;
	*packet >> lastUpdateTick;
	int32_t lastInventoryUpdateTick;
	*packet >> lastInventoryUpdateTick;
	uint32_t entityId;
	*packet >> entityId;
	uint32_t inventoryCursor;
	*packet >> inventoryCursor;
	uint32_t chestId;
	*packet >> chestId;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqInventoryToChest(sessionId, clientTick, lastUpdateTick, lastInventoryUpdateTick, entityId, inventoryCursor, chestId);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqChestToInventory(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int32_t clientTick;
	*packet >> clientTick;
	int32_t lastUpdateTick;
	*packet >> lastUpdateTick;
	int32_t lastInventoryUpdateTick;
	*packet >> lastInventoryUpdateTick;
	uint32_t entityId;
	*packet >> entityId;
	uint32_t chestId;
	*packet >> chestId;
	uint32_t chestCursor;
	*packet >> chestCursor;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqChestToInventory(sessionId, clientTick, lastUpdateTick, lastInventoryUpdateTick, entityId, chestId, chestCursor);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqUseItem(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int32_t clientTick;
	*packet >> clientTick;
	int32_t lastInventoryUpdateTick;
	*packet >> lastInventoryUpdateTick;
	uint32_t inventoryCursor;
	*packet >> inventoryCursor;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqUseItem(sessionId, clientTick, lastInventoryUpdateTick, inventoryCursor);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_ReqDropItem(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int32_t clientTick;
	*packet >> clientTick;
	int32_t lastInventoryUpdateTick;
	*packet >> lastInventoryUpdateTick;
	uint32_t inventoryCursor;
	*packet >> inventoryCursor;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_ReqDropItem(sessionId, clientTick, lastInventoryUpdateTick, inventoryCursor);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_MoveStart(CPacketView* packet, FSessionId sessionId)
{
	DLOGHA(L"Packet", L"Recv", (unsigned char*)packet->GetBufferPtr(), packet->GetBufferSize());

	int32_t clientTick;
	*packet >> clientTick;
	Vector2 target;
	*packet >> target;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_MoveStart(sessionId, clientTick, target);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}
bool PacketManager::PP_C_RotateStart(CPacketView* packet, FSessionId sessionId)
{

	int32_t clientTick;
	*packet >> clientTick;
	float targetAngle;
	*packet >> targetAngle;

	if (packet->GetLastError() != CPacketView::Default)
	{
		DLOGA(L"Packet", L"Packet Deserialize Fail");
		return false;
	}

	_lastError = _stub->C_RotateStart(sessionId, clientTick, targetAngle);
	if (_lastError != PH_SUCCESS)
	{
		DLOGA(L"Packet", L"Packet Process Fail %d", _lastError);
		return false;
	}
	else
	{
		return true;
	}
}

bool PacketManager::PacketProc(PacketType type, CPacketView* packet, FSessionId sessionId)
{
	if (_stub == nullptr)
	{
		return false;
	}

	switch (type)
	{
	case PacketType::C_REQ_LOGIN_GAME_SERVER:
	{
		return PP_C_ReqLoginGameServer(packet, sessionId);
	}
	case PacketType::C_REQ_LOGIN_CHAT_SERVER:
	{
		return PP_C_ReqLoginChatServer(packet, sessionId);
	}
	case PacketType::C_MATCH_START:
	{
		return PP_C_MatchStart(packet, sessionId);
	}
	case PacketType::C_MATCH_CANCEL:
	{
		return PP_C_MatchCancel(packet, sessionId);
	}
	case PacketType::C_SCENE_READY:
	{
		return PP_C_SceneReady(packet, sessionId);
	}
	case PacketType::C_WEAPON_SELECT:
	{
		return PP_C_WeaponSelect(packet, sessionId);
	}
	case PacketType::C_RETURN_TO_LOBBY:
	{
		return PP_C_ReturnToLobby(packet, sessionId);
	}
	case PacketType::C_ACCOUNT_INFO_DEBUG:
	{
		return PP_C_AccountInfoDebug(packet, sessionId);
	}
	case PacketType::C_QUIT_GAME:
	{
		return PP_C_QuitGame(packet, sessionId);
	}
	case PacketType::C_REQ_SPECTATE_GAME:
	{
		return PP_C_ReqSpectateGame(packet, sessionId);
	}
	case PacketType::C_REQ_SPECTATE_NEXT:
	{
		return PP_C_ReqSpectateNext(packet, sessionId);
	}
	case PacketType::C_REQ_SPECTATE_PREV:
	{
		return PP_C_ReqSpectatePrev(packet, sessionId);
	}
	case PacketType::C_PROJECTILE_SHOOT_START:
	{
		return PP_C_ProjectileShootStart(packet, sessionId);
	}
	case PacketType::C_HITSCAN_SHOOT_START:
	{
		return PP_C_HitscanShootStart(packet, sessionId);
	}
	case PacketType::C_HITSCAN_HIT:
	{
		return PP_C_HitscanHit(packet, sessionId);
	}
	case PacketType::C_REQ_RELOAD_BULLET:
	{
		return PP_C_ReqReloadBullet(packet, sessionId);
	}
	case PacketType::C_REQ_PICKUP_ITEM_PICKER:
	{
		return PP_C_ReqPickupItemPicker(packet, sessionId);
	}
	case PacketType::C_OPEN_CHEST:
	{
		return PP_C_OpenChest(packet, sessionId);
	}
	case PacketType::C_CLOSE_CHEST:
	{
		return PP_C_CloseChest(packet, sessionId);
	}
	case PacketType::C_REQ_INVENTORY_INFO:
	{
		return PP_C_ReqInventoryInfo(packet, sessionId);
	}
	case PacketType::C_REQ_INVENTORY_TO_CHEST:
	{
		return PP_C_ReqInventoryToChest(packet, sessionId);
	}
	case PacketType::C_REQ_CHEST_TO_INVENTORY:
	{
		return PP_C_ReqChestToInventory(packet, sessionId);
	}
	case PacketType::C_REQ_USE_ITEM:
	{
		return PP_C_ReqUseItem(packet, sessionId);
	}
	case PacketType::C_REQ_DROP_ITEM:
	{
		return PP_C_ReqDropItem(packet, sessionId);
	}
	case PacketType::C_MOVE_START:
	{
		return PP_C_MoveStart(packet, sessionId);
	}
	case PacketType::C_ROTATE_START:
	{
		return PP_C_RotateStart(packet, sessionId);
	}
	default:
		return false;
	}
}
