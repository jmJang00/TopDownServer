#pragma once

#include <JNet/CSession.h>
#include <JNet/INetworkEntity.h>
#include "Packet.h"

class CNetServer;
class CNetClient;
class DummyClient;

struct MessageArgs
{
	MessageArgs(PacketType protocol_)
        : protocol(protocol_)
    {
    }

	PacketType protocol;
};

struct S_ResLoginGameServerArgs : public MessageArgs
{
	S_ResLoginGameServerArgs(bool loginOk_, const AccountInfo& account_, PacketType protocol_ = PacketType::S_RES_LOGIN_GAME_SERVER)
		: MessageArgs(protocol_)
		, loginOk(loginOk_)
		, account(account_)
	{
	}

	bool loginOk;
	AccountInfo account;
};

struct S_ResLoginChatServerArgs : public MessageArgs
{
	S_ResLoginChatServerArgs(bool loginOk_, PacketType protocol_ = PacketType::S_RES_LOGIN_CHAT_SERVER)
		: MessageArgs(protocol_)
		, loginOk(loginOk_)
	{
	}

	bool loginOk;
};

struct S_NtfAccountInfoArgs : public MessageArgs
{
	S_NtfAccountInfoArgs(const FBufferView<AccountInfo>& account_, PacketType protocol_ = PacketType::S_NTF_ACCOUNT_INFO)
		: MessageArgs(protocol_)
		, account(account_)
	{
	}

	FBufferView<AccountInfo> account;
};

struct S_NtfCreateMyCharacterArgs : public MessageArgs
{
	S_NtfCreateMyCharacterArgs(int32_t serverTick_, uint32_t entityId_, uint16_t health_, uint16_t weaponId_, PacketType protocol_ = PacketType::S_NTF_CREATE_MY_CHARACTER)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, entityId(entityId_)
		, health(health_)
		, weaponId(weaponId_)
	{
	}

	int32_t serverTick;
	uint32_t entityId;
	uint16_t health;
	uint16_t weaponId;
};

struct S_NtfCreateOtherCharacterArgs : public MessageArgs
{
	S_NtfCreateOtherCharacterArgs(int32_t serverTick_, uint32_t entityId_, uint16_t health_, uint16_t weaponId_, int32_t accountId_, bool isBot_, PacketType protocol_ = PacketType::S_NTF_CREATE_OTHER_CHARACTER)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, entityId(entityId_)
		, health(health_)
		, weaponId(weaponId_)
		, accountId(accountId_)
		, isBot(isBot_)
	{
	}

	int32_t serverTick;
	uint32_t entityId;
	uint16_t health;
	uint16_t weaponId;
	int32_t accountId;
	bool isBot;
};

struct S_DeleteCharacterArgs : public MessageArgs
{
	S_DeleteCharacterArgs(int32_t serverTick_, uint32_t id_, PacketType protocol_ = PacketType::S_DELETE_CHARACTER)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, id(id_)
	{
	}

	int32_t serverTick;
	uint32_t id;
};

struct S_MatchFoundArgs : public MessageArgs
{
	S_MatchFoundArgs(bool success_, PacketType protocol_ = PacketType::S_MATCH_FOUND)
		: MessageArgs(protocol_)
		, success(success_)
	{
	}

	bool success;
};

struct S_GameStartArgs : public MessageArgs
{
	S_GameStartArgs(bool success_, int32_t tick_, PacketType protocol_ = PacketType::S_GAME_START)
		: MessageArgs(protocol_)
		, success(success_)
		, tick(tick_)
	{
	}

	bool success;
	int32_t tick;
};

struct S_GameEndArgs : public MessageArgs
{
	S_GameEndArgs(bool win_, const FBufferView<ResultInfo>& resultInfo_, PacketType protocol_ = PacketType::S_GAME_END)
		: MessageArgs(protocol_)
		, win(win_)
		, resultInfo(resultInfo_)
	{
	}

	bool win;
	FBufferView<ResultInfo> resultInfo;
};

