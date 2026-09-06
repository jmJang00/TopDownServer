#include "pch.h"
#include "CChest.h"
#include "CGameContent.h"
#include "Proxy.h"
#include "CEntityManager.h"
#include "CSectorManager.h"
#include "CSpectator.h"
#include "CSpawnManager.h"

CChest::CChest()
	: _dirty(false)
	, _pos({ 0, 0 })
	, _size(0)
	, _collider({})
	, _inventory(false)
{
	_consumeSlots.reserve(8);
}

CChest::~CChest()
{
}

void CChest::Setup(CGameContent* game, bool inventory)
{
	// 인벤토리는 스폰되지 않음
	_game = game;
	_inventory = inventory;
}

void CChest::Initialize(const Vector2& target, int size)
{
	_pos = target;
	_slots.resize(size);
	_metas.resize(size);
	for (int i = 0; i < size; i++)
	{
		_slots[i].cursor = i;
		_slots[i].itemId = (uint32_t)EItemType::None;
		_slots[i].quantity = 0;
		_metas[i].info.quantity = 0;
		_metas[i].info.itemId = EItemType::None;
		_metas[i].dirty = false;
		_metas[i].hasItem = false;
		_metas[i].versionTick = 0;
	}
	_dirty = false;
	_size = 0;
}

void CChest::OnSpawn(int tick)
{
	CollisionManager::MakeCollider(&_collider, this, 2.0f, 1.0f, true);
	_game->GetCollisionMng()->AddObject(&_collider);
}

void CChest::OnDespawn(int tick)
{
	_game->GetCollisionMng()->RemoveObject(&_collider);
}

void CChest::SpawnTo(int tick, CGamePlayer* player)
{
	_game->GetProxy()->S_NtfCreateChest(player->GetSessionId(), tick, _id, _pos);
}

void CChest::DespawnTo(int tick, CGamePlayer* player)
{
	_game->GetProxy()->S_NtfDestroyChest(player->GetSessionId(), tick, _id);
}

void CChest::SpawnToSector(int tick)
{
	S_NtfCreateChestArgs createChest(_id, tick, _pos);
	_game->GetSectorMng()->SendPacket(createChest);
}

void CChest::DespawnToSector(int tick)
{
	S_NtfDestroyChestArgs destroyChest(_id, tick);
	_game->GetSectorMng()->SendPacket(destroyChest);
}

Vector2 CChest::GetPosition()
{
	return _pos;
}

bool CChest::FindEmptySpace(uint32_t& outIndex, uint32_t except)
{
	for (int i = 0; i < _metas.size(); i++)
	{
		if (except == i)
			continue;

		FChestSlotMeta slot = _metas[i];
		if (!slot.hasItem)
		{
			outIndex = i;
			return true;
		}
	}

	return false;
}

bool CChest::FindExtraSpace(FItemInfo item, uint32_t& outIndex, uint32_t except)
{
	for (int i = 0; i < _metas.size(); i++)
	{
		if (except == i)
		{
			continue;
		}

		if (CheckCapacity(i, item))
		{
			outIndex = i;
			return true;
		}
	}

	if (FindEmptySpace(outIndex, except))
	{
		return true;
	}

	return false;
}

bool CChest::IsEmpty()
{
	return _size == 0;
}

void CChest::EnterChest(CGamePlayer* player, bool broadcast)
{
	_players.insert(player);
	if (!_inventory)
		player->openedChest = this;
	_broadcast |= broadcast;
}

void CChest::LeaveChest(CGamePlayer* player)
{
	_players.erase(player);
	if (!_inventory)
		player->openedChest = nullptr;
}

bool CChest::CheckEmpty(uint32_t slot)
{
	return !_metas[slot].hasItem;
}

bool CChest::CheckCapacity(uint32_t slot, FItemInfo info)
{
	FItemInfo& metaInfo = _metas[slot].info;
	if (metaInfo.itemId != info.itemId)
		return false;

	const FItemData* itemData;
	if (!_game->GetSpawnMng()->GetItemData(info.itemId, &itemData))
		return false;

	return metaInfo.quantity <= itemData->capacity - info.quantity;
}

bool CChest::FindItem(FItemInfo item)
{
    uint32_t remain = item.quantity;

    for (uint32_t i = 0; i < _metas.size() && remain > 0; ++i)
    {
        const FChestSlotMeta& meta = _metas[i];

        if (!meta.hasItem)
            continue;

        if (meta.info.itemId != item.itemId)
            continue;

        uint32_t consume = std::min(remain, meta.info.quantity);

        _consumeSlots.push_back({ i, consume });
        remain -= consume;
    }

	return remain == 0;
}

bool CChest::MoveItem(int fromTick, int toTick, uint32_t srcSlot, CChest* chest, 
	uint32_t dstSlot)
{
	if (chest == nullptr)
	{
		return false;
	}

	FChestSlotMeta& srcMeta = _metas[srcSlot];

	uint32_t exception = INVALID_SLOT;

	if (chest == this)
	{
		exception = srcSlot;
	}

	if (dstSlot == INVALID_SLOT)
	{
		if (!chest->FindExtraSpace(srcMeta.info, dstSlot, exception))
		{
			return false;
		}
	}

	FChestSlotMeta& dstMeta = chest->_metas[dstSlot];

	FItemInfo info = { EItemType::None, 0};

	if (!TakeItem(fromTick, srcSlot, info, false))
	{
		return false;
	}

	if (!chest->PutItem(toTick, info, dstSlot, srcSlot, true))
	{
		PutItem(toTick, info, srcSlot, false);
		return false;
	}

	_dirty = true;
	int nextTick = _game->GetNextTick();
	dstMeta.versionTick = nextTick;
	dstMeta.dirty = true;
	srcMeta.versionTick = nextTick;
	srcMeta.dirty = true;

	return true;
}

