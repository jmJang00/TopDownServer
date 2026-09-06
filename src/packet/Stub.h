#pragma once

#include <JNet/CSession.h>
#include "Packet.h"

class Stub
{
public:
	virtual int C_ReqLoginGameServer(FSessionId sessionId, const std::wstring_view& sessionKey)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqLoginChatServer(FSessionId sessionId, const std::wstring_view& sessionKey)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_MatchStart(FSessionId sessionId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_MatchCancel(FSessionId sessionId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_SceneReady(FSessionId sessionId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_WeaponSelect(FSessionId sessionId, uint16_t weaponId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReturnToLobby(FSessionId sessionId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_AccountInfoDebug(FSessionId sessionId, int64_t accountId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_QuitGame(FSessionId sessionId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqSpectateGame(FSessionId sessionId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqSpectateNext(FSessionId sessionId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqSpectatePrev(FSessionId sessionId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ProjectileShootStart(FSessionId sessionId, int32_t clientTick)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_HitscanShootStart(FSessionId sessionId, int32_t clientTick, const Vector2& start, const Vector2& end)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_HitscanHit(FSessionId sessionId, int32_t currentTick, uint32_t shooterId, uint32_t targetId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqReloadBullet(FSessionId sessionId, int32_t clientTick)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqPickupItemPicker(FSessionId sessionId, int32_t clientTick, uint32_t entityId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_OpenChest(FSessionId sessionId, int32_t clientTick, uint32_t chestId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_CloseChest(FSessionId sessionId, int32_t clientTick, uint32_t chestId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqInventoryInfo(FSessionId sessionId, int32_t clientTick)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqInventoryToChest(FSessionId sessionId, int32_t clientTick, int32_t lastUpdateTick, int32_t lastInventoryUpdateTick, uint32_t entityId, uint32_t inventoryCursor, uint32_t chestId)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqChestToInventory(FSessionId sessionId, int32_t clientTick, int32_t lastUpdateTick, int32_t lastInventoryUpdateTick, uint32_t entityId, uint32_t chestId, uint32_t chestCursor)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqUseItem(FSessionId sessionId, int32_t clientTick, int32_t lastInventoryUpdateTick, uint32_t inventoryCursor)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_ReqDropItem(FSessionId sessionId, int32_t clientTick, int32_t lastInventoryUpdateTick, uint32_t inventoryCursor)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_MoveStart(FSessionId sessionId, int32_t clientTick, const Vector2& target)
	{
		return PH_NOT_DEFINED;
	}

	virtual int C_RotateStart(FSessionId sessionId, int32_t clientTick, float targetAngle)
	{
		return PH_NOT_DEFINED;
	}

};
