#include "pch.h"
#include <JNet/CContentManager.h>
#include "PH_GameContent.h"
#include "CGameContent.h"
#include "Proxy.h"
#include "Player.h"
#include "CEntity.h"
#include "CTickScheduler.h"
#include "Character.h"
#include "CTopDownServer.h"
#include "CEntityManager.h"
#include "CSectorManager.h"
#include "CSpawnManager.h"
#include "GridMap.h"

PH_GameContent::PH_GameContent(CGameContent* content, CTopDownServer* server, CSectorManager* sector)
	: _content(content)
{
	_proxy = _content->_proxy;
	_server = server;
	_sector = sector;
}

int PH_GameContent::C_MatchStart(FSessionId sessionId)
{
	// 재접속 중에 가끔 올 때가 있다
	return PH_SUCCESS;
}

int PH_GameContent::C_MatchCancel(FSessionId sessionId)
{
	return PH_SUCCESS;
}

int PH_GameContent::C_MoveStart(FSessionId sessionId, int32_t clientTick, const Vector2& target)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
	{
		return PH_SUCCESS;
	}

	Character* character = player->character;
	if (!character)
	{
		return PH_SUCCESS;
	}

	int tick = _content->GetTickScheduler()->GetCurrentTick();
	if (!character->ValidateInputTick(clientTick, tick, true))
	{
		_proxy->S_MoveStart(sessionId, -1, character->GetId(), target);
		return PH_SUCCESS;
	}

	if (!character->AddMoveInput(tick, clientTick, target))
	{
		_proxy->S_MoveStart(sessionId, -1, character->GetId(), target);
		DLOGA(L"Content", L"AddMoveInput Fail");
	}

	return PH_SUCCESS;
}

int PH_GameContent::C_RotateStart(FSessionId sessionId, int32_t clientTick, float targetAngle)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
	{
		return PH_SUCCESS;
	}

	Character* character = player->character;
	if (!character)
	{
		return PH_SUCCESS;
	}

	int tick = _content->GetTickScheduler()->GetCurrentTick();
	if (!character->ValidateInputTick(clientTick, tick, true))
	{
		_proxy->S_RotateStart(sessionId, -1, character->GetId(), targetAngle);
		return PH_SUCCESS;
	}

	if (!character->AddRotateInput(tick, clientTick, targetAngle))
	{
		_proxy->S_RotateStart(sessionId, -1, character->GetId(), targetAngle);
		DLOGA(L"Content", L"AddRotateInput Fail");
	}

	return PH_SUCCESS;
}

int PH_GameContent::C_ProjectileShootStart(FSessionId sessionId, int32_t clientTick)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
	{
		return PH_SUCCESS;
	}

	Character* character = player->character;
	if (!character || player->weapon != WeaponType::Rifle)
	{
		return PH_SUCCESS;
	}

	int tick = _content->GetTickScheduler()->GetCurrentTick();
	if (!character->ValidateInputTick(clientTick, tick, true))
	{
		//DLOGA(L"ShootStart", L"tick %d", tick);
		return PH_SUCCESS;
	}

	if (!character->AddProjectileInput(tick, clientTick))
	{
		DLOGA(L"Content", L"AddProjectileInput Fail");
	}

	return PH_SUCCESS;
}

int PH_GameContent::C_ReturnToLobby(FSessionId sessionId)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	EMatchState prev;
	if (TRANSIT_STATE(player->player, matchState, prev, EMatchState::QUIT_GAME, EMatchState::IN_GAME))
	{
		_content->_server->ContentMng()->MoveTo(sessionId, FContentHandle::NONE);
	}

	return PH_SUCCESS;
}

int PH_GameContent::C_SceneReady(FSessionId sessionId)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	// 이 이후로 컨텐츠로부터 오는 패킷을 받을 수 있다
	player->connected = true;

	if (_content->_state == RoomState::WaitingPlayers ||
		_content->_state == RoomState::Loading)
	{
		player->ready = true;
	}
	else if (_content->_state == RoomState::Playing)
	{
		// 들어갔다가 나온 경우, 다시 로딩을 하는 과정에서 SceneReady를 보내기 때문에
		int tick = _content->_tickScheduler->GetCurrentTick();
		_proxy->S_GameStart(sessionId, true, tick);
		if (player->character)
		{
			_sector->SyncStateAroundTo(tick, player->character);
		}
	}
	else if (_content->_state == RoomState::Closing || 
		_content->_state == RoomState::Finished)
	{
		_proxy->S_GameStart(sessionId, false, 0);
	}
	return PH_SUCCESS;
}

