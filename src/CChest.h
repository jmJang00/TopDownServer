#pragma once
#include <vector>
#include <set>
#include <JCore/CTlsMemoryPool.h>
#include <JNet/CSession.h>
#include "CollisionManager.h"
#include "CEntity.h"
#include "Packet.h"
#include "CItem.h"

class CGamePlayer;
class CSectorManager;
class Proxy;

struct FChestSlotMeta
{
    FItemInfo info;
    int versionTick;
    bool dirty;
    bool hasItem;
};

struct FConsumeSlot
{
    uint32_t slot;
    uint32_t quantity;
};


class CChest : public CEntity
{
public:
	constexpr static uint32_t INVALID_SLOT = 0xFFFFFFFF;
	constexpr static int MAX_CAPACITY = 255;

public:
    CChest();
    ~CChest();

public:
	void Setup(CGameContent* game, bool inventory);
    void Initialize(const Vector2& target, int size);

    void SpawnTo(int tick, CGamePlayer* player) override;
    void DespawnTo(int tick, CGamePlayer* player) override;
    void SpawnToSector(int tick) override;
    void DespawnToSector(int tick) override;
    Vector2 GetPosition() override;
    void OnSpawn(int tick) override;
    void OnDespawn(int tick) override;

	bool FindEmptySpace(uint32_t& outIndex, uint32_t except = INVALID_SLOT);

	bool FindExtraSpace(FItemInfo item, uint32_t& outIndex, uint32_t except = INVALID_SLOT);

    bool IsEmpty();

    void EnterChest(CGamePlayer* player, bool broadcast = false);

    void LeaveChest(CGamePlayer* player);

    bool CheckEmpty(uint32_t slot);

    bool CheckCapacity(uint32_t slot, FItemInfo info);

    bool FindItem(FItemInfo item);

    bool TakeItem(int tick, uint32_t srcSlot, FItemInfo& inoutItemInfo, 
        bool setDirty = true);

    bool PutItem(int tick, FItemInfo& inoutSlot, uint32_t srcSlot = INVALID_SLOT, 
        uint32_t except = INVALID_SLOT, bool setDirty = true);

    bool MoveItem(int fromTick, int toTick, uint32_t srcSlot, CChest* chest, 
        uint32_t dstSlot = INVALID_SLOT);

    bool ConsumeItem(int tick, FItemInfo info);

    bool PeekItem(uint32_t srcSlot, FItemInfo& outSlot);

    void Compact();

    void Swap(uint32_t lhs, uint32_t rhs);

    void Apply();

    void Tick(int tick, float dt, CollisionManager* collision) override;

    void Release() override;

    void Clear();

    // ÆÐÅ¶
    bool SendChestInfo(int tick, FSessionId session);

private:
	std::vector<ItemElem> _slots;
	std::vector<int> _map;
	std::vector<FChestSlotMeta> _metas;
    std::set<CGamePlayer*> _players;
    std::vector<FConsumeSlot> _consumeSlots;
    int _size;
    bool _dirty;
    bool _inventory;
    bool _broadcast;
    CollisionObject _collider;
    Vector2 _pos;
};
