#pragma once
#include <vector>
#include <queue>
#include <unordered_set>
#include <JNet/CLambdaPipe.h>

class CEntity;
class CGameContent;
class CEntity;
class CollisionManager;
class CSectorManager;

struct TickCommand
{
    int eventId;
    int tick;
    FLambdaTask* task;

    // 이른 틱이 먼저, 같은 틱이면 먼저 예약한 명령이 먼저 실행된다
    bool operator>(const TickCommand& other) const
    {
        if (tick != other.tick)
            return tick > other.tick;

        return eventId > other.eventId;
    }
};

class CTickScheduler
{
public:
    static constexpr int LEAD_TICK = 2;

    CTickScheduler(CGameContent* game, CollisionManager* collision, CSectorManager* sector, int frameRate);

	template <typename TLambda>
	int ScheduleAt(int tick, TLambda&& task)
	{
		TickCommand cmd{};
		cmd.eventId = ++_eventId;
		cmd.tick = tick;
		cmd.task = FLambdaTask::CreateTask(std::forward<TLambda>(task));

		_pq.push(cmd);

		return cmd.eventId;
	}

	template <typename TLambda>
	int ScheduleAfter(int tick, TLambda&& task)
	{
		TickCommand cmd{};
		cmd.eventId = ++_eventId;
		cmd.tick = _currentTick + tick;
		cmd.task = FLambdaTask::CreateTask(std::forward<TLambda>(task));

		_pq.push(cmd);

		return cmd.eventId;
	}

	template <typename TLambda>
	int ScheduleAfter(float sec, TLambda&& task)
	{
		TickCommand cmd{};
		cmd.eventId = ++_eventId;
		cmd.tick = _currentTick + (int)(sec / _dt);
		cmd.task = FLambdaTask::CreateTask(std::forward<TLambda>(task));

		_pq.push(cmd);

		return cmd.eventId;
	}

    void Cancel(int id);

    void RegisterEntity(CEntity* entity);

    void UnregisterEntity(CEntity* entity);

    void Tick();

    void UpdateEntity();

    void UpdateSector();

    void Clear();

	int GetNextTick() const { return _currentTick + 1; }

    int GetCurrentTick() const { return _currentTick; }

	int GetServerTick() const { return _serverTick; }

    float GetDeltaTime() const { return _dt; }

    int GetTickFrequency() const { return _tickFrequency; }

	int TimeToTick(float time) const { return (int)(time / _dt); }

private:

    float _dt;

    int _tickFrequency;
    int _eventId;
    int _currentTick;
	int _serverTick;
    CGameContent* _game;
    CollisionManager* _collision;
	CSectorManager* _sector;

    std::vector<CEntity*> _entities;
    std::priority_queue<TickCommand, std::vector<TickCommand>, std::greater<TickCommand>> _pq;
    std::unordered_set<int> _canceled;
};
