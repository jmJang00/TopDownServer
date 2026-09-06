#pragma once

#include "Packet.h"
#include "CEntity.h"

class Character;
class CGamePlayer;
class CollisionManager;
class CEntityManager;
class CGameContent;
class Proxy;
class CTickScheduler;

class CBullet : public CEntity
{
public:
    constexpr static int BULLET_RADIUS = 3;

    CBullet();

	void Initialize(float speed, int damage, float range, Character* character);

    void SpawnTo(int tick, CGamePlayer* player) override;
    void DespawnTo(int tick, CGamePlayer* player) override;
    void SpawnToSector(int tick) override;
    void DespawnToSector(int tick) override;

    Vector2 GetPosition() override;

    Vector2 ComputeProjectilePos(int currentTick, float dt) const;

    void Tick(int tick, float dt, CollisionManager* collision) override;

    void Release() override;

    const Vector2& GetPosition() const;
    const Vector2& GetStartPos() const;
    const Vector2& GetTargetPos() const;
    const Vector2& GetDirection() const;
    const float& GetTravelDistance() const;

    int GetSpawnTick() const;

private:

    Character* _owner;

    int _damage;

    float _speed;
    float _travelDistance;
    float _maxRange;

    Vector2 _startPos;
    Vector2 _targetPos;

    Vector2 _position;
    Vector2 _direction;

private:
    static CTlsMemoryPool<CBullet> _pool;
};