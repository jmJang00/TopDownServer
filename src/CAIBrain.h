#pragma once
#include <vector>
#include <JCore/CRingBuffer.h>
#include "Packet.h"

class Character;
class CollisionManager;
struct Waypoint;
class GridMap;
class CEntityManager;
class CJPS;
class Proxy;

enum class AIState
{
    Patrol,
    Chase,
    Attack,
    Return
};

class CAIBrain
{
public:
    constexpr static float ATTACK_RANGE = 20.f;
    constexpr static float MAX_CHASE_DISTANCE = 80.f;
    constexpr static float WAYPOINT_REACHED_DIST = 1.f;
    constexpr static float MIN_SHOOT_ANGLE = 5.f;
    constexpr static float REACHED_RADIUS = 1.f;

    constexpr static int AI_SENSE_INTERVAL = 60;
	constexpr static int AI_THINK_INTERVAL = 20;
	constexpr static int AI_ACT_INTERVAL = 5;
    
    CAIBrain();

    void Setup(
		GridMap* map,
		CEntityManager* entityMng,
		CJPS* pathFinder,
        Character* owner);

	void Initialize(int tick);

    void Update(
        int tick, 
        float dt, 
        CollisionManager* collision);

private:
    void Sense(int tick, float dt, CollisionManager* collision);
    void Think(int tick, float dt);
    void Act(int tick, float dt);
    void ChangeState(AIState state);
    void OnStateChanged(AIState oldState, AIState newState);

    // Action
    void ActPatrol(int tick, float dt);
    void ActChase(int tick, float dt);
    void ActAttack(int tick, float dt);
    void ActReturn(int tick, float dt);
    bool FollowPath(int tick, float dt);

    // Sensing
    void ClearPath();
    void BuildPathTo(Vector2 target);
    Character* FindNearestVisiblePlayer(CollisionManager* collision);
    const Waypoint* FindNearestWaypoint();
    bool Reached(const Vector2& point);
    const Waypoint* PickRandomConnectedWaypoint(const Waypoint* current);

private:
    GridMap* _map;
    CJPS* _pathFinder;
    CEntityManager* _entity;
    const Waypoint* _currentWaypoint;
    long _nearestPlayerCharId;
    CRingBuffer _path;
	Vector2 _pathTarget;
    float _distToPlayer;
    float _distToWaypoint;
    int _nextSenseTick;
    int _nextThinkTick;
    int _nextActTick;
    Character* _owner;
    AIState _state;
    AIState _prevState;
};
