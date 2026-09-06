#include "pch.h"
#include "CAIBrain.h"
#include "Character.h"
#include "GridMap.h"
#include "CollisionManager.h"
#include "CEntityManager.h"
#include "CJPS.h"
#include "ShadowCaster.h"
#include "Proxy.h"

CAIBrain::CAIBrain()
    : _currentWaypoint(nullptr)
    , _pathFinder(nullptr)
    , _distToPlayer(0)
    , _distToWaypoint(0)
    , _entity(nullptr)
    , _map(nullptr)
    , _path(32)
    , _pathTarget()
    , _nextActTick(0)
    , _nextThinkTick(0)
    , _nextSenseTick(0)
    , _owner(nullptr)
    , _state()
    , _prevState()
    , _nearestPlayerCharId(0)
{

}

void CAIBrain::Setup(GridMap* map, CEntityManager* entityMng, CJPS* pathFinder, Character* owner)
{
    _pathFinder = pathFinder;
    _entity = entityMng;
    _map = map;
    _owner = owner;
}

void CAIBrain::Initialize(int tick)
{
    _nextSenseTick = tick + rand() % 20;
	_nextThinkTick = tick + rand() % 20;
    _nextActTick = tick + rand() % 20;
    _state = AIState::Patrol;
    _currentWaypoint = nullptr;
    _nearestPlayerCharId = -1;
    _pathTarget = _owner->GetPosition();
}

void CAIBrain::Update(
	int tick,
	float dt,
	CollisionManager* collision)
{
    if (tick >= _nextSenseTick)
    {
		Sense(tick, dt, collision);
        _nextSenseTick = tick + AI_SENSE_INTERVAL;
    }

    if (tick >= _nextThinkTick)
    {
		Think(tick, dt);
        _nextThinkTick = tick + AI_THINK_INTERVAL;
    }

    if (tick >= _nextActTick)
    {
		Act(tick, dt);
        _nextActTick = tick + AI_ACT_INTERVAL;
    }
}

void CAIBrain::Sense(int tick, float dt, CollisionManager* collision)
{
	Character* nearestPlayer = FindNearestVisiblePlayer(collision);

    _distToPlayer = FLT_MAX;

    if (nearestPlayer)
    {
		_nearestPlayerCharId = nearestPlayer->GetId();
        _distToPlayer = Distance(_owner->GetPosition(), nearestPlayer->GetPosition());
    }
    else
    {
        _nearestPlayerCharId = -1;
    }
    
    if (_currentWaypoint)
    {
		_distToWaypoint = Distance(_owner->GetPosition(), _currentWaypoint->position);

		if (Reached(_currentWaypoint->position))
		{
			_currentWaypoint = PickRandomConnectedWaypoint(_currentWaypoint);

			BuildPathTo(_currentWaypoint->position);
		}
    }
    else
    {
        _currentWaypoint = FindNearestWaypoint();

		_distToWaypoint = Distance(_owner->GetPosition(), _currentWaypoint->position);

        BuildPathTo(_currentWaypoint->position);
    }
}

void CAIBrain::Think(int tick, float dt)
{
    switch (_state)
    {
    case AIState::Patrol:
        if (_entity->Find(EEntityType::Player, _nearestPlayerCharId))
        {
            ChangeState(AIState::Chase);
        }
        break;

    case AIState::Chase:
        if (!_entity->Find(EEntityType::Player, _nearestPlayerCharId))
        {
            ChangeState(AIState::Return);
        }
        else if (_distToPlayer <= ATTACK_RANGE)
        {
            ChangeState(AIState::Attack);
        }
        else if (_distToWaypoint > MAX_CHASE_DISTANCE)
        {
            ChangeState(AIState::Return);
        }
        break;

    case AIState::Attack:
        if (_nearestPlayerCharId == -1)
        {
            ChangeState(AIState::Return);
        }
        else if (_distToWaypoint > MAX_CHASE_DISTANCE)
        {
            ChangeState(AIState::Return);
        }
        else if (_distToPlayer > ATTACK_RANGE)
        {
            ChangeState(AIState::Chase);
        }
        break;

    case AIState::Return:
        if (_nearestPlayerCharId != -1)
        {
            ChangeState(AIState::Chase);
        }
        else if (_distToWaypoint < WAYPOINT_REACHED_DIST)
        {
            ChangeState(AIState::Patrol);
        }
        break;
    }
}

void CAIBrain::Act(int tick, float dt)
{
    switch (_state)
    {
    case AIState::Patrol:
        ActPatrol(tick, dt);
        break;
    case AIState::Chase:
        ActChase(tick, dt);
        break;
    case AIState::Return:
        ActReturn(tick, dt);
        break;
    case AIState::Attack:
        ActAttack(tick, dt);
        break;
    }
}

void CAIBrain::ChangeState(AIState state)
{
	_prevState = _state;
    OnStateChanged(_prevState, state);
	_state = state;
}

void CAIBrain::OnStateChanged(AIState oldState, AIState newState)
{
	switch (newState)
	{
    case AIState::Chase:
    {
        ClearPath();
        break;
    }
    case AIState::Return:
    {
        ClearPath();
        break;
    }
	}
}

