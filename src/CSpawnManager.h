#pragma once
#include <JCore/CFreeListNoLock.h>
#include "CEntity.h"
#include "ItemType.h"
#include "WeaponType.h"
#include "CRandomBag.h"
#include "CWeightedRandom.h"

class Character;
class CItem;
class CChest;
class CBullet;
class CSpectator;
class CEntityManager;
class GridMap;
class CTickScheduler;
class CGameContent;
class CSectorManager;

class CSpawnManager
{
public:
    CSpawnManager(CGameContent* game);
    ~CSpawnManager();

    void InitializeGame();
	void DespawnAll(int tick);
    void Update();

    bool GetItemData(EItemType type, const FItemData** data);
    int GetItemMaxQuantity(EItemType type);
    Vector2 GetRandomItemSpawnPoint(int radius);
    Vector2 GetRandomWayPoint();
    Vector2 GetRandomPlayerSpawnPoint(int radius);

    Character* SpawnEnemy(int tick, Vector2 spawnPoint, WeaponType type);
    Character* SpawnPlayer(int tick, CGamePlayer* gamePlayer, Vector2 spawnPoint, WeaponType type);
    CItem* SpawnItem(int tick, EItemType type, Vector2 spawnPoint, int quantity);
    CBullet* SpawnBullet(int tick, float speed, int damage, float range, Character* character);
    CChest* SpawnChest(int tick, Vector2 spawnPoint, int size);
    CSpectator* SpawnSpectator(int tick, Vector2 spawnPoint, CGamePlayer* gamePlayer);

    void Despawn(int tick, CEntity* entity);

private:
    CEntity* Spawn(int tick, CEntity* entity, Vector2 pos);

private:
    CGameContent* _game;
    CSectorManager* _sector;
    CTickScheduler* _scheduler;
    GridMap* _gridMap = nullptr;
    CEntityManager* _entity = nullptr;
    std::vector<FItemData> _itemTable;
    std::vector<CChest*> _chests;
    CRandomBag _playerSpawnPointsIdx;
    CRandomBag _itemSpawnPointsIdx;
    CRandomBag _wayPointsIdx;
    CWeightedRandom<const FItemData*> _chestItemBag;
    CWeightedRandom<const FItemData*> _fieldItemBag;
    int _lastItemPutTick;
    int _itemPutDelay;
	CFreeListNoLock<CSpectator>* _spectatorPool;
	CFreeListNoLock<CChest>* _chestPool;
	CFreeListNoLock<CBullet>* _bulletPool;
	CFreeListNoLock<Character>* _characterPool;
	CFreeListNoLock<CItem>* _itemPool;
};
