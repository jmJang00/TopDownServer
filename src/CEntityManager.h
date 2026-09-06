#pragma once
#include <JCore/CTlsMemoryPool.h>
#include <stdint.h>
#include <map>
#include <vector>
#include "CEntity.h"
#include <unordered_map>
#include <intrin.h>

using EntityMask = uint64_t;

class CEntityManager
{
public:
    template <typename T>
    using Map = std::unordered_map<T, CEntity*>;

    CEntityManager(CGameContent* game);

    void ResetId();

    uint32_t Register(int tick, EEntityType type, CEntity* entity);

    CEntity* Find(uint32_t id);

    CEntity* Find(EEntityType type, uint32_t id);
    CEntity* FindFirst(EEntityType type);
    CEntity* FindNext(EEntityType type, uint32_t id);
    CEntity* FindPrev(EEntityType type, uint32_t id);

    void Remove(EEntityType type, uint32_t id);

    template<typename Fn>
    void ForEach(Fn fn);

    template<typename Fn>
    void ForEach(EEntityType type, Fn fn);

    template<typename Fn>
    void ForEach(EntityMask type, Fn fn);

    void FlushRemove();

    int GetSize() 
    { 
        int ret = 0;
        for (int i = 0; i < _map.size(); i++)
        {
            ret += (int)_map[i].size();
        }
        return ret; 
    }

    int GetEntityCount(EEntityType type) const
    {
        return _entityCounts[(int)type];
    }

	static constexpr EntityMask ENTITY_MASK(EEntityType type)
	{
		return 1ull << static_cast<uint64_t>(type);
	}

    int GetEntityCountByMask(EntityMask mask) const;

private:
    int _entityCounts[(int)EEntityType::Count];

    uint32_t _nextId;

    std::vector<Map<uint32_t>> _map;

    std::vector<Map<uint32_t>::const_iterator> _pendingRemove;

    CGameContent* _game;
};

template<typename Fn>
void CEntityManager::ForEach(Fn fn)
{
    for (int i = 0; i < (int)EEntityType::Count; i++)
    {
		const auto& map = _map[i];
        for (auto& pair : map)
        {
            fn(pair.second);
        }
    }
}

template<typename Fn>
void CEntityManager::ForEach(EEntityType type, Fn fn)
{
	const auto& map = _map[(int)type];
    for (auto& pair : map)
    {
        CEntity* entity = pair.second;

        if (entity->_type == type)
        {
			fn(entity);
        }
    }
}

template<typename Fn>
void CEntityManager::ForEach(EntityMask type, Fn fn)
{
    while (type != 0)
    {
        unsigned long idx;
        _BitScanForward64(&idx, type);
        type &= (type - 1);
		const auto& map = _map[idx];
		for (auto& pair : map)
		{
			CEntity* entity = pair.second;
			if (CEntityManager::ENTITY_MASK(entity->_type) & type)
			{
				fn(entity);
			}
		}
    }
}
