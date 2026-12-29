#include "pch.h"
#include <algorithm>
#include "Character.h"
#include "CollisionManager.h"
#include "CTickScheduler.h"
#include "MathUtil.h"
#include "Player.h"
#include "CGameContent.h"
#include "CBullet.h"
#include "Proxy.h"
#include "CEntityManager.h"
#include "CGamePlayer.h"
#include "CAIBrain.h"
#include "CChest.h"
#include "CSectorManager.h"
#include "CSpectator.h"
#include "CSpawnManager.h"

Character::Character()
{
    _collision = nullptr;
    _scheduler = nullptr;
    _player = nullptr;
    _entity = nullptr;
    _game = nullptr;
    _sector = nullptr;
    _proxy = nullptr;
    _spawn = nullptr;
    _brain = new CAIBrain();
    _brainActive = false;
    _chest = new CChest();

    _moveSpeed = 4.0f;
    _rotateSpeed = 270.0f;

    _stopThreshold = 0.05f;

    _radius = 0.3f;
    _hitRadius = 0.9f;
    _hp = 0;
    _maxHp = 150;
    _shields = 0;
    _lastFireTick = 0;
    _fireDelayTick = 10;
    _remainingAmmo = 0;

    _state.pos = { 0, 0 };
    _state.target = { 0, 0 };

    _state.currentAngle = 0;
    _state.targetAngle = 0;

    _history = new TickHistory<CharacterState, CharacterInput, HISTORY_SIZE>();
    _collider.Reset();

    _spawnOffset.x = 0.5f;
    _spawnOffset.y = 0;

    _weapon = WeaponType::Rifle;
	_weaponDamage = 10;
    _bulletSpeed = 32;
    _maxRange = 160;
}

Character::~Character()
{
    delete _history;
    delete _brain;
    delete _chest;
}

void Character::Release()
{
    for (auto iter = _spectators.begin(); iter != _spectators.end();)
    {
        CSpectator* spectator = *iter;
        auto nextIter = std::next(iter);
        spectator->ChangeTargetToNext();
        iter = nextIter;
    }

    if (_player != nullptr)
    {
		_player->character = nullptr;
    }

	DeactivateBrain();
}

void Character::Setup(
    CTickScheduler* scheduler, 
    CollisionManager* collision, 
    CEntityManager* entity, 
    CSectorManager* sector, 
	CSpawnManager* spawn,
    Proxy* proxy,
	GridMap* map, 
    CJPS* pathFinder)
{
    _collision = collision;
    _scheduler = scheduler;
    _entity = entity;
    _sector = sector;
    _spawn = spawn;
    _proxy = proxy;
    _brain->Setup(map, entity, pathFinder, this);
    _chest->Setup(_game, true);
}

void Character::Initialize(
    const Vector2& pos, 
	CGamePlayer* player,
    WeaponType weapon)
{
    _state.pos = pos;
    _state.target = pos;
    _player = player;
    if (_player != nullptr)
    {
        _player->character = this;
    }

	_hp = 150;
	_maxHp = 150;

    if (_type == EEntityType::Player)
    {
		if (weapon == WeaponType::Rifle)
		{
			_weaponDamage = 30;
			_maxRange = 160;
			_bulletSpeed = 32;
			_fireDelayTick = _scheduler->TimeToTick(0.3f);
		}
		else if (weapon == WeaponType::Laser)
		{
			_weaponDamage = 20;
			_maxRange = 24;
			_fireDelayTick = _scheduler->TimeToTick(0.3f);
		}
    }
	else // EEntityType::Enemy
    {
		if (weapon == WeaponType::Rifle)
		{
			_weaponDamage = 10;
			_maxRange = 160;
			_bulletSpeed = 32;
			_fireDelayTick = _scheduler->TimeToTick(2.0f);
		}
		else if (weapon == WeaponType::Laser)
		{
			_weaponDamage = 5;
			_maxRange = 24;
			_fireDelayTick = _scheduler->TimeToTick(2.0f);
		}
	}

    _collider.radius = 1.0f;
    _history->Clear();
    _spectators.clear();
    _weapon = weapon;
    _lastFireTick = 0;
    _remainingAmmo = 0;
    _chest->Initialize({ 0, 0 }, 10);
    _shields = 0;

    if (_brainActive)
    {
		_brain->Initialize(_scheduler->GetCurrentTick());
    }
}