struct S_ReturnToLobbyArgs : public MessageArgs
{
	S_ReturnToLobbyArgs(PacketType protocol_ = PacketType::S_RETURN_TO_LOBBY)
		: MessageArgs(protocol_)
	{
	}

};

struct S_NtfSpectateUserArgs : public MessageArgs
{
	S_NtfSpectateUserArgs(int32_t tick_, uint32_t entityId_, PacketType protocol_ = PacketType::S_NTF_SPECTATE_USER)
		: MessageArgs(protocol_)
		, tick(tick_)
		, entityId(entityId_)
	{
	}

	int32_t tick;
	uint32_t entityId;
};

struct S_ProjectileShootStartArgs : public MessageArgs
{
	S_ProjectileShootStartArgs(int32_t acceptTick_, uint32_t id_, PacketType protocol_ = PacketType::S_PROJECTILE_SHOOT_START)
		: MessageArgs(protocol_)
		, acceptTick(acceptTick_)
		, id(id_)
	{
	}

	int32_t acceptTick;
	uint32_t id;
};

struct S_SpawnProjectileArgs : public MessageArgs
{
	S_SpawnProjectileArgs(int32_t acceptTick_, uint32_t id_, const Vector2& spawnPos_, const Vector2& targetPos_, PacketType protocol_ = PacketType::S_SPAWN_PROJECTILE)
		: MessageArgs(protocol_)
		, acceptTick(acceptTick_)
		, id(id_)
		, spawnPos(spawnPos_)
		, targetPos(targetPos_)
	{
	}

	int32_t acceptTick;
	uint32_t id;
	Vector2 spawnPos;
	Vector2 targetPos;
};

struct S_DespawnProjectileArgs : public MessageArgs
{
	S_DespawnProjectileArgs(int32_t acceptTick_, uint32_t id_, PacketType protocol_ = PacketType::S_DESPAWN_PROJECTILE)
		: MessageArgs(protocol_)
		, acceptTick(acceptTick_)
		, id(id_)
	{
	}

	int32_t acceptTick;
	uint32_t id;
};

struct S_ProjectileHitArgs : public MessageArgs
{
	S_ProjectileHitArgs(int32_t acceptTick_, uint16_t damage_, uint32_t bulletId_, uint32_t collisionId_, PacketType protocol_ = PacketType::S_PROJECTILE_HIT)
		: MessageArgs(protocol_)
		, acceptTick(acceptTick_)
		, damage(damage_)
		, bulletId(bulletId_)
		, collisionId(collisionId_)
	{
	}

	int32_t acceptTick;
	uint16_t damage;
	uint32_t bulletId;
	uint32_t collisionId;
};

struct S_HitscanShootStartArgs : public MessageArgs
{
	S_HitscanShootStartArgs(int32_t acceptTick_, uint32_t entityId_, const Vector2& start_, const Vector2& end_, PacketType protocol_ = PacketType::S_HITSCAN_SHOOT_START)
		: MessageArgs(protocol_)
		, acceptTick(acceptTick_)
		, entityId(entityId_)
		, start(start_)
		, end(end_)
	{
	}

	int32_t acceptTick;
	uint32_t entityId;
	Vector2 start;
	Vector2 end;
};

struct S_NtfHitscanShootStartArgs : public MessageArgs
{
	S_NtfHitscanShootStartArgs(int32_t accpetTick_, uint32_t accountId_, PacketType protocol_ = PacketType::S_NTF_HITSCAN_SHOOT_START)
		: MessageArgs(protocol_)
		, accpetTick(accpetTick_)
		, accountId(accountId_)
	{
	}

	int32_t accpetTick;
	uint32_t accountId;
};

struct S_NtfHitscanShootStateArgs : public MessageArgs
{
	S_NtfHitscanShootStateArgs(int32_t serverTick_, uint32_t accountId_, uint64_t bulletMaskLow_, uint64_t bulletMaskHigh_, int32_t baseTick_, PacketType protocol_ = PacketType::S_NTF_HITSCAN_SHOOT_STATE)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, accountId(accountId_)
		, bulletMaskLow(bulletMaskLow_)
		, bulletMaskHigh(bulletMaskHigh_)
		, baseTick(baseTick_)
	{
	}

