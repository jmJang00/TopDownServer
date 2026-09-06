#include "pch.h"
#include "CEntity.h"
#include "CollisionManager.h"
#include "CGameContent.h"
#include "CSectorManager.h"

CEntity::CEntity()
{
    _id = 0;
    _type = EEntityType::None;
    _pendingDestroy = false;
    _currSectorX = 0;
    _currSectorY = 0;
    _nextSectorX = 0;
    _nextSectorY = 0;
    _spawnTick = 0;
    _game = nullptr;
    _sectorIter = {};
    _setup = false;
}

CEntity::~CEntity()
{
}

void CEntity::Reset(int tick, CGameContent* game, EEntityType type, uint32_t id)
{
    _spawnTick = tick;
    _id = id;
	_type = type;
    _game = game;
    _pendingDestroy = false;
}

void CEntity::MoveSector(float x, float y)
{
	_nextSectorX = ((int)x) / SECTOR_SIZE;
	_nextSectorY = ((int)y) / SECTOR_SIZE;
	if (_nextSectorX < 0 || _nextSectorX >= SECTOR_MAX_X || _nextSectorY < 0 || _nextSectorY >= SECTOR_MAX_Y)
	{
		CRASH(true);
	}
}