void Character::AddSpectator(CSpectator* spectator)
{
    _spectators.insert(spectator);
}

void Character::RemoveSpectator(CSpectator* spectator)
{
    _spectators.erase(spectator);
}

void Character::SpawnTo(int tick, CGamePlayer* player)
{
    FSessionId target = player->GetSessionId();

    if (player == _player)
    {
		_proxy->S_NtfCreateMyCharacter(target, tick, _id, _hp, (unsigned short)_weapon);
    }
    else
    {
		_proxy->S_NtfCreateOtherCharacter(target, tick, _id, _hp, (unsigned short)_weapon, GetAccountId(), IsBot());
    }

	_proxy->S_MoveState(target, tick, _id, _state.pos, _state.target);
	_proxy->S_RotateState(target, tick, _id, _state.currentAngle, _state.targetAngle);

	const CharacterInput* inputs;
	const int* ticks;
	int cnt = GetReservedInputs(&inputs, &ticks);

	for (int i = 0; i < cnt; ++i)
	{
		const CharacterInput& input = inputs[i];
		int inputTick = ticks[i];

		if (input.flags & Character::CHARACTER_INPUT_MOVE)
		{
			_proxy->S_MoveStart(target, inputTick, _id, input.moveTarget);
		}

		if (input.flags & Character::CHARACTER_INPUT_ROTATE)
		{
			_proxy->S_RotateStart(target, inputTick, _id, input.targetAngle);
		}
	}
}

void Character::DespawnTo(int tick, CGamePlayer* player)
{
    FSessionId target = player->GetSessionId();

    _proxy->S_DeleteCharacter(target, tick, _id);
}

void Character::SpawnToSector(int tick)
{
    S_NtfCreateOtherCharacterArgs createCharacter(tick, _id, _hp, (uint16_t)_weapon, GetAccountId(), IsBot());
    _sector->SendPacket(createCharacter);

    S_MoveStateArgs moveState(tick, _id, _state.pos, _state.target);
    _sector->SendPacket(moveState);

    S_RotateStateArgs rotateState(tick, _id, _state.currentAngle, _state.targetAngle);
    _sector->SendPacket(rotateState);

	const CharacterInput* inputs;
	const int* ticks;
	int cnt = GetReservedInputs(&inputs, &ticks);

    S_MoveStartArgs moveStart(tick, _id, {});
    S_RotateStartArgs rotateStart(tick, _id, {});

	for (int i = 0; i < cnt; ++i)
	{
		const CharacterInput& input = inputs[i];
		int inputTick = ticks[i];

		if (input.flags & Character::CHARACTER_INPUT_MOVE)
		{
            moveStart.acceptTick = inputTick;
            moveStart.target = input.moveTarget;
            _sector->SendPacket(moveStart);
		}

		if (input.flags & Character::CHARACTER_INPUT_ROTATE)
		{
            rotateStart.acceptTick = inputTick;
            rotateStart.targetAngle = input.targetAngle;
            _sector->SendPacket(rotateStart);
		}
	}
}

void Character::DespawnToSector(int tick)
{
    S_DeleteCharacterArgs deleteChar(tick, _id);
    _sector->SendPacket(deleteChar);
}

void Character::OnSpawn(int tick)
{
	CollisionManager::MakeCollider(&_collider, this, _hitRadius, false);
	_collision->AddObject(&_collider);
    FItemInfo info;
    info.itemId = EItemType::HealPack;
    info.quantity = 1;
    _chest->PutItem(tick, info);
    if (_weapon == WeaponType::Rifle)
    {
		info.itemId = EItemType::AmmoP;
		info.quantity = 100;
		_chest->PutItem(tick, info);
    }
    else
    {
		info.itemId = EItemType::AmmoH;
		info.quantity = 100;
		_chest->PutItem(tick, info);
    }
}

