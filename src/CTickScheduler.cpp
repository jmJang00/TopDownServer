#include "pch.h"
#include <algorithm>
#include "CTickScheduler.h"
#include "CEntity.h"
#include "CGameContent.h"
#include "CSectorManager.h"
#include "Vector.h"

CTickScheduler::CTickScheduler(CGameContent* game, CollisionManager* collision, CSectorManager* sector, int frameRate)
{
    _dt = 1.0f / frameRate;
    _tickFrequency = frameRate;
    _currentTick = 0;
    _serverTick = LEAD_TICK;
    _game = game;
    _collision = collision;
    _eventId = 0;
	_sector = sector;
}

void CTickScheduler::Cancel(int id)
{
    _canceled.insert(id);
}

void CTickScheduler::RegisterEntity(CEntity* entity)
{
    _entities.push_back(entity);
}

void CTickScheduler::UnregisterEntity(CEntity* entity)
{
	Container::RemoveSwapIf(_entities, [entity](CEntity* curr)
	{
		return curr == entity;
	});
}

void CTickScheduler::Tick()
{
    ++_currentTick;
    ++_serverTick;

	while (_pq.size() > 0)
	{
		// 실행 중에 새 명령이 예약되면 큐가 바뀌므로 복사해 두고 먼저 뺀다
		const TickCommand command = _pq.top();

		if (_canceled.find(command.eventId) != _canceled.end())
		{
			_pq.pop();
			FLambdaTask::ReleaseTask(command.task);
			continue;
		}

		if (command.tick > _currentTick)
		{
			break;
		}

		_pq.pop();
		command.task->Invoke();
		FLambdaTask::ReleaseTask(command.task);
	}
}

void CTickScheduler::UpdateEntity()
{
    const size_t count = _entities.size();

    for (size_t i = 0; i < count; ++i)
    {
        CEntity* entity = _entities[i];

        // Remove 예약된 객체는 Tick 안 함
        if (entity->_pendingDestroy)
            continue;

		entity->Tick(_currentTick, _dt, _collision);
    }
}

void CTickScheduler::UpdateSector()
{
    const size_t count = _entities.size();

    for (size_t i = 0; i < count; ++i)
    {
        CEntity* entity = _entities[i];

        // Remove 예약된 객체는 Tick 안 함
        if (entity->_pendingDestroy)
            continue;

		_sector->UpdateSector(_currentTick, entity);
    }
}

void CTickScheduler::Clear()
{
	while (_pq.size() > 0)
	{
		const TickCommand& command = _pq.top();
		FLambdaTask::ReleaseTask(command.task);
		_pq.pop();
	}

	_canceled.clear();
    _currentTick = 0;
    _serverTick = LEAD_TICK;
    _eventId = 0;
}