int PH_GameContent::C_WeaponSelect(FSessionId sessionId, uint16_t weaponId)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	if (_content->_state == RoomState::WeaponSelect || 
		_content->_state == RoomState::Loading || 
		_content->_state == RoomState::WaitingPlayers)
	{
		player->weaponSelected = true;
		player->weapon = (WeaponType)weaponId;
	}
	
	return PH_SUCCESS;
}

int PH_GameContent::C_OpenChest(FSessionId sessionId, int32_t clientTick, uint32_t chestId)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	CChest* chest = (CChest*)_content->GetEntityMng()->Find(EEntityType::Chest, chestId);
	if (chest == nullptr)
		return PH_FAIL1;

	chest->EnterChest(player);

	_proxy->S_OpenChest(sessionId, _content->GetCurrentTick(), chest->GetId(), 1);

	if (!chest->SendChestInfo(_content->GetCurrentTick(), sessionId))
		return PH_FAIL2;

	return PH_SUCCESS;
}

int PH_GameContent::C_CloseChest(FSessionId sessionId, int32_t clientTick, uint32_t chestId)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	CChest* chest = (CChest*)_content->GetEntityMng()->Find(EEntityType::Chest, chestId);
	if (chest == nullptr)
		return PH_FAIL1;

	chest->LeaveChest(player);

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqInventoryToChest(FSessionId sessionId, int32_t clientTick, int32_t lastUpdateTick, int32_t lastInventoryUpdateTick, uint32_t entityId, uint32_t inventoryCursor, uint32_t chestId)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	CChest* chest = (CChest*)_content->GetEntityMng()->Find(EEntityType::Chest, chestId);
	if (chest == nullptr)
		return PH_FAIL1;

	CChest* inventory = player->character->GetChest();

	int currentTick = _content->GetCurrentTick();
	if (!inventory->MoveItem(lastInventoryUpdateTick, lastUpdateTick, inventoryCursor, chest))
	{
		return PH_SUCCESS;
	}

	inventory->EnterChest(player);

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqChestToInventory(FSessionId sessionId, int32_t clientTick, 
		int32_t lastUpdateTick, int32_t lastInventoryUpdateTick, 
		uint32_t entityId, uint32_t chestId, uint32_t chestCursor)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	CChest* chest = (CChest*)_content->GetEntityMng()->Find(EEntityType::Chest, chestId);
	if (chest == nullptr)
		return PH_FAIL1;

	CChest* inventory = player->character->GetChest();

	int currentTick = _content->GetCurrentTick();
	if (!chest->MoveItem(lastUpdateTick, lastInventoryUpdateTick, chestCursor, inventory))
	{
		return PH_SUCCESS;
	}

	inventory->EnterChest(player);

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqInventoryInfo(FSessionId sessionId, int32_t clientTick)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	CChest* inventory = player->character->GetChest();

	inventory->EnterChest(player, true);

	return PH_SUCCESS;
}

