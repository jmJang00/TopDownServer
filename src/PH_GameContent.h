#pragma once
#include "Stub.h"

class CGameContent;
class CTopDownServer;
class Proxy;
class CSectorManager;

class PH_GameContent : public Stub
{
public: 
	PH_GameContent(CGameContent* content, CTopDownServer* server, CSectorManager* sector);

	int C_MatchStart(FSessionId sessionId) override;

	int C_MatchCancel(FSessionId sessionId) override;

	int C_MoveStart(FSessionId sessionId, int32_t clientTick, const Vector2& target) override;

	int C_RotateStart(FSessionId sessionId, int32_t clientTick, float targetAngle) override;

	int C_ProjectileShootStart(FSessionId sessionId, int32_t clientTick) override;

	int C_ReturnToLobby(FSessionId sessionId) override;

	int C_SceneReady(FSessionId sessionId) override;

	int C_WeaponSelect(FSessionId sessionId, uint16_t weaponId) override;

	int C_OpenChest(FSessionId sessionId, int32_t clientTick, uint32_t chestId) override;

	int C_CloseChest(FSessionId sessionId, int32_t clientTick, uint32_t chestId) override;

	int C_ReqInventoryToChest(FSessionId sessionId, int32_t clientTick, 
		int32_t lastUpdateTick, int32_t lastInventoryUpdateTick, 
		uint32_t entityId, uint32_t inventoryCursor, uint32_t chestId) override;

	int C_ReqChestToInventory(FSessionId sessionId, int32_t clientTick, 
		int32_t lastUpdateTick, int32_t lastInventoryUpdateTick, 
		uint32_t entityId, uint32_t chestId, uint32_t chestCursor) override;

	int C_ReqInventoryInfo(FSessionId sessionId, int32_t clientTick) override;

	int C_QuitGame(FSessionId sessionId) override;

	int C_ReqSpectateGame(FSessionId sessionId) override;

	int C_ReqSpectateNext(FSessionId sessionId) override;

	int C_ReqSpectatePrev(FSessionId sessionId) override;

	int C_ReqReloadBullet(FSessionId sessionId, int32_t clientTick) override;

	int C_HitscanShootStart(FSessionId sessionId, int32_t clientTick, const Vector2& start, const Vector2& end) override;

	int C_HitscanHit(FSessionId sessionId, int32_t currentTick, 
		uint32_t shooterId, uint32_t targetId) override;

	int C_ReqUseItem(FSessionId sessionId, int32_t clientTick, int32_t lastInventoryUpdateTick, uint32_t inventoryCursor);

	int C_ReqDropItem(FSessionId sessionId, int32_t clientTick, int32_t lastInventoryUpdateTick, uint32_t inventoryCursor);

private:
	CGameContent* _content;
	Proxy* _proxy;
	CTopDownServer* _server;
	CSectorManager* _sector;
};