void CAIBrain::ActPatrol(int tick, float dt)
{
    if (_currentWaypoint == nullptr)
    {
        return;
    }

    if (!FollowPath(tick, dt))
    {
        if (!Reached(_currentWaypoint->position))
        {
            BuildPathTo(_currentWaypoint->position);
        }
    }
}

void CAIBrain::ActChase(int tick, float dt)
{
    Character* ch = (Character*)_entity->Find(EEntityType::Player, _nearestPlayerCharId);
    if (!ch)
    {
        return;
    }

    if (!FollowPath(tick, dt))
    {
        if (!Reached(ch->GetPosition()))
        {
            BuildPathTo(ch->GetPosition());
        }
    }
}

void CAIBrain::ActAttack(int tick, float dt)
{
    Character* ch = (Character*)_entity->Find(EEntityType::Player, _nearestPlayerCharId);
    if (!ch)
    {
        return;
    }

    _owner->AIAttackInput(tick, ch, MIN_SHOOT_ANGLE);
}

void CAIBrain::ActReturn(int tick, float dt)
{
    if (_currentWaypoint == nullptr)
    {
        return;
    }

    if (!FollowPath(tick, dt))
    {
		if (!Reached(_currentWaypoint->position))
		{
			BuildPathTo(_currentWaypoint->position);
		}
    }
}

bool CAIBrain::FollowPath(int tick, float dt)
{
	Vector2 pos;
    if (_path.Peek((char*)&pos, sizeof(pos)) == sizeof(pos))
    {
        _owner->AIMovementInput(tick, pos);

        if (Reached(pos))
        {
			_path.MoveFront(sizeof(pos));
        }

        return true;
    }

    return false;
}

void CAIBrain::ClearPath()
{
    _path.ClearBuffer();
}

void CAIBrain::BuildPathTo(Vector2 target)
{
    Vector2 current = _owner->GetPosition();
    _path.ClearBuffer();
    _pathTarget = target;
    if (_pathFinder->JPSFindPath({(int)current.x, (int)current.y}, { (int)target.x, (int)target.y }))
    {
        for (auto iter = _pathFinder->begin(); iter != _pathFinder->end(); iter++)
        {
            CJPS::Coord coord = *iter;
            Vector2 center;
            center.x = coord.x + 0.5f;
            center.y = coord.y + 0.5f;
            _path.Enqueue((char*)&center, sizeof(center));
        }
    }
}

Character* CAIBrain::FindNearestVisiblePlayer(CollisionManager* collision)
{
	Vector2 current = _owner->GetPosition();

	Character* nearestPlayer = nullptr;
	float minDistSq = FLT_MAX;

	ShadowCaster caster;
	caster.ComputeFOV(*_map, (int)current.x, (int)current.y, (int)MAX_CHASE_DISTANCE, [this, collision, &current, &nearestPlayer, &minDistSq](int cx, int cy)
	{
        collision->ForEach(CollisionManager::OBJECT_PLAYER, 
            cx / CollisionManager::CELL_SIZE, 
            cy / CollisionManager::CELL_SIZE, 
            [this, &current, &nearestPlayer, &minDistSq](void* owner)
        {
            Character* player = (Character*)owner;
            if (player == _owner)
            {
                return;
            }

			float dx = player->GetPosition().x - current.x;
			float dy = player->GetPosition().y - current.y;

			float distSq = dx * dx + dy * dy;

			if (distSq < minDistSq)
			{
				minDistSq = distSq;
				nearestPlayer = player;
			}
        });
	});

	return nearestPlayer;
}

const Waypoint* CAIBrain::FindNearestWaypoint()
{
	Vector2 pos = _owner->GetPosition();

	const Waypoint* nearest = nullptr;
	float minDistSq = FLT_MAX;

	const std::vector<Waypoint>& waypoints = _map->GetWaypoints();

	for (int i = 0; i < waypoints.size(); ++i)
	{
		const Waypoint* wp = &waypoints[i];

		float dx = wp->position.x - pos.x;
		float dy = wp->position.y - pos.y;

		float distSq = dx * dx + dy * dy;

		if (distSq < minDistSq)
		{
			minDistSq = distSq;
			nearest = wp;
		}
	}

	return nearest;
}

bool CAIBrain::Reached(const Vector2& point)
{
    Vector2 pos = _owner->GetPosition();

    float dx = point.x - pos.x;
    float dy = point.y - pos.y;

    float distSq = dx * dx + dy * dy;

    return distSq <= REACHED_RADIUS * REACHED_RADIUS;
}

const Waypoint* CAIBrain::PickRandomConnectedWaypoint(const Waypoint* current)
{
	if (current == nullptr)
		return nullptr;

	if (current->linkCount == 0)
		return nullptr;

	int randomIndex = rand() % current->linkCount;

	int linkIndex = current->firstLink + randomIndex;

	const int32_t* links = _map->GetWaypointLinks().data();

	int targetWaypointIndex = links[linkIndex];

	const Waypoint* waypoints = _map->GetWaypoints().data();

	return &waypoints[targetWaypointIndex];
}