bool Character::ValidateInputTick(int& inputTick, int serverTick, bool correctTick)
{
	if (serverTick - 3 > inputTick || serverTick + 3 < inputTick)
	{
        return false;
	}

    if (serverTick == _spawnTick)
    {
        return false;
    }

    if (!correctTick)
    {
        return true;
    }

	if (serverTick - 3 <= inputTick && serverTick >= inputTick)
	{
		// 틱 보정
		inputTick = serverTick + 1;
	}

    return true;
}

void Character::OnDespawn(int tick)
{
    _collision->RemoveObject(&_collider);
    //_collider.Reset();
}

bool Character::AddMoveInput(int currentTick, int clientTick, const Vector2& target)
{
    CharacterInput input = {};

	_history->GetInput(clientTick, input);

    if (input.flags & CHARACTER_INPUT_MOVE)
    {
        return false;
    }

    input.flags |= CHARACTER_INPUT_MOVE;

    input.moveTarget = target;

    if (_history->AddInput(currentTick, clientTick, input))
    {
		S_MoveStartArgs moveStart(clientTick, _id, target);
		_sector->ClearAndGetSessionsAround(this, true);
		_sector->SendPacket(moveStart);
        return true;
    }

    return false;
}

bool Character::AddRotateInput(int currentTick, int tick, float angle)
{
    CharacterInput input = {};

	_history->GetInput(tick, input);

	if (input.flags & CHARACTER_INPUT_ROTATE)
    {
        return false;
    }

    input.flags |= CHARACTER_INPUT_ROTATE;

    input.targetAngle = angle;

    if (_history->AddInput(currentTick, tick, input))
    {
		S_RotateStartArgs rotateStart(tick, _id, angle);
		_sector->ClearAndGetSessionsAround(this, true);
		_sector->SendPacket(rotateStart);
        return true;
    }

    return false;
}

bool Character::AddHitscanInput(int currentTick, int clientTick, 
    const Vector2& start, const Vector2& end)
{
    if (!CanFire(currentTick))
    {
        return false;
    }

    CharacterInput input = {};

	_history->GetInput(clientTick, input);

	if (input.flags & CHARACTER_INPUT_HITSCAN)
    {
        return false;
    }

    input.flags |= CHARACTER_INPUT_HITSCAN;

    if (_history->AddInput(currentTick, clientTick, input))
	{
		S_HitscanShootStartArgs hitscanShootStart(clientTick, _id, start, end);
		_sector->ClearAndGetSessionsAround(this, false);
		_sector->SendPacket(hitscanShootStart);

		_remainingAmmo--;
		_lastFireTick = clientTick;

		return true;
	}

	return false;
}

bool Character::AddHitscanHitInput(int currentTick, int clientTick, Character* targetCharacter)
{
    CharacterInput input = {};

	_history->GetInput(clientTick, input);

    // 히트스캔이 들어와 있어야 함
	if (!(input.flags & CHARACTER_INPUT_HITSCAN) || (input.flags & CHARACTER_INPUT_HITSCAN_HIT))
    {
        return false;
    }

    input.flags |= CHARACTER_INPUT_HITSCAN_HIT;

	// 렌더 틱 보정
	int correctedTick = currentTick - 2;
    bool collided = false;
    if (!IsBot())
    {
		CharacterState state;
		if (!PredictOrGetState(clientTick, state))
			return false;

		CharacterState otherState;
		if (!PredictOrGetState(correctedTick, otherState))
			return false;

		Vector2 dir = DirectionFromDegree(state.currentAngle);
		CollisionObject targetCollider;
		CollisionManager::MakeCollider(&targetCollider, targetCharacter, targetCharacter->_hitRadius, false);
		float disance = _maxRange;
		collided = _collision->RayVsCircle(state.pos, dir, disance, &targetCollider, disance);
    }
    else
    {
        collided = true;
    }

	if (collided)
	{
        if (targetCharacter->TakeDamage(_weaponDamage, _player))
        {
			S_HitscanHitArgs hitscanHit(currentTick, _weaponDamage, _id, targetCharacter->_id);
			_sector->ClearAndGetSessionsAround(targetCharacter, true);
			_sector->SendPacket(hitscanHit);
        }
	}

    return true;
}