int PH_GameContent::C_QuitGame(FSessionId sessionId)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
		return PH_SUCCESS;

	_content->QuitGame(player);

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqSpectateGame(FSessionId sessionId)
{
	CGamePlayer* gamePlayer = _content->FindPlayer(sessionId);
	if (gamePlayer == nullptr)
		return PH_SUCCESS;

	CSpectator* spectator = (CSpectator*)_content->GetSpawnMng()->SpawnSpectator(
		_content->GetCurrentTick(), {}, gamePlayer);

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqSpectateNext(FSessionId sessionId)
{
	CGamePlayer* gamePlayer = _content->FindPlayer(sessionId);
	if (gamePlayer == nullptr)
		return PH_SUCCESS;

	if (!gamePlayer->spectator)
	{
		return PH_FAIL1;
	}

	CSpectator* spectator = gamePlayer->spectator;
	spectator->ChangeTargetToNext();

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqSpectatePrev(FSessionId sessionId)
{
	CGamePlayer* gamePlayer = _content->FindPlayer(sessionId);
	if (gamePlayer == nullptr)
		return PH_SUCCESS;

	if (!gamePlayer->spectator)
	{
		return PH_FAIL1;
	}

	CSpectator* spectator = gamePlayer->spectator;
	spectator->ChangeTargetToPrev();

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqReloadBullet(FSessionId sessionId, int32_t clientTick)
{
	CGamePlayer* gamePlayer = _content->FindPlayer(sessionId);
	if (gamePlayer == nullptr)
		return PH_SUCCESS;

	Character* character = gamePlayer->character;
	if (!character)
	{
		return PH_FAIL1;
	}

	int ammoCnt = character->Reload(clientTick);
	// 인벤토리에 총알이 없음
	if (ammoCnt == 0)
	{
		return PH_SUCCESS;
	}

	_proxy->S_NtfUpdateBullet(sessionId, _content->GetCurrentTick(), ammoCnt);

	return PH_SUCCESS;
}

int PH_GameContent::C_HitscanShootStart(FSessionId sessionId, int32_t clientTick, 
	const Vector2& start, const Vector2& end) 
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
	{
		return PH_SUCCESS;
	}

	Character* character = player->character;
	if (!character || player->weapon != WeaponType::Laser)
	{
		return PH_SUCCESS;
	}

	int tick = _content->GetCurrentTick();
	if (!character->ValidateInputTick(clientTick, tick, false))
	{
		return PH_SUCCESS;
	}

	if (!character->AddHitscanInput(tick, clientTick, start, end))
	{
		DLOGA(L"Content", L"AddHitscanInput Fail");
	}

	return PH_SUCCESS;
}

int PH_GameContent::C_HitscanHit(FSessionId sessionId, int32_t currentTick,
	uint32_t shooterId, uint32_t targetId)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
	{
		return PH_SUCCESS;
	}

	Character* character = player->character;

	if (!character || player->weapon != WeaponType::Laser)
	{
		return PH_SUCCESS;
	}

	int tick = _content->GetCurrentTick();
	if (!character->ValidateInputTick(currentTick, tick, false))
	{
		return PH_SUCCESS;
	}

	Character* targetCharacter = nullptr;
	if (character->_type == EEntityType::Player)
	{
		targetCharacter = (Character*)_content->GetEntityMng()->Find(EEntityType::Enemy, targetId);
	}
	else if (character->_type == EEntityType::Enemy)
	{
		targetCharacter = (Character*)_content->GetEntityMng()->Find(EEntityType::Player, targetId);
	}

	if (!targetCharacter)
	{
		return PH_SUCCESS;
	}

	if (!character->AddHitscanHitInput(tick, currentTick, targetCharacter))
	{
		DLOGA(L"Content", L"AddHitscanHitInput Fail");
	}

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqUseItem(FSessionId sessionId, int32_t clientTick, int32_t lastInventoryUpdateTick, uint32_t inventoryCursor)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
	{
		return PH_SUCCESS;
	}

	Character* character = player->character;
	if (character == nullptr)
	{
		return PH_SUCCESS;
	}

	character->GetChest()->EnterChest(player, true);

	if (!character->UseInventoryItem(clientTick, lastInventoryUpdateTick, inventoryCursor))
	{
		DLOGA(L"Content", L"UseInventoryItem Fail");
	}

	return PH_SUCCESS;
}

int PH_GameContent::C_ReqDropItem(FSessionId sessionId, int32_t clientTick, int32_t lastInventoryUpdateTick, uint32_t inventoryCursor)
{
	CGamePlayer* player = _content->FindPlayer(sessionId);
	if (player == nullptr)
	{
		return PH_SUCCESS;
	}

	Character* character = player->character;
	if (character == nullptr)
	{
		return PH_SUCCESS;
	}

	character->GetChest()->EnterChest(player, true);

	if (!character->DropInventoryItem(clientTick, lastInventoryUpdateTick, inventoryCursor))
	{
		DLOGA(L"Content", L"DropInventoryItem Fail");
	}

	return PH_SUCCESS;
}
