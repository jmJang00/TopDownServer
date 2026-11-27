#include "pch.h"
#include "CSpawnManager.h"
#include "CEntityManager.h"
#include "Character.h"
#include "CTickScheduler.h"
#include "CBullet.h"
#include "CChest.h"
#include "CGameContent.h"
#include "CSectorManager.h"
#include "GridMap.h"
#include "CItem.h"

CSpawnManager::CSpawnManager(CGameContent* game)
{
	_game = game;
	_scheduler = _game->GetTickScheduler();
	CRASH(_scheduler == nullptr);
	_gridMap = _game->GetGrid();
	CRASH(_gridMap == nullptr);
	_entity = _game->GetEntityMng();
	CRASH(_entity == nullptr);
	_sector = _game->GetSectorMng();
	CRASH(_sector == nullptr);
	_chestPool = new CFreeListNoLock<CChest>("Chest", false);
	_bulletPool = new CFreeListNoLock<CBullet>("Bullet", false);
	_characterPool = new CFreeListNoLock<Character>("Character", false);
	_spectatorPool = new CFreeListNoLock<CSpectator>("Spectator", false);
	_itemPool = new CFreeListNoLock<CItem>("Item", false);

	_itemSpawnPointsIdx.Initialize((int)_gridMap->GetItemSpawns().size());
	_wayPointsIdx.Initialize((int)_gridMap->GetWaypoints().size());
	_playerSpawnPointsIdx.Initialize((int)_gridMap->GetPlayerSpawns().size());

	_itemTable.resize((int)EItemType::Max);
	FItemData* data = &_itemTable[(int)EItemType::ExpPack];
	data->type = EItemType::ExpPack;
	data->capacity = 1;
	data->isPickable = true;
	data->isInventoryable = false;
	data->manuallyUsable = false;
	data->weight = 100;

	data = &_itemTable[(int)EItemType::HealPack];
	data->type = EItemType::HealPack;
	data->capacity = 1;
	data->isPickable = true;
	data->isInventoryable = true;
	data->manuallyUsable = true;
	data->weight = 200;

	data = &_itemTable[(int)EItemType::AmmoH];
	data->type = EItemType::AmmoH;
	data->capacity = 100;
	data->isInventoryable = true;
	data->isPickable = true;
	data->manuallyUsable = false;
	data->weight = 100;

	data = &_itemTable[(int)EItemType::AmmoP];
	data->type = EItemType::AmmoP;
	data->capacity = 100;
	data->isInventoryable = true;
	data->isPickable = true;
	data->manuallyUsable = false;
	data->weight = 100;

	// 아직 미구현 아이템
	data = &_itemTable[(int)EItemType::Grenade];
	data->type = EItemType::Grenade;
	data->capacity = 1;
	data->isInventoryable = false;
	data->isPickable = false;
	data->manuallyUsable = false;
	data->weight = 0;

	// 1분 주기
	_itemPutDelay = _game->GetTickScheduler()->TimeToTick(60.f);

	// 상자 랜덤 아이템
	for (const auto& item : _itemTable)
	{
		const FItemData* data;
		if (!GetItemData(item.type, &data))
			continue;

		if (data->isInventoryable)
		{
			_chestItemBag.Add(data, data->weight);
		}

		if (data->isPickable)
		{
			_fieldItemBag.Add(data, data->weight);
		}
	}
}

CSpawnManager::~CSpawnManager()
{
	delete _chestPool;
	delete _spectatorPool;
	delete _characterPool;
	delete _bulletPool;
	delete _itemPool;
}

void CSpawnManager::InitializeGame()
{
	for (const auto& point : _gridMap->GetChestSpawns())
	{
		int tick = _scheduler->GetCurrentTick();
		CChest* chest = SpawnChest(tick, point, 10);
		_chests.push_back(chest);
	}
}

void CSpawnManager::DespawnAll(int tick)
{
	_entity->ForEach([&](CEntity* entity)
	{
		Despawn(tick, entity);
	});
	_chests.clear();
}

void CSpawnManager::Update()
{
	int tick = _game->GetCurrentTick();

	if (_entity->GetEntityCount(EEntityType::Item) < _itemSpawnPointsIdx.Count() / 2)
	{
		const FItemData* data = *_fieldItemBag.Next();
		SpawnItem(tick,
			data->type,
			GetRandomItemSpawnPoint(2),
			data->capacity);
	}

	if (tick >= _lastItemPutTick + _itemPutDelay)
	{
		for (const auto& chest : _chests)
		{
			FItemInfo item;
			const FItemData* data = *_chestItemBag.Next();
			item.itemId = data->type;
			item.quantity = data->capacity;
			chest->PutItem(tick, item);
		}
		_lastItemPutTick = tick;
	}
}

bool CSpawnManager::GetItemData(EItemType type, const FItemData** data)
{
	if ((int)type >= (int)EItemType::Max)
		return false;

	*data = &_itemTable[(int)type];
	return true;
}

Vector2 CSpawnManager::GetRandomItemSpawnPoint(int radius)
{
	const std::vector<Vector2>& spawnPoints = _gridMap->GetItemSpawns();
	int idx = _itemSpawnPointsIdx.Next();
	int aradius = abs(radius);
	float dx = -(float)aradius + (float)(rand() % (aradius * 200)) / 100;
	float dy = -(float)aradius + (float)(rand() % (aradius * 200)) / 100;
	Vector2 position = spawnPoints[idx];
	position.x += dx;
	position.y += dy;
	return position;
}

Vector2 CSpawnManager::GetRandomWayPoint()
{
	const std::vector<Waypoint>& wayPoints = _gridMap->GetWaypoints();
	int idx = _wayPointsIdx.Next();
	return wayPoints[idx].position;
}