int Character::GetDamage()
{
    return _weaponDamage;
}

bool Character::AddProjectileInput(int currentTick, int clientTick)
{
    if (!CanFire(currentTick))
    {
        return false;
    }

    CharacterInput input = {};

	_history->GetInput(clientTick, input);

	if (input.flags & CHARACTER_INPUT_PROJECTILE)
    {
        return false;
    }

    input.flags |= CHARACTER_INPUT_PROJECTILE;

	if (_history->AddInput(currentTick, clientTick, input))
    {
		_remainingAmmo--;
		_lastFireTick = clientTick;

		S_ProjectileShootStartArgs shootStart(currentTick, _id);
		_sector->ClearAndGetSessionsAround(this, false);
		_sector->SendPacket(shootStart);
        return true;
    }

    return false;
}

bool Character::TakeDamage(int damage, CGamePlayer* player)
{
    if (_hp == 0)
    {
        return false;
    }

    if (_shields > 0)
    {
        _shields--;
        return false;
    }

    if (_hp > damage)
    {
		_hp -= damage;
    }
    else
    {
        _hp = 0;
    }

    if (player != nullptr)
    {
		player->score += damage;
		player->exp += damage / 2;
    }

    if (_hp == 0)
    {
        OnKill(_scheduler->GetCurrentTick(), player);
    }

    return true;
}

int Character::Reload(int tick)
{
	FItemInfo item;
    if (_weapon == WeaponType::Rifle)
    {
        item.itemId = EItemType::AmmoP;
        item.quantity = 10;
        if (UseInventoryItem(tick, tick, item))
        {
			return _remainingAmmo;
        }
        else
        {
            return 0;
        }
    }
    else // WeaponType::Laser
    {
        item.itemId = EItemType::AmmoH;
        item.quantity = 10;
        if (UseInventoryItem(tick, tick, item))
        {
			return _remainingAmmo;
        }
        else
        {
			return 0;
        }
    }
}

bool Character::PickUpItem(int tick, const FItemData* item, int quantity)
{
    FItemInfo info;
    info.itemId = item->type;
    info.quantity = quantity;
    return _chest->PutItem(tick, info);
}

void Character::UseItem(int tick, FItemInfo info)
{
    const FItemData* item;
    if (!_game->GetSpawnMng()->GetItemData(info.itemId, &item))
    {
        return;
    }

    UseItem(tick, item, info.quantity);
}

void Character::UseItem(int tick, const FItemData* item, int quantity)
{
    switch (item->type)
    {
    case EItemType::ExpPack:
    {
        if (_player != nullptr)
        {
            _player->exp += 100;
        }
        break;
    }
    case EItemType::HealPack:
    {
        //_hp += 30;
        //_hp = std::min(_maxHp, _hp);
        _shields += 5;
        break;
    }
    case EItemType::AmmoH:
    {
        _remainingAmmo += quantity;
        break;
    }
    case EItemType::AmmoP:
    {
        _remainingAmmo += quantity;
        break;
    }
    case EItemType::Grenade:
    {
        break;
    }
    default:
        break;
    }
}

bool Character::UseInventoryItem(int tick, int inventoryTick, int cursor)
{
    FItemInfo info;
    if (!_chest->PeekItem(cursor, info))
    {
        return false;
    }

    info.quantity = 1;

    const FItemData* data;
    if (!_spawn->GetItemData(info.itemId, &data))
    {
        return false;
    }

    if (!data->manuallyUsable)
    {
        return false;
    }

    return UseInventoryItem(tick, inventoryTick, info);
}

bool Character::DropInventoryItem(int tick, int inventoryTick, int cursor)
{
    FItemInfo info;
    if (!_chest->PeekItem(cursor, info))
    {
        return false;
    }

    const FItemData* data;
    if (!_spawn->GetItemData(info.itemId, &data))
    {
        return false;
    }

    if (!data->isPickable)
    {
        return false;
    }

    if (!_chest->ConsumeItem(inventoryTick, info))
    {
        return false;
    }

    Vector2 offset = Rotate(_spawnOffset, DirectionFromDegree(_state.currentAngle));
    _spawn->SpawnItem(inventoryTick, info.itemId, _state.pos + offset, info.quantity);

    return false;
}

