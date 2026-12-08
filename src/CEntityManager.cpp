#include "pch.h"
#include "CEntityManager.h"
#include "CEntity.h"

CEntityManager::CEntityManager(CGameContent* game)
{
    _nextId = 0;
    _game = game;
    memset(_entityCounts, 0, sizeof(_entityCounts));
    _map.resize((int)EEntityType::Count, Map<uint32_t>());
}

void CEntityManager::ResetId()
{
    _nextId = 0;
}

uint32_t CEntityManager::Register(int tick, EEntityType type, CEntity* entity)
{
    ++_nextId;

    _map[(int)type].insert({_nextId, entity});

	entity->Reset(tick, _game, type, _nextId);

    ++_entityCounts[(int)type];

    return _nextId;
}

CEntity* CEntityManager::Find(uint32_t id)
{
    for (int i = 0; i < (int)EEntityType::Count; i++)
    {
        CEntity* entity = Find((EEntityType)i, id);
        if (entity != nullptr)
        {
            return entity;
        }
    }

    return nullptr;
}

CEntity* CEntityManager::Find(EEntityType type, uint32_t id)
{
    const auto& map = _map[(int)type];
    auto it = map.find(id);

    if (it != map.end())
    {
        return it->second;
    }

    return nullptr;
}

CEntity* CEntityManager::FindFirst(EEntityType type)
{
    const auto& map = _map[(int)type];
    if (map.size() > 0)
    {
		return map.begin()->second;
    }
    return nullptr;
}

CEntity* CEntityManager::FindNext(EEntityType type, uint32_t id)
{
    const auto& map = _map[(int)type];
    auto iter = map.find(id);
    if (iter == map.end())
    {
        return FindFirst(type);
    }

    iter++;
    if (iter == map.end())
    {
        return FindFirst(type);
    }

    return iter->second;
}

CEntity* CEntityManager::FindPrev(EEntityType type, uint32_t id)
{
    const auto& map = _map[(int)type];

    auto iter = map.find(id);
    if (iter == map.end())
        return FindFirst(type);

    if (iter == map.begin())
    {
        auto lastIter = map.end();
        --lastIter;
        return lastIter->second;
    }

    --iter;
    return iter->second;
}

void CEntityManager::Remove(EEntityType type, uint32_t id)
{
    const auto& map = _map[(int)type];
    auto it = map.find(id);

    if (it == map.end())
        return;

    CEntity* entity = it->second;

    // 중복 삭제 방지
    if (entity->_pendingDestroy)
        return;

    entity->_pendingDestroy = true;

    --_entityCounts[(int)entity->_type];

    _pendingRemove.push_back(it);
}

void CEntityManager::FlushRemove()
{
    const size_t count = _pendingRemove.size();

    for (size_t i = 0; i < count; ++i)
    {
        auto iter = _pendingRemove[i];

        CEntity* entity = iter->second;

        _map[(int)entity->_type].erase(iter);

        entity->Release();
    }

    _pendingRemove.clear();
}

int CEntityManager::GetEntityCountByMask(EntityMask mask) const
{
    int total = 0;

    for (int i = 0; i < (int)EEntityType::Count; ++i)
    {
        if ((mask & (1ull << i)) == 0)
            continue;

        total += _entityCounts[i];
    }

    return total;
}
