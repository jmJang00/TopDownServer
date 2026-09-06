#pragma once
#include "CEntity.h"
#include "Packet.h"

class Character;

class CSpectator : public CEntity
{
public:
    CSpectator();
    ~CSpectator();

public:
	void Initialize(const Vector2& target, CGamePlayer* player);

    void SpawnTo(int tick, CGamePlayer* player) override;
    void DespawnTo(int tick, CGamePlayer* player) override;
    void SpawnToSector(int tick) override;
    void DespawnToSector(int tick) override;
    void OnSpawn(int tick) override;
    void OnDespawn(int tick) override;
    Vector2 GetPosition() override;

    CGamePlayer* GetGamePlayer();
    void Tick(int tick, float dt, CollisionManager* collision) override;
    void Release() override;
    void ChangeTarget(Character* entity);
    void ChangeTargetToNull();

    void ChangeTargetToNext();
    void ChangeTargetToPrev();
    void ChangeTargetFirst();

private:
    CGamePlayer* _player;
    Character* _target;
    Vector2 _pos;
};