	int32_t serverTick;
	uint32_t accountId;
	uint64_t bulletMaskLow;
	uint64_t bulletMaskHigh;
	int32_t baseTick;
};

struct S_HitscanHitArgs : public MessageArgs
{
	S_HitscanHitArgs(int32_t serverTick_, uint16_t damage_, uint32_t shooterId_, uint32_t targetId_, PacketType protocol_ = PacketType::S_HITSCAN_HIT)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, damage(damage_)
		, shooterId(shooterId_)
		, targetId(targetId_)
	{
	}

	int32_t serverTick;
	uint16_t damage;
	uint32_t shooterId;
	uint32_t targetId;
};

struct S_NtfUpdateBulletArgs : public MessageArgs
{
	S_NtfUpdateBulletArgs(int32_t serverTick_, uint16_t bulletCount_, PacketType protocol_ = PacketType::S_NTF_UPDATE_BULLET)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, bulletCount(bulletCount_)
	{
	}

	int32_t serverTick;
	uint16_t bulletCount;
};

struct S_NtfSpawnItemPickerArgs : public MessageArgs
{
	S_NtfSpawnItemPickerArgs(int32_t serverTick_, uint32_t entityId_, uint32_t itemType_, float targetX_, float targetY_, PacketType protocol_ = PacketType::S_NTF_SPAWN_ITEM_PICKER)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, entityId(entityId_)
		, itemType(itemType_)
		, targetX(targetX_)
		, targetY(targetY_)
	{
	}

	int32_t serverTick;
	uint32_t entityId;
	uint32_t itemType;
	float targetX;
	float targetY;
};

struct S_NtfDespawnItemPickerArgs : public MessageArgs
{
	S_NtfDespawnItemPickerArgs(int32_t serverTick_, uint32_t entityId_, uint32_t itemType_, bool isObtained_, uint32_t obtainEntityId_, PacketType protocol_ = PacketType::S_NTF_DESPAWN_ITEM_PICKER)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, entityId(entityId_)
		, itemType(itemType_)
		, isObtained(isObtained_)
		, obtainEntityId(obtainEntityId_)
	{
	}

	int32_t serverTick;
	uint32_t entityId;
	uint32_t itemType;
	bool isObtained;
	uint32_t obtainEntityId;
};

struct S_NtfCreateChestArgs : public MessageArgs
{
	S_NtfCreateChestArgs(int32_t serverTick_, uint32_t entityId_, const Vector2& target_, PacketType protocol_ = PacketType::S_NTF_CREATE_CHEST)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, entityId(entityId_)
		, target(target_)
	{
	}

	int32_t serverTick;
	uint32_t entityId;
	Vector2 target;
};

struct S_NtfDestroyChestArgs : public MessageArgs
{
	S_NtfDestroyChestArgs(int32_t serverTick_, uint32_t entityId_, PacketType protocol_ = PacketType::S_NTF_DESTROY_CHEST)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, entityId(entityId_)
	{
	}

	int32_t serverTick;
	uint32_t entityId;
};

struct S_OpenChestArgs : public MessageArgs
{
	S_OpenChestArgs(int32_t serverTick_, uint32_t chestId_, uint16_t resultCode_, PacketType protocol_ = PacketType::S_OPEN_CHEST)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, chestId(chestId_)
		, resultCode(resultCode_)
	{
	}

	int32_t serverTick;
	uint32_t chestId;
	uint16_t resultCode;
};

struct S_CloseChestArgs : public MessageArgs
{
	S_CloseChestArgs(int32_t clientTick_, uint32_t chestId_, uint16_t resultCode_, PacketType protocol_ = PacketType::S_CLOSE_CHEST)
		: MessageArgs(protocol_)
		, clientTick(clientTick_)
		, chestId(chestId_)
		, resultCode(resultCode_)
	{
	}

	int32_t clientTick;
	uint32_t chestId;
	uint16_t resultCode;
};