bool CChest::TakeItem(int tick, uint32_t srcSlot, FItemInfo& inoutItemInfo, 
	bool setDirty)
{
	FChestSlotMeta& meta = _metas[srcSlot];
	if (!meta.hasItem)
	{
		return false;
	}

	if (meta.versionTick > tick)
	{
		return false;
	}

	if (inoutItemInfo.itemId != meta.info.itemId)
	{
		if (inoutItemInfo.itemId != EItemType::None)
		{
			return false;
		}
		inoutItemInfo = meta.info;
	}

	if (meta.info.quantity < inoutItemInfo.quantity)
	{
		return false;
	}
	else
	{
		meta.info.quantity -= inoutItemInfo.quantity;
	}

	if (meta.info.quantity == 0)
	{
		_size--;
		meta.hasItem = false;
		meta.info.itemId = EItemType::None;
	}

	if (setDirty)
	{
		if (meta.info.quantity == 0)
		{
			meta.versionTick = _game->GetNextTick();
		}
		meta.dirty = true;
		_dirty = true;
	}

	return true;
}

bool CChest::PutItem(int tick, FItemInfo& inoutItemInfo, uint32_t srcSlot, 
	uint32_t except, bool setDirty)
{
	bool success = false;
	if (srcSlot == INVALID_SLOT)
	{
		if (FindExtraSpace(inoutItemInfo, srcSlot, except))
		{
			success = true;
		}
	}
	else
	{
		if (CheckEmpty(srcSlot) || CheckCapacity(srcSlot, inoutItemInfo))
		{
			success = true;
		}
	}

	if (success)
	{
		FChestSlotMeta& meta = _metas[srcSlot];
		if (meta.versionTick > tick)
		{
			return false;
		}

		if (meta.info.quantity == 0)
		{
			meta.info.itemId = inoutItemInfo.itemId;
			meta.hasItem = true;
			_size++;
		}

		if (setDirty)
		{
			_dirty = true;
			meta.dirty = true;
			if (meta.info.quantity == 0)
			{
				meta.versionTick = _game->GetNextTick();
			}
		}

		meta.info.quantity += inoutItemInfo.quantity;

		return true;
	}

	return false;
}

bool CChest::ConsumeItem(int tick, FItemInfo info)
{
	if (!FindItem(info))
	{
		return false;
	}

    for (const FConsumeSlot& slot : _consumeSlots)
    {
        info.quantity = slot.quantity;

        if (!TakeItem(tick, slot.slot, info, true))
        {
            return false;
        }
    }

	_consumeSlots.clear();

    return true;
}

bool CChest::PeekItem(uint32_t srcSlot, FItemInfo& outSlot)
{
	if (_metas[srcSlot].hasItem)
	{
		FItemInfo info = _metas[srcSlot].info;
		outSlot = info;
		return true;
	}
	return false;
}

void CChest::Compact()
{
    uint32_t write = 0;

    for (uint32_t read = 0; read < _metas.size(); ++read)
    {
        if (!_metas[read].hasItem)
            continue;

        Swap(write, read);
        ++write;
    }
}

void CChest::Swap(uint32_t lhs, uint32_t rhs)
{
    if (lhs == rhs)
        return;

    std::swap(_metas[lhs], _metas[rhs]);

    int tick = _game->GetCurrentTick();

    _metas[lhs].dirty = true;
    _metas[rhs].dirty = true;

    _metas[lhs].versionTick = tick;
    _metas[rhs].versionTick = tick;

    _dirty = true;
}

void CChest::Apply()
{
	Compact();

	for (int i = 0; i < _metas.size(); i++)
	{
		FChestSlotMeta& meta = _metas[i];
		if (meta.dirty)
		{
			_slots[i].itemId = (uint32_t)meta.info.itemId;
			_slots[i].quantity = meta.info.quantity;
			meta.dirty = false;
		}
	}
	_dirty = false;
	_broadcast = true;
}

void CChest::Tick(int tick, float dt, CollisionManager* collision)
{
	if (_dirty)
	{
		Apply();
	}

	if (_broadcast)
	{
		for (auto it : _players)
		{
			CGamePlayer* player = it;
			SendChestInfo(tick, player->GetSessionId());
		}

		// 인벤토리의 경우에는 한 번만 보내고 Leave한다
		if (_inventory)
		{
			for (auto it : _players)
			{
				CGamePlayer* player = it;
				LeaveChest(player);
			}
		}

		_broadcast = false;
	}
}

bool CChest::SendChestInfo(int tick, FSessionId session)
{
	FBufferView<ItemElem> view;
	view.data = _slots.data();
	view.size = (unsigned short)_size;
	if (_inventory)
	{
		return _game->GetProxy()->S_ResInventoryInfo(
			session, tick, view);
	}
	else
	{
		return _game->GetProxy()->S_NtfChestInfo(
			session, tick, _id, view);
	}
}

void CChest::Release()
{
	Clear();
}

void CChest::Clear()
{
	for (auto it = _players.begin(); it != _players.end(); it++)
	{
		auto next = std::next(it);
		LeaveChest(*it);
		it = next;
	}
}
