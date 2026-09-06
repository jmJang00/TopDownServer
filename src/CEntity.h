#pragma once
#include <stdint.h>
#include <queue>
#include <list>
#include <JCore/CTlsMemoryPool.h>
#include "Packet.h"

enum class EEntityType : unsigned short
{
    None,
	Bullet,
	Player,
	Enemy,
    Chest,
    Spectator,
    Item,
    Count,
};

class CollisionManager;
class CGameContent;
struct CollisionObject;
class CGamePlayer;
class CSectorManager;

class CEntity
{
public:
    CEntity();
    virtual ~CEntity();

    virtual void Tick(int tick, float dt, CollisionManager* collision) = 0;

    virtual void Release() = 0;

	void Reset(int tick, CGameContent* game, EEntityType type, uint32_t id);

    virtual void SpawnTo(int tick, CGamePlayer* player) = 0;
    virtual void DespawnTo(int tick, CGamePlayer* player) = 0;
    virtual void SpawnToSector(int tick) = 0;
    virtual void DespawnToSector(int tick) = 0;
    virtual void OnSpawn(int tick) {}
    virtual void OnDespawn(int tick) {}

    virtual Vector2 GetPosition() = 0;

    void MoveSector(float x, float y);

    int GetId() { return _id; }

public:
    EEntityType _type;
    bool _pendingDestroy;
    bool _setup;
    int _currSectorX;
    int _currSectorY;
	int _nextSectorX;
	int _nextSectorY;
    int _spawnTick;
    uint32_t _id;
    std::list<CEntity*>::const_iterator _sectorIter;
    CGameContent* _game;
};