struct S_NtfChestInfoArgs : public MessageArgs
{
	S_NtfChestInfoArgs(int32_t serverTick_, uint32_t chestId_, const FBufferView<ItemElem>& itemLists_, PacketType protocol_ = PacketType::S_NTF_CHEST_INFO)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, chestId(chestId_)
		, itemLists(itemLists_)
	{
	}

	int32_t serverTick;
	uint32_t chestId;
	FBufferView<ItemElem> itemLists;
};

struct S_ResInventoryInfoArgs : public MessageArgs
{
	S_ResInventoryInfoArgs(int32_t serverTick_, const FBufferView<ItemElem>& itemLists_, PacketType protocol_ = PacketType::S_RES_INVENTORY_INFO)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, itemLists(itemLists_)
	{
	}

	int32_t serverTick;
	FBufferView<ItemElem> itemLists;
};

struct S_ResInventoryToChestArgs : public MessageArgs
{
	S_ResInventoryToChestArgs(int32_t serverTick_, uint16_t resultCode_, PacketType protocol_ = PacketType::S_RES_INVENTORY_TO_CHEST)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, resultCode(resultCode_)
	{
	}

	int32_t serverTick;
	uint16_t resultCode;
};

struct S_ResChestToInventoryArgs : public MessageArgs
{
	S_ResChestToInventoryArgs(int32_t serverTick_, uint16_t resultCode_, PacketType protocol_ = PacketType::S_RES_CHEST_TO_INVENTORY)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
		, resultCode(resultCode_)
	{
	}

	int32_t serverTick;
	uint16_t resultCode;
};

struct S_MoveStartArgs : public MessageArgs
{
	S_MoveStartArgs(int32_t acceptTick_, uint32_t id_, const Vector2& target_, PacketType protocol_ = PacketType::S_MOVE_START)
		: MessageArgs(protocol_)
		, acceptTick(acceptTick_)
		, id(id_)
		, target(target_)
	{
	}

	int32_t acceptTick;
	uint32_t id;
	Vector2 target;
};

struct S_MoveStateArgs : public MessageArgs
{
	S_MoveStateArgs(int32_t currentTick_, uint32_t id_, const Vector2& pos_, const Vector2& target_, PacketType protocol_ = PacketType::S_MOVE_STATE)
		: MessageArgs(protocol_)
		, currentTick(currentTick_)
		, id(id_)
		, pos(pos_)
		, target(target_)
	{
	}

	int32_t currentTick;
	uint32_t id;
	Vector2 pos;
	Vector2 target;
};

struct S_TickSyncArgs : public MessageArgs
{
	S_TickSyncArgs(int32_t serverTick_, PacketType protocol_ = PacketType::S_TICK_SYNC)
		: MessageArgs(protocol_)
		, serverTick(serverTick_)
	{
	}

	int32_t serverTick;
};

struct S_RotateStartArgs : public MessageArgs
{
	S_RotateStartArgs(int32_t acceptTick_, uint32_t id_, float targetAngle_, PacketType protocol_ = PacketType::S_ROTATE_START)
		: MessageArgs(protocol_)
		, acceptTick(acceptTick_)
		, id(id_)
		, targetAngle(targetAngle_)
	{
	}

	int32_t acceptTick;
	uint32_t id;
	float targetAngle;
};

struct S_RotateStateArgs : public MessageArgs
{
	S_RotateStateArgs(int32_t acceptTick_, uint32_t id_, float currentAngle_, float targetAngle_, PacketType protocol_ = PacketType::S_ROTATE_STATE)
		: MessageArgs(protocol_)
		, acceptTick(acceptTick_)
		, id(id_)
		, currentAngle(currentAngle_)
		, targetAngle(targetAngle_)
	{
	}

	int32_t acceptTick;
	uint32_t id;
	float currentAngle;
	float targetAngle;
};