bool Character::UseInventoryItem(int tick, int inventoryTick, FItemInfo info)
{
    if (!_chest->ConsumeItem(inventoryTick, info))
    {
        return false;
    }

    UseItem(tick, info);

    return true;
}

void Character::OnKill(int tick, CGamePlayer* player)
{
	_game->GetSpawnMng()->Despawn(tick, this);
    if (player != nullptr)
    {
		player->kill++;
		player->score += 100;
		player->exp += 50;
    }

    if (_player != nullptr)
    {
		// 위의 Despawn에서 자신은 이미 빠졌으므로 남은 생존자 수가 곧 0부터 세는 순위다
		_player->rank = _entity->GetEntityCount(EEntityType::Player);
    }
}

void Character::TickShoot(int tick)
{
    if (!_state.shoot)
    {
        return;
    }

	_state.shoot = false;

    if (_weapon == WeaponType::Rifle)
    {
		_game->GetSpawnMng()->SpawnBullet(tick, _bulletSpeed, _weaponDamage, _maxRange, this);
    }

	//DLOGA(L"Bullet", L"Shoot, currPos:(%f,%f)", _state.pos.x, _state.pos.y);
}

int Character::GetReservedInputs(const CharacterInput** outInputPtr, const int** outTickPtr) 
{
    thread_local static CharacterInput inputBuffer[HISTORY_SIZE];
    thread_local static int tickBuffer[HISTORY_SIZE];

    int toTick = _history->GetLatestInputTick();
    int fromTick = _scheduler->GetCurrentTick();

    if (toTick < fromTick)
    {
        *outInputPtr = nullptr;
        *outTickPtr = nullptr;
        return 0;
    }

    int cnt = _history->CollectInputs(fromTick, toTick, tickBuffer, inputBuffer, toTick - fromTick + 1);

    *outInputPtr = inputBuffer;
    *outTickPtr = tickBuffer;

    return cnt;
}

void Character::AddForce(const Vector2& direction, float magnitude, float damping, int32_t durationTick)
{
	_state.force.velocity += direction * magnitude;
    _state.force.damping = damping;
	_state.force.remainTick = std::max(_state.force.remainTick, durationTick);
}

void Character::ProcessInput(int tick, const CharacterInput& input, CharacterState& state)
{
	if (input.flags & CHARACTER_INPUT_MOVE)
	{
		state.target = input.moveTarget;
	}

	if (input.flags & CHARACTER_INPUT_ROTATE)
	{
		state.targetAngle = input.targetAngle;
	}

	state.shoot = false;

	if (input.flags & CHARACTER_INPUT_PROJECTILE)
	{
        state.shoot = true;
	}

	if (input.flags & CHARACTER_INPUT_HITSCAN)
	{
        state.shoot = true;
	}
}

void Character::TickRotation(float dt, bool simulate, CharacterState& state)
{
	float diff = DeltaAngle(state.currentAngle, state.targetAngle);
	float step = 5.0f * diff * dt;

    if (fabsf(step) > fabsf(diff))
    {
        state.currentAngle = state.targetAngle;
    }
    else
    {
        state.currentAngle += step;
    }

	state.currentAngle = NormalizeAngle(state.currentAngle);
}

