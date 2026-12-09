#include "pch.h"
#include "CItem.h"
#include "CGamePlayer.h"
#include "Proxy.h"
#include "CGameContent.h"
#include "Character.h"
#include "CSectorManager.h"
#include "CSpawnManager.h"

CItem::CItem()
    : _collider({})
    , _data(nullptr)
    , _position({0, 0})
    , _quantity(0)
    , _isObtained(false)
    , _obtainedEntityId(0)
{
}

CItem::~CItem()
{

}

void CItem::Initialize(Vector2 pos, const FItemData* data, int quantity)
{
    _position = pos;
    _data = data;
    _quantity = quantity;
    _isObtained = false;
    _obtainedEntityId = 0;
    _disableTime = 0;
}

void CItem::Tick(int tick, float dt, CollisionManager* collision)
{
    if (_disableTime < 3.0f)
    {
        _disableTime += dt;
        return;
    }

    CollisionObject* obj = collision->FindObjectCollision(&_collider, CollisionManager::OBJECT_PLAYER, 0.9f);
    if (obj != nullptr)
    {
        // 플레이어니까 CGamPlayer가 있음
        Character* ch = (Character*)obj->owner;
        if (_data->isInventoryable)
        {
            if (ch->PickUpItem(tick, _data, _quantity))
            {
                _isObtained = true;
                _obtainedEntityId = ch->GetId();
                _game->GetSpawnMng()->Despawn(tick, this);
            }
        }
        else
        {
            ch->UseItem(tick, _data, _quantity);
			_isObtained = true;
			_obtainedEntityId = ch->GetId();
			_game->GetSpawnMng()->Despawn(tick, this);
        }
    }
}

void CItem::Release()
{

}

void CItem::SpawnTo(int tick, CGamePlayer* player)
{
    FSessionId target = player->GetSessionId();

    _game->GetProxy()->S_NtfSpawnItemPicker(target, tick, _id, (uint32_t)_data->type, _position.x, _position.y);
}

void CItem::DespawnTo(int tick, CGamePlayer* player)
{
    FSessionId target = player->GetSessionId();

    _game->GetProxy()->S_NtfDespawnItemPicker(target, tick, _id, (uint32_t)_data->type, _isObtained, _obtainedEntityId);
}

void CItem::SpawnToSector(int tick)
{
    S_NtfSpawnItemPickerArgs args(tick, _id, (uint32_t)_data->type, _position.x, _position.y);
    _game->GetSectorMng()->SendPacket(args);
}

void CItem::DespawnToSector(int tick)
{
    S_NtfDespawnItemPickerArgs args(tick, _id, (uint32_t)_data->type, _isObtained, _obtainedEntityId);
    _game->GetSectorMng()->SendPacket(args);
}

void CItem::OnSpawn(int tick)
{
    CollisionManager::MakeCollider(&_collider, this, 1.0f, false);
}

void CItem::OnDespawn(int tick)
{
}

Vector2 CItem::GetPosition()
{
    return _position;
}