class Proxy
{
public:
	Proxy(CNetServer* server)
	{
		_server = server;
	}

public:
	bool S_ResLoginGameServer(FSessionId sessionId, bool loginOk, const AccountInfo& account);
	bool S_ResLoginGameServer(FSessionId* sessionIds, size_t cnt, bool loginOk, const AccountInfo& account);
	bool S_ResLoginGameServer(FSessionId sessionId, const S_ResLoginGameServerArgs* args);
	bool S_ResLoginGameServer(FSessionId* sessionIds, size_t cnt, const S_ResLoginGameServerArgs* args);

	bool S_ResLoginChatServer(FSessionId sessionId, bool loginOk);
	bool S_ResLoginChatServer(FSessionId* sessionIds, size_t cnt, bool loginOk);
	bool S_ResLoginChatServer(FSessionId sessionId, const S_ResLoginChatServerArgs* args);
	bool S_ResLoginChatServer(FSessionId* sessionIds, size_t cnt, const S_ResLoginChatServerArgs* args);

	bool S_NtfAccountInfo(FSessionId sessionId, const FBufferView<AccountInfo>& account);
	bool S_NtfAccountInfo(FSessionId* sessionIds, size_t cnt, const FBufferView<AccountInfo>& account);
	bool S_NtfAccountInfo(FSessionId sessionId, const S_NtfAccountInfoArgs* args);
	bool S_NtfAccountInfo(FSessionId* sessionIds, size_t cnt, const S_NtfAccountInfoArgs* args);

	bool S_NtfCreateMyCharacter(FSessionId sessionId, int32_t serverTick, uint32_t entityId, uint16_t health, uint16_t weaponId);
	bool S_NtfCreateMyCharacter(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, uint16_t health, uint16_t weaponId);
	bool S_NtfCreateMyCharacter(FSessionId sessionId, const S_NtfCreateMyCharacterArgs* args);
	bool S_NtfCreateMyCharacter(FSessionId* sessionIds, size_t cnt, const S_NtfCreateMyCharacterArgs* args);

	bool S_NtfCreateOtherCharacter(FSessionId sessionId, int32_t serverTick, uint32_t entityId, uint16_t health, uint16_t weaponId, int32_t accountId, bool isBot);
	bool S_NtfCreateOtherCharacter(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, uint16_t health, uint16_t weaponId, int32_t accountId, bool isBot);
	bool S_NtfCreateOtherCharacter(FSessionId sessionId, const S_NtfCreateOtherCharacterArgs* args);
	bool S_NtfCreateOtherCharacter(FSessionId* sessionIds, size_t cnt, const S_NtfCreateOtherCharacterArgs* args);

	bool S_DeleteCharacter(FSessionId sessionId, int32_t serverTick, uint32_t id);
	bool S_DeleteCharacter(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t id);
	bool S_DeleteCharacter(FSessionId sessionId, const S_DeleteCharacterArgs* args);
	bool S_DeleteCharacter(FSessionId* sessionIds, size_t cnt, const S_DeleteCharacterArgs* args);

	bool S_MatchFound(FSessionId sessionId, bool success);
	bool S_MatchFound(FSessionId* sessionIds, size_t cnt, bool success);
	bool S_MatchFound(FSessionId sessionId, const S_MatchFoundArgs* args);
	bool S_MatchFound(FSessionId* sessionIds, size_t cnt, const S_MatchFoundArgs* args);

	bool S_GameStart(FSessionId sessionId, bool success, int32_t tick);
	bool S_GameStart(FSessionId* sessionIds, size_t cnt, bool success, int32_t tick);
	bool S_GameStart(FSessionId sessionId, const S_GameStartArgs* args);
	bool S_GameStart(FSessionId* sessionIds, size_t cnt, const S_GameStartArgs* args);

	bool S_GameEnd(FSessionId sessionId, bool win, const FBufferView<ResultInfo>& resultInfo);
	bool S_GameEnd(FSessionId* sessionIds, size_t cnt, bool win, const FBufferView<ResultInfo>& resultInfo);
	bool S_GameEnd(FSessionId sessionId, const S_GameEndArgs* args);
	bool S_GameEnd(FSessionId* sessionIds, size_t cnt, const S_GameEndArgs* args);