void Character::TickMovement(float dt, CollisionManager* collision, bool simulate, CharacterState& state)
{
    Vector2 dir = state.target - state.pos;
    float dist = Length(dir);

    // 목표 도착
    if (dist < _stopThreshold && state.force.remainTick <= 0)
    {
        state.pos = state.target;

        if (!simulate)
        {
            collision->MoveObject(&_collider, state.pos.x, state.pos.y);
            MoveSector(state.pos.x, state.pos.y);
        }

        return;
    }

    // ------------------------------------------------------------
    // 1. 일반 이동
    // ------------------------------------------------------------

    float step = _moveSpeed * dt;

    Vector2 move{};

    if (dist > _stopThreshold)
    {
        if (dist <= step)
            move = dir;
        else
            move = Normalize(dir) * step;
    }

    bool targetChanged = false;

    if (Length(move) > 0.0f)
    {
        Vector2 nextPos = state.pos + move;

        bool blocked = false;

        // 이미 충돌 검증을 통과한 인풋
        if (!_brainActive)
        {
            blocked = collision->CheckWallCollision(
                nextPos.x,
                nextPos.y,
                _radius, 1.0f);
        }

        if (!blocked)
        {
            state.pos = nextPos;
        }
        else
        {
            // 일반 이동이 벽에 막혔으므로 이동 의도 취소
            state.target = state.pos;
            targetChanged = true;
        }
    }

    // ------------------------------------------------------------
    // 2. Force 이동
    // ------------------------------------------------------------

    if (state.force.remainTick > 0)
    {
        Vector2 forceVelocity = state.force.velocity;
        Vector2 forceMove = forceVelocity * dt;

        if (Length(forceMove) > 0.0f)
        {
            Vector2 nextPos = state.pos + forceMove;
            Vector2 nextTarget = state.target + forceMove;

            bool currBlocked = false;
            bool nextBlocked = false;

			currBlocked = collision->CheckWallCollision(
				nextPos.x,
				nextPos.y,
				_radius, 1.0f);

			nextBlocked = collision->CheckWallCollision(
				nextTarget.x,
				nextTarget.y,
				_radius, 1.0f);

            if (!currBlocked && !nextBlocked)
            {
                state.pos = nextPos;
                state.target = nextTarget;

                if (!simulate)
                {
                    if (state.force.remainTick == 1 || state.force.remainTick % 2 == 0)
                    {
                        targetChanged = true;
                    }
                }
            }
            else
            {
                // Force가 벽에 막힌 경우
                // 현재는 Force를 그대로 소모
            }
        }

        state.force.velocity *= state.force.damping;
        --state.force.remainTick;

        if (state.force.remainTick == 0)
        {
            state.force.velocity = {};
        }
    }

    // ------------------------------------------------------------
    // 3. 실제 서버 Entity 갱신
    // ------------------------------------------------------------

    if (!simulate)
    {
		if (targetChanged)
		{
			_sector->ClearAndGetSessionsAround(this, true);
			S_MoveStateArgs args(_scheduler->GetCurrentTick(), _id, state.pos, state.target);
			_sector->SendPacket(args);
		}

        collision->MoveObject(
            &_collider,
            state.pos.x,
            state.pos.y);

        MoveSector(
            state.pos.x,
            state.pos.y);
    }
}

Vector2 Character::ComputeProjectileSpawnPos(const Vector2& currPos, const Vector2& dir) const
{
	Vector2 offset = Rotate(_spawnOffset, dir);

    Vector2 pos;

    pos.x = currPos.x + offset.x;

    pos.y = currPos.y + offset.y;

    return pos;
}

void Character::AIMovementInput(int tick, Vector2 target)
{
	Vector2 dir = target - _state.pos;
	AddMoveInput(tick, tick, target);
    float targetAngle = DegreeFromDirection(dir);
	AIRotateInput(tick, targetAngle);
}

// AI는 5틱마다 겨누므로 같은 각도를 되풀이해 알리지 않게 한다.
void Character::AIRotateInput(int tick, float angle)
{
    if (fabsf(DeltaAngle(_state.targetAngle, angle)) < AI_ROTATE_MIN_ANGLE)
    {
        return;
    }

    AddRotateInput(tick, tick, angle);
}

