#pragma once
#include <stdint.h>
#include "ItemType.h"
#include "CEntity.h"
#include "CollisionManager.h"

class CItem : public CEntity 
{
public:
    CItem();
    ~CItem();

    void Tick(int tick, float dt, CollisionManager* collision) override;
    void Release() override;

    void SpawnTo(int tick, CGamePlayer* player) override;
    void DespawnTo(int tick, CGamePlayer* player) override;
    void SpawnToSector(int tick) override;
    void DespawnToSector(int tick) override;
    void OnSpawn(int tick) override;
    void OnDespawn(int tick) override;

    void Initialize(Vector2 pos, const FItemData* data, int quantity);

    Vector2 GetPosition() override;

private:
    float _disableTime;
    CollisionObject _collider;
    const FItemData* _data;
    Vector2 _position;
    int _quantity;
    bool _isObtained;
    uint32_t _obtainedEntityId;
};