	bool S_ReturnToLobby(FSessionId sessionId);
	bool S_ReturnToLobby(FSessionId* sessionIds, size_t cnt);
	bool S_ReturnToLobby(FSessionId sessionId, const S_ReturnToLobbyArgs* args);
	bool S_ReturnToLobby(FSessionId* sessionIds, size_t cnt, const S_ReturnToLobbyArgs* args);

	bool S_NtfSpectateUser(FSessionId sessionId, int32_t tick, uint32_t entityId);
	bool S_NtfSpectateUser(FSessionId* sessionIds, size_t cnt, int32_t tick, uint32_t entityId);
	bool S_NtfSpectateUser(FSessionId sessionId, const S_NtfSpectateUserArgs* args);
	bool S_NtfSpectateUser(FSessionId* sessionIds, size_t cnt, const S_NtfSpectateUserArgs* args);

	bool S_ProjectileShootStart(FSessionId sessionId, int32_t acceptTick, uint32_t id);
	bool S_ProjectileShootStart(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id);
	bool S_ProjectileShootStart(FSessionId sessionId, const S_ProjectileShootStartArgs* args);
	bool S_ProjectileShootStart(FSessionId* sessionIds, size_t cnt, const S_ProjectileShootStartArgs* args);

	bool S_SpawnProjectile(FSessionId sessionId, int32_t acceptTick, uint32_t id, const Vector2& spawnPos, const Vector2& targetPos);
	bool S_SpawnProjectile(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id, const Vector2& spawnPos, const Vector2& targetPos);
	bool S_SpawnProjectile(FSessionId sessionId, const S_SpawnProjectileArgs* args);
	bool S_SpawnProjectile(FSessionId* sessionIds, size_t cnt, const S_SpawnProjectileArgs* args);

	bool S_DespawnProjectile(FSessionId sessionId, int32_t acceptTick, uint32_t id);
	bool S_DespawnProjectile(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id);
	bool S_DespawnProjectile(FSessionId sessionId, const S_DespawnProjectileArgs* args);
	bool S_DespawnProjectile(FSessionId* sessionIds, size_t cnt, const S_DespawnProjectileArgs* args);

	bool S_ProjectileHit(FSessionId sessionId, int32_t acceptTick, uint16_t damage, uint32_t bulletId, uint32_t collisionId);
	bool S_ProjectileHit(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint16_t damage, uint32_t bulletId, uint32_t collisionId);
	bool S_ProjectileHit(FSessionId sessionId, const S_ProjectileHitArgs* args);
	bool S_ProjectileHit(FSessionId* sessionIds, size_t cnt, const S_ProjectileHitArgs* args);

	bool S_HitscanShootStart(FSessionId sessionId, int32_t acceptTick, uint32_t entityId, const Vector2& start, const Vector2& end);
	bool S_HitscanShootStart(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t entityId, const Vector2& start, const Vector2& end);
	bool S_HitscanShootStart(FSessionId sessionId, const S_HitscanShootStartArgs* args);
	bool S_HitscanShootStart(FSessionId* sessionIds, size_t cnt, const S_HitscanShootStartArgs* args);

	bool S_NtfHitscanShootStart(FSessionId sessionId, int32_t accpetTick, uint32_t accountId);
	bool S_NtfHitscanShootStart(FSessionId* sessionIds, size_t cnt, int32_t accpetTick, uint32_t accountId);
	bool S_NtfHitscanShootStart(FSessionId sessionId, const S_NtfHitscanShootStartArgs* args);
	bool S_NtfHitscanShootStart(FSessionId* sessionIds, size_t cnt, const S_NtfHitscanShootStartArgs* args);

	bool S_NtfHitscanShootState(FSessionId sessionId, int32_t serverTick, uint32_t accountId, uint64_t bulletMaskLow, uint64_t bulletMaskHigh, int32_t baseTick);
	bool S_NtfHitscanShootState(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t accountId, uint64_t bulletMaskLow, uint64_t bulletMaskHigh, int32_t baseTick);
	bool S_NtfHitscanShootState(FSessionId sessionId, const S_NtfHitscanShootStateArgs* args);
	bool S_NtfHitscanShootState(FSessionId* sessionIds, size_t cnt, const S_NtfHitscanShootStateArgs* args);

