#include "pch.h"
#include "CBullet.h"
#include "Character.h"
#include "CollisionManager.h"
#include "MathUtil.h"
#include "CEntityManager.h"
#include "Proxy.h"
#include "Player.h"
#include "CGameContent.h"
#include "CTickScheduler.h"
#include "CSectorManager.h"
#include "CSpawnManager.h"

CBullet::CBullet()
{
    _owner = nullptr;
    _game = nullptr;

    _spawnTick = 0;
    _damage = 0;

    _speed = 0.0f;
    _travelDistance = 0.0f;
    _maxRange = 0.0f;

    _direction = {};
    _position = {};
    _startPos = {};
    _targetPos = {};
}

Vector2 CBullet::ComputeProjectilePos(int currentTick, float dt) const
{
    int dtTick = currentTick - _spawnTick;

    if (dtTick <= 0)
        return _startPos;

    float t = dtTick * dt;

    Vector2 pos;

    pos.x = _startPos.x + _direction.x * _speed * t;

    pos.y = _startPos.y + _direction.y * _speed * t;

    return pos;
}

void CBullet::Initialize(float speed, int damage, float range, Character* character)
{
    _owner = character;
	CharacterState state;
	character->PredictState(_spawnTick + 3, state);
	Vector2 dir = DirectionFromDegree(state.currentAngle);
	Vector2 spawnPos = character->ComputeProjectileSpawnPos(state.pos, dir);

    _startPos = spawnPos;
    _position = spawnPos;
    _direction = dir;
    _speed = speed;

    CTickScheduler* scheduler = _game->GetTickScheduler();
	int endTick = _spawnTick + (int)((range / speed) * scheduler->GetTickFrequency());
	Vector2 targetPos = ComputeProjectilePos(endTick, scheduler->GetDeltaTime());

	float length = Length(targetPos - spawnPos);

	RaycastHit hit;
	bool collided = _game->GetCollisionMng()->Raycast(
        _startPos, _direction, length, CollisionManager::NONE, BULLET_RADIUS, hit);

	// 충돌이 없으면 hit의 거리와 위치는 채워지지 않는다
	if (collided)
	{
		targetPos = hit.position;
	}

    _travelDistance = 0.0f;
    _targetPos = targetPos;
    _maxRange = Length(targetPos - _startPos);
    _damage = damage;
}

void CBullet::SpawnTo(int tick, CGamePlayer* player)
{
    _game->GetProxy()->S_SpawnProjectile(player->GetSessionId(), tick, _id, _position, _targetPos);
}

void CBullet::DespawnTo(int tick, CGamePlayer* player)
{
    _game->GetProxy()->S_DespawnProjectile(player->GetSessionId(), tick, _id);
}

void CBullet::SpawnToSector(int tick)
{
    S_SpawnProjectileArgs spawnProj(tick, _id, _position, _targetPos);
    _game->GetSectorMng()->SendPacket(spawnProj);
}

void CBullet::DespawnToSector(int tick)
{
    S_DespawnProjectileArgs despawnProj(tick, _id);
    _game->GetSectorMng()->SendPacket(despawnProj);
}

Vector2 CBullet::GetPosition()
{
    return _position;
}

void CBullet::Tick(int tick, float dt, CollisionManager* collision)
{
    float moveDistance = _speed * dt;

    Vector2 dir = _direction * moveDistance;

    Vector2 nextPos = _position + dir;

    RaycastHit hit;

	//DLOGA(L"Bullet", L"tick:%d raycast position %.2f:%.2f", tick, _position.x, _position.y);

    uint32_t targetType = CollisionManager::NONE;
    if (_owner->_type == EEntityType::Player)
    {
		targetType |= CollisionManager::OBJECT_ENEMY;
    }
    else if (_owner->_type == EEntityType::Enemy)
    {
		targetType |= CollisionManager::OBJECT_PLAYER;
    }

	if (collision->Raycast(_position, dir, Length(dir), 
        targetType, BULLET_RADIUS, hit))
    {
        _position = hit.position;
        if (hit.object == nullptr)
        {
            _game->GetSpawnMng()->Despawn(tick, this);
            return;
        }

        Character* collided = (Character*)hit.object->owner;
        if (collided != _owner)
        {
            if (collided->TakeDamage(_damage, _owner->GetGamePlayer()))
            {
				collided->AddForce(dir, 10, 0.8f, 5);
				_game->NotifyCharacterHit(tick, _damage, this, collided);
            }
            _game->GetSpawnMng()->Despawn(tick, this);
			return;
        }
    }

    _position = nextPos;

    _travelDistance += moveDistance;

    if (_travelDistance >= _maxRange)
    {
        _position = _targetPos;
		_game->GetSpawnMng()->Despawn(tick, this);
    }

	MoveSector(_position.x, _position.y);
}

void CBullet::Release()
{
}

const Vector2& CBullet::GetPosition() const
{
    return _position;
}

const Vector2& CBullet::GetStartPos() const
{
    return _startPos;
}

const Vector2& CBullet::GetTargetPos() const
{
    return _targetPos;
}

const Vector2& CBullet::GetDirection() const
{
    return _direction;
}

const float& CBullet::GetTravelDistance() const
{
    return _travelDistance;
}

int CBullet::GetSpawnTick() const
{
    return _spawnTick;
}