void Character::AIAttackInput(int tick, Character* ch, float threshold)
{
    Vector2 dir = ch->_state.pos - _state.pos;
    float angle = DegreeFromDirection(dir);
    AIRotateInput(tick, angle);

    float delta = DeltaAngle(_state.currentAngle, angle);
    if (abs(delta) < threshold)
    {
        // ai는 장전 필요없이 총알 발사
        // 자동 모드 플레이어는 장전을 자동으로 함
        if (IsBot())
        {
			_remainingAmmo = 1;
        }
        else
        {
            if (_remainingAmmo == 0)
            {
                Reload(tick);
            }
        }

        // 중복된 검사지만 이후의 히트스캔 ray 비용을 줄이기 위해서 넣음
        if (!CanFire(tick))
        {
            return;
        }

        if (_weapon == WeaponType::Rifle)
        {
			AddProjectileInput(tick, tick);
        }
        else // WeaponType::Laser
        {
            // 봇은 현재 시점 기준으로 계산함
            // 렌더틱을 적용하지 않는다
			Vector2 dir = DirectionFromDegree(_state.currentAngle);
			Vector2 spawnPos = ComputeProjectileSpawnPos(_state.pos, dir);

			int32_t targetType = CollisionManager::NONE;
            if (_type == EEntityType::Player)
            {
                targetType = CollisionManager::OBJECT_ENEMY;
            }
            else
            {
                targetType = CollisionManager::OBJECT_PLAYER;
            }

			RaycastHit hit;
			bool collided = _game->GetCollisionMng()->Raycast(
				spawnPos, dir, _maxRange, targetType, _hitRadius, hit);
			if (collided)
			{
				AddHitscanInput(tick, tick, spawnPos, hit.position);
                if (hit.object)
                {
					AddHitscanHitInput(tick, tick, (Character*)hit.object->owner);
                }
			}
            else
            {
				AddHitscanInput(tick, tick, spawnPos, spawnPos + dir * _maxRange);
            }
        }
    }
}

void Character::Tick(int tick, float dt, CollisionManager* collision)
{
    if (_brainActive)
    {
        _brain->Update(tick, dt, collision);
    }

    _chest->Tick(tick, dt, collision);

    CharacterInput input;
    if (_history->ConsumeInput(tick, input))
    {
		ProcessInput(tick, input, _state);
    }

    TickRotation(dt, false, _state);

    TickMovement(dt, collision, false, _state);

    TickShoot(tick);

	_history->SaveState(tick, _state);
}

Vector2 Character::GetPosition()
{
    return _state.pos;
}

bool Character::CanFire(int tick)
{
    return tick >= _lastFireTick + _fireDelayTick && _remainingAmmo > 0;
}

float Character::GetRotation()
{
    return _state.currentAngle;
}

const CharacterState& Character::GetState() const
{
    return _state;
}

void Character::PredictState(int predictTick, CharacterState& state)
{
	const CharacterInput* inputs;
	const int* ticks;
	int cnt = GetReservedInputs(&inputs, &ticks);
    state = _state;

    int inputIdx = 0;
    int currTick = _game->GetNextTick();
    float deltaTime = _game->GetDeltaTime();

    while (currTick <= predictTick)
    {
        if (inputIdx < cnt)
        {
			int inputTick = ticks[inputIdx];
			if (inputTick == currTick)
			{
				const CharacterInput& input = inputs[inputIdx];
                ProcessInput(currTick, input, state);
				inputIdx++;
			}
        }

        TickRotation(deltaTime, true, state);
        TickMovement(deltaTime, _collision, true, state);

        currTick++;
    }
}

bool  Character::GetState(int tick, CharacterState& state) const
{
    return _history->GetState(tick, state);
}

bool Character::PredictOrGetState(int tick, CharacterState& state)
{
    int currentTick = _scheduler->GetCurrentTick();
	if (tick <= currentTick)
	{
		if (!GetState(tick, state))
		{
			return false;
		}
	}
	else
	{
		PredictState(tick, state);
	}

    return true;
}

FSessionId Character::GetSessionId()
{
    if (_player == nullptr)
    {
        return CSession::INVALID_SESSION_ID;
    }
	return _player->GetSessionId();
}

int Character::GetAccountId()
{
    if (_player == nullptr)
    {
        return -1;
    }
	return _player->accountNo;
}

bool Character::IsBot()
{
    return _player == nullptr;
}

FSessionId* Character::GetSessionPtr()
{
    return _sessionIds.data();
}

int Character::GetSessionSize()
{
    return (int)_sessionIds.size();
}

CGamePlayer* Character::GetGamePlayer()
{
    return _player;
}

CollisionObject* Character::GetCollider()
{
    return &_collider;
}

void Character::ActivateBrain(int tick)
{
    _brainActive = true;
}

void Character::DeactivateBrain()
{
    _brainActive = false;
}