	bool S_HitscanHit(FSessionId sessionId, int32_t serverTick, uint16_t damage, uint32_t shooterId, uint32_t targetId);
	bool S_HitscanHit(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint16_t damage, uint32_t shooterId, uint32_t targetId);
	bool S_HitscanHit(FSessionId sessionId, const S_HitscanHitArgs* args);
	bool S_HitscanHit(FSessionId* sessionIds, size_t cnt, const S_HitscanHitArgs* args);

	bool S_NtfUpdateBullet(FSessionId sessionId, int32_t serverTick, uint16_t bulletCount);
	bool S_NtfUpdateBullet(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint16_t bulletCount);
	bool S_NtfUpdateBullet(FSessionId sessionId, const S_NtfUpdateBulletArgs* args);
	bool S_NtfUpdateBullet(FSessionId* sessionIds, size_t cnt, const S_NtfUpdateBulletArgs* args);

	bool S_NtfSpawnItemPicker(FSessionId sessionId, int32_t serverTick, uint32_t entityId, uint32_t itemType, float targetX, float targetY);
	bool S_NtfSpawnItemPicker(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, uint32_t itemType, float targetX, float targetY);
	bool S_NtfSpawnItemPicker(FSessionId sessionId, const S_NtfSpawnItemPickerArgs* args);
	bool S_NtfSpawnItemPicker(FSessionId* sessionIds, size_t cnt, const S_NtfSpawnItemPickerArgs* args);

	bool S_NtfDespawnItemPicker(FSessionId sessionId, int32_t serverTick, uint32_t entityId, uint32_t itemType, bool isObtained, uint32_t obtainEntityId);
	bool S_NtfDespawnItemPicker(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, uint32_t itemType, bool isObtained, uint32_t obtainEntityId);
	bool S_NtfDespawnItemPicker(FSessionId sessionId, const S_NtfDespawnItemPickerArgs* args);
	bool S_NtfDespawnItemPicker(FSessionId* sessionIds, size_t cnt, const S_NtfDespawnItemPickerArgs* args);

	bool S_NtfCreateChest(FSessionId sessionId, int32_t serverTick, uint32_t entityId, const Vector2& target);
	bool S_NtfCreateChest(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, const Vector2& target);
	bool S_NtfCreateChest(FSessionId sessionId, const S_NtfCreateChestArgs* args);
	bool S_NtfCreateChest(FSessionId* sessionIds, size_t cnt, const S_NtfCreateChestArgs* args);

	bool S_NtfDestroyChest(FSessionId sessionId, int32_t serverTick, uint32_t entityId);
	bool S_NtfDestroyChest(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId);
	bool S_NtfDestroyChest(FSessionId sessionId, const S_NtfDestroyChestArgs* args);
	bool S_NtfDestroyChest(FSessionId* sessionIds, size_t cnt, const S_NtfDestroyChestArgs* args);

	bool S_OpenChest(FSessionId sessionId, int32_t serverTick, uint32_t chestId, uint16_t resultCode);
	bool S_OpenChest(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t chestId, uint16_t resultCode);
	bool S_OpenChest(FSessionId sessionId, const S_OpenChestArgs* args);
	bool S_OpenChest(FSessionId* sessionIds, size_t cnt, const S_OpenChestArgs* args);

	bool S_CloseChest(FSessionId sessionId, int32_t clientTick, uint32_t chestId, uint16_t resultCode);
	bool S_CloseChest(FSessionId* sessionIds, size_t cnt, int32_t clientTick, uint32_t chestId, uint16_t resultCode);
	bool S_CloseChest(FSessionId sessionId, const S_CloseChestArgs* args);
	bool S_CloseChest(FSessionId* sessionIds, size_t cnt, const S_CloseChestArgs* args);