Vector2 CSpawnManager::GetRandomPlayerSpawnPoint(int radius)
{
	const std::vector<Vector2>& spawnPoints = _gridMap->GetPlayerSpawns();
	int idx = _playerSpawnPointsIdx.Next();
	int aradius = abs(radius);
	float dx = -(float)aradius + (float)(rand() % (aradius * 200)) / 100;
	float dy = -(float)aradius + (float)(rand() % (aradius * 200)) / 100;
	Vector2 position = spawnPoints[idx];
	position.x += dx;
	position.y += dy;
	return position;
}

Character* CSpawnManager::SpawnEnemy(int tick, Vector2 spawnPoint, WeaponType type)
{
	Character* ch = _characterPool->Alloc();
	_entity->Register(tick, EEntityType::Enemy, ch);
	if (!ch->_setup)
	{
		ch->Setup(_scheduler, _game->GetCollisionMng(), _entity, _game->GetSectorMng(), 
			_game->GetSpawnMng(), _game->GetProxy(), _gridMap, _game->GetPathFinder());
		ch->_setup = true;
	}
	ch->ActivateBrain(tick);
	ch->Initialize(spawnPoint, nullptr, type);
	Spawn(tick, ch, spawnPoint);
	return ch;
}

Character* CSpawnManager::SpawnPlayer(int tick, 
	CGamePlayer* gamePlayer, Vector2 spawnPoint, WeaponType type)
{
	Character* ch = _characterPool->Alloc();
	_entity->Register(tick, EEntityType::Player, ch);
	if (!ch->_setup)
	{
		ch->Setup(_scheduler, _game->GetCollisionMng(), _entity, _game->GetSectorMng(), 
			_game->GetSpawnMng(), _game->GetProxy(), _gridMap, _game->GetPathFinder());
		ch->_setup = true;
	}
	ch->Initialize(spawnPoint, gamePlayer, type);
	Spawn(tick, ch, spawnPoint);
	return nullptr;
}

CItem* CSpawnManager::SpawnItem(int tick, EItemType type, Vector2 spawnPoint, int quantity)
{
	// TODO: [스폰 매니저] 아이템 스폰을 해줘야 함
	const FItemData* data;
	if (!GetItemData(type, &data))
	{
		return nullptr;
	}

	CItem* item = _itemPool->Alloc();
	_entity->Register(tick, EEntityType::Item, item);
	item->Initialize(spawnPoint, data, quantity);
	Spawn(tick, item, spawnPoint);
	return item;
}

CBullet* CSpawnManager::SpawnBullet(int tick, float speed, int damage, float range, Character* character)
{
	CBullet* bullet = _bulletPool->Alloc();
	_entity->Register(tick, EEntityType::Bullet, bullet);
	bullet->Initialize(speed, damage, range, character);
	Spawn(tick, bullet, bullet->GetPosition());
	return bullet;
}

CChest* CSpawnManager::SpawnChest(int tick, Vector2 spawnPoint, int size)
{
	CChest* chest = _chestPool->Alloc();
	_entity->Register(tick, EEntityType::Chest, chest);
	if (!chest->_setup)
	{
		chest->Setup(_game, false);
		chest->_setup = true;
	}
	chest->Initialize(spawnPoint, size);
	Spawn(tick, chest, spawnPoint);
	return chest;
}

CSpectator* CSpawnManager::SpawnSpectator(int tick, Vector2 spawnPoint, CGamePlayer* gamePlayer)
{
	CSpectator* spectator = _spectatorPool->Alloc();
	_entity->Register(tick, EEntityType::Spectator, spectator);
	spectator->Initialize(spawnPoint, gamePlayer);
	Spawn(tick, spectator, spawnPoint);
	return spectator;
}

CEntity* CSpawnManager::Spawn(int tick, CEntity* entity, Vector2 pos)
{
	_scheduler->ScheduleAt(tick, [this, tick, entity, pos]()
	{
		_scheduler->RegisterEntity(entity);
		_sector->AddSector(tick, (int)pos.x, (int)pos.y, entity);
		entity->OnSpawn(tick);
	});

	return entity;
}

void CSpawnManager::Despawn(int tick, CEntity* entity)
{
	// 2번 삭제 방지
	if (entity->_pendingDestroy)
		return;

	_entity->Remove(entity->_type, entity->_id);

	if (entity->_spawnTick == tick)
	{
		DLOGA(L"Content", L"Spawn tick is eaual to despawn tick, entityType: %d", (int)entity->_type);
		tick++;
	}

	_scheduler->ScheduleAt(tick, [this, tick, entity]()
	{
		entity->OnDespawn(tick);
		_sector->RemoveSector(tick, entity);
		_scheduler->UnregisterEntity(entity);
		switch (entity->_type)
		{
		case EEntityType::Player:
		{
			DLOGA(L"Content", L"Despawn Player %u", entity->_id);
			_characterPool->Free((Character*)entity);
			break;
		}
		case EEntityType::Bullet:
		{
			_bulletPool->Free((CBullet*)entity);
			break;
		}
		case EEntityType::Enemy:
		{
			_characterPool->Free((Character*)entity);
			break;
		}
		case EEntityType::Chest:
		{
			_chestPool->Free((CChest*)entity);
			break;
		}
		case EEntityType::Spectator:
		{
			_spectatorPool->Free((CSpectator*)entity);
			break;
		}
		case EEntityType::Item:
		{
			_itemPool->Free((CItem*)entity);
			break;
		}
		default:
			break;
		}
	});
}