	bool S_NtfChestInfo(FSessionId sessionId, int32_t serverTick, uint32_t chestId, const FBufferView<ItemElem>& itemLists);
	bool S_NtfChestInfo(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t chestId, const FBufferView<ItemElem>& itemLists);
	bool S_NtfChestInfo(FSessionId sessionId, const S_NtfChestInfoArgs* args);
	bool S_NtfChestInfo(FSessionId* sessionIds, size_t cnt, const S_NtfChestInfoArgs* args);

	bool S_ResInventoryInfo(FSessionId sessionId, int32_t serverTick, const FBufferView<ItemElem>& itemLists);
	bool S_ResInventoryInfo(FSessionId* sessionIds, size_t cnt, int32_t serverTick, const FBufferView<ItemElem>& itemLists);
	bool S_ResInventoryInfo(FSessionId sessionId, const S_ResInventoryInfoArgs* args);
	bool S_ResInventoryInfo(FSessionId* sessionIds, size_t cnt, const S_ResInventoryInfoArgs* args);

	bool S_ResInventoryToChest(FSessionId sessionId, int32_t serverTick, uint16_t resultCode);
	bool S_ResInventoryToChest(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint16_t resultCode);
	bool S_ResInventoryToChest(FSessionId sessionId, const S_ResInventoryToChestArgs* args);
	bool S_ResInventoryToChest(FSessionId* sessionIds, size_t cnt, const S_ResInventoryToChestArgs* args);

	bool S_ResChestToInventory(FSessionId sessionId, int32_t serverTick, uint16_t resultCode);
	bool S_ResChestToInventory(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint16_t resultCode);
	bool S_ResChestToInventory(FSessionId sessionId, const S_ResChestToInventoryArgs* args);
	bool S_ResChestToInventory(FSessionId* sessionIds, size_t cnt, const S_ResChestToInventoryArgs* args);

	bool S_MoveStart(FSessionId sessionId, int32_t acceptTick, uint32_t id, const Vector2& target);
	bool S_MoveStart(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id, const Vector2& target);
	bool S_MoveStart(FSessionId sessionId, const S_MoveStartArgs* args);
	bool S_MoveStart(FSessionId* sessionIds, size_t cnt, const S_MoveStartArgs* args);

	bool S_MoveState(FSessionId sessionId, int32_t currentTick, uint32_t id, const Vector2& pos, const Vector2& target);
	bool S_MoveState(FSessionId* sessionIds, size_t cnt, int32_t currentTick, uint32_t id, const Vector2& pos, const Vector2& target);
	bool S_MoveState(FSessionId sessionId, const S_MoveStateArgs* args);
	bool S_MoveState(FSessionId* sessionIds, size_t cnt, const S_MoveStateArgs* args);

	bool S_TickSync(FSessionId sessionId, int32_t serverTick);
	bool S_TickSync(FSessionId* sessionIds, size_t cnt, int32_t serverTick);
	bool S_TickSync(FSessionId sessionId, const S_TickSyncArgs* args);
	bool S_TickSync(FSessionId* sessionIds, size_t cnt, const S_TickSyncArgs* args);

	bool S_RotateStart(FSessionId sessionId, int32_t acceptTick, uint32_t id, float targetAngle);
	bool S_RotateStart(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id, float targetAngle);
	bool S_RotateStart(FSessionId sessionId, const S_RotateStartArgs* args);
	bool S_RotateStart(FSessionId* sessionIds, size_t cnt, const S_RotateStartArgs* args);

	bool S_RotateState(FSessionId sessionId, int32_t acceptTick, uint32_t id, float currentAngle, float targetAngle);
	bool S_RotateState(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id, float currentAngle, float targetAngle);
	bool S_RotateState(FSessionId sessionId, const S_RotateStateArgs* args);
	bool S_RotateState(FSessionId* sessionIds, size_t cnt, const S_RotateStateArgs* args);


	bool Send(FSessionId* sessionIds, size_t cnt, const MessageArgs* args);
	bool Send(FSessionId sessionId, const MessageArgs* args);

private:
	CNetServer* _server;

};
