#include "pch.h"
#include "CSectorManager.h"
#include "CEntity.h"
#include "CEntityManager.h"
#include "CTopDownServer.h"
#include "CGamePlayer.h"
#include "Character.h"
#include "CGameContent.h"

int gDeltaX[9] = { -1, -1, 0, 1, 1, 1, 0, -1, 0 };
int gDeltaY[9] = { 0, -1, -1, -1, 0, 1, 1, 1, 0 };

CSectorManager::CSectorManager(Proxy* proxy, CTopDownServer* server, CEntityManager* entityMng)
	: _proxy(proxy)
	, _server(server)
	, _entityMng(entityMng)
	, _game(nullptr)
{

}

void CSectorManager::AddSector(int tick, int x, int y, CEntity* entity)
{
	int sectorX = x / SECTOR_SIZE;
	int sectorY = y / SECTOR_SIZE;
	entity->_currSectorX = sectorX;
	entity->_currSectorY = sectorY;
	entity->_nextSectorX = sectorX;
	entity->_nextSectorY = sectorY;
	if (sectorX < 0 || sectorX >= SECTOR_MAX_X || sectorY < 0 || sectorY >= SECTOR_MAX_Y)
	{
		CRASH(true);
		return;
	}
	std::list<CEntity*>& list = _sectors[entity->_currSectorY][entity->_currSectorX];
	list.push_front(entity);
	entity->_sectorIter = list.cbegin();

	if (entity->_type == EEntityType::Player || entity->_type == EEntityType::Spectator)
	{
		SyncStateAroundTo(tick, entity);
	}

	ClearSessions();
	ClearAndGetSessionsAround(entity, false);
	entity->SpawnToSector(tick);
}

void CSectorManager::RemoveSector(int tick, CEntity* entity)
{
	if (entity->_type == EEntityType::Player || entity->_type == EEntityType::Spectator)
	{
		DesyncStateAroundTo(tick, entity);
	}

	ClearSessions();
	GetSessionsAround(entity, false);
	entity->DespawnToSector(tick);

	_sectors[entity->_currSectorY][entity->_currSectorX].erase(entity->_sectorIter);
}

bool CSectorManager::UpdateSector(int tick, CEntity* player)
{
	SectorAround removeSector;
	SectorAround addSector;

	if (GetUpdateSectorAround(player, &removeSector, &addSector))
	{
		for (int i = 0; i < removeSector.count; i++)
		{
			Position pos = removeSector.around[i];
			ClearSessions();
			GetSessionsOneSector(pos.x, pos.y, player);
			player->DespawnToSector(tick);

			if (player->_type != EEntityType::Player && player->_type != EEntityType::Spectator)
				continue;

			std::list<CEntity*>& sector = _sectors[pos.y][pos.x];
			std::list<CEntity*>::iterator iter = sector.begin();
			for (; iter != sector.end(); ++iter)
			{
				CEntity* otherPlayer = *iter;

				if (otherPlayer == player)
					continue;

				if (player->_type == EEntityType::Player)
					otherPlayer->DespawnTo(tick, ((Character*)player)->GetGamePlayer());
				else if (player->_type == EEntityType::Spectator)
					otherPlayer->DespawnTo(tick, ((CSpectator*)player)->GetGamePlayer());
			}
		}

		for (int i = 0; i < addSector.count; i++)
		{
			Position pos = addSector.around[i];
			ClearSessions();
			GetSessionsOneSector(pos.x, pos.y, player);
			player->SpawnToSector(tick);

			if (player->_type != EEntityType::Player && player->_type != EEntityType::Spectator)
				continue;

			std::list<CEntity*>& sector = _sectors[pos.y][pos.x];
			std::list<CEntity*>::iterator iter = sector.begin();
			for (; iter != sector.end(); ++iter)
			{
				CEntity* otherPlayer = *iter;

				if (otherPlayer == player)
					continue;

				if (player->_type == EEntityType::Player)
					otherPlayer->SpawnTo(tick, ((Character*)player)->GetGamePlayer());
				else if (player->_type == EEntityType::Spectator)
					otherPlayer->SpawnTo(tick, ((CSpectator*)player)->GetGamePlayer());
			}
		}

		std::list<CEntity*>& currSector = _sectors[player->_currSectorY][player->_currSectorX];
		std::list<CEntity*>& nextSector = _sectors[player->_nextSectorY][player->_nextSectorX];
		nextSector.splice(nextSector.cend(), currSector, player->_sectorIter);

		player->_currSectorX = player->_nextSectorX;
		player->_currSectorY = player->_nextSectorY;

		return true;
	}

	return false;
}

void CSectorManager::GetSectorAround(int sectorX, int sectorY, SectorAround* sectorAround)
{
	int cnt = 0;
	Position* pos = sectorAround->around;
	for (int i = 0; i < 9; i++)
	{
		int nx = sectorX + gDeltaX[i];
		int ny = sectorY + gDeltaY[i];

		if (nx < 0 || nx >= SECTOR_MAX_X || ny < 0 || ny >= SECTOR_MAX_Y)
			continue;

		pos->x = nx;
		pos->y = ny;
		cnt++;
		pos++;
	}

	sectorAround->count = cnt;
}

void CSectorManager::GetOverlappingSector(Rect* rect, SectorAround* sectorAround)
{
	int cnt = 0;
	Position* pos = sectorAround->around;

	int startSectorX = rect->start.x / SECTOR_SIZE;
	int endSectorX = rect->end.x / SECTOR_SIZE;
	int startSectorY = rect->start.y / SECTOR_SIZE;
	int endSectorY = rect->end.y / SECTOR_SIZE;

	for (int sx = startSectorX; sx <= endSectorX; ++sx)
	{
		for (int sy = startSectorY; sy <= endSectorY; ++sy)
		{
			if (sx < 0 || sx >= SECTOR_MAX_X || sy < 0 || sy >= SECTOR_MAX_Y)
				continue;

			pos->x = sx;
			pos->y = sy;
			cnt++;
			pos++;
		}
	}

	sectorAround->count = cnt;
}

bool CSectorManager::GetUpdateSectorAround(CEntity* entity, SectorAround* removeSector, SectorAround* addSector)
{
	// 현재 섹터 좌표를 구한다
	int currSectorX = entity->_currSectorX;
	int currSectorY = entity->_currSectorY;
	int nextSectorX = entity->_nextSectorX;
	int nextSectorY = entity->_nextSectorY;

	if (currSectorX == nextSectorX && currSectorY == nextSectorY)
	{
		return false;
	}

	// 좌표의 차를 구한다
	int dx = nextSectorX - currSectorX;
	int dy = nextSectorY - currSectorY;

	memset(removeSector, 0, sizeof(SectorAround));
	memset(addSector, 0, sizeof(SectorAround));

	if (abs(dx) >= 2 || abs(dy) >= 2)
	{
		SLOG(L"Content", L"Move more than two sectors. origin(%d, %d) new(%d, %d)",
			currSectorX, currSectorY, nextSectorX, nextSectorY);
	}

	int startX = currSectorX - 1;
	int startY = currSectorY - 1;
	int endX = currSectorX + 1;
	int endY = currSectorY + 1;

	if (dx < 0)
	{
		endX += dx;
	}
	else
	{
		startX += dx;
	}

	if (dy < 0)
	{
		endY += dy;
	}
	else
	{
		startY += dy;
	}

	int cnt = 0;
	Position* pos = removeSector->around;
	for (int i = 0; i < 9; i++)
	{
		int nx = currSectorX + gDeltaX[i];
		int ny = currSectorY + gDeltaY[i];

		if (nx < 0 || nx >= SECTOR_MAX_X || ny < 0 || ny >= SECTOR_MAX_Y)
			continue;

		if (nx >= startX && nx <= endX && ny >= startY && ny <= endY)
			continue;

		pos->x = nx;
		pos->y = ny;
		cnt++;
		pos++;
	}
	removeSector->count = cnt;

	cnt = 0;
	pos = addSector->around;
	for (int i = 0; i < 9; i++)
	{
		int nx = nextSectorX + gDeltaX[i];
		int ny = nextSectorY + gDeltaY[i];

		if (nx < 0 || nx >= SECTOR_MAX_X || ny < 0 || ny >= SECTOR_MAX_Y)
			continue;

		if (nx >= startX && nx <= endX && ny >= startY && ny <= endY)
			continue;

		pos->x = nx;
		pos->y = ny;
		cnt++;
		pos++;
	}
	addSector->count = cnt;

	return true;
}

void CSectorManager::GetSessionsOneSector(int sectorX, int sectorY, CEntity* except)
{
	std::list<CEntity*>& sector = _sectors[sectorY][sectorX];

	std::list<CEntity*>::iterator iter = sector.begin();
	for (; iter != sector.end(); ++iter)
	{
		CEntity* entity = *iter;

		if (except != nullptr && entity == except)
			continue;

		FSessionId sessionId = GetSessionId(entity);

		if (sessionId != CSession::INVALID_SESSION_ID)
		{
			_sessionIds.push_back(sessionId);
		}
	}
}

void CSectorManager::GetSessionsAround(CEntity* entity, bool sendMe)
{
	SectorAround sectors;
	GetSectorAround(entity->_currSectorX, entity->_currSectorY, &sectors);

	Position* pos = sectors.around;
	for (int i = 0; i < sectors.count; ++i)
	{
		if (sendMe)
		{
			GetSessionsOneSector(pos->x, pos->y, nullptr);
		}
		else
		{
			GetSessionsOneSector(pos->x, pos->y, entity);
		}
		pos++;
	}
}

void CSectorManager::ClearAndGetSessionsAround(CEntity* entity, bool sendMe)
{
	ClearSessions();
	GetSessionsAround(entity, sendMe);
}

void CSectorManager::SyncStateAroundTo(int tick, CEntity* entity)
{
	SectorAround sectors;
	GetSectorAround(entity->_currSectorX, entity->_currSectorY, &sectors);
	for (int i = 0; i < sectors.count; i++)
	{
		Position pos = sectors.around[i];
		SyncStateOneSectorTo(tick, pos.x, pos.y, entity);
	}
}

void CSectorManager::DesyncStateAroundTo(int tick, CEntity* entity)
{
	SectorAround sectors;
	GetSectorAround(entity->_currSectorX, entity->_currSectorY, &sectors);
	for (int i = 0; i < sectors.count; i++)
	{
		Position pos = sectors.around[i];
		DesyncStateOneSectorTo(tick, pos.x, pos.y, entity);
	}
}

void CSectorManager::SyncStateOneSectorTo(int tick, int sectorX, int sectorY, CEntity* entity)
{
	CGamePlayer* player = GetGamePlayer(entity);
	if (player == nullptr)
		return;

	std::list<CEntity*>& sector = _sectors[sectorY][sectorX];
	std::list<CEntity*>::iterator iter = sector.begin();
	for (; iter != sector.end(); ++iter)
	{
		CEntity* otherEntity = *iter;
		otherEntity->SpawnTo(tick, player);
	}
}

void CSectorManager::DesyncStateOneSectorTo(int tick, int sectorX, int sectorY, CEntity* entity)
{
	CGamePlayer* player = GetGamePlayer(entity);
	if (player == nullptr)
		return;

	std::list<CEntity*>& sector = _sectors[sectorY][sectorX];
	std::list<CEntity*>::iterator iter = sector.begin();
	for (; iter != sector.end(); ++iter)
	{
		CEntity* otherEntity = *iter;
		otherEntity->DespawnTo(tick, player);
	}
}

void CSectorManager::ClearSessions()
{
	_sessionIds.clear();
}

void CSectorManager::SendPacket(MessageArgs& packet)
{
	if (_sessionIds.size() > 0)
	{
		_proxy->Send(_sessionIds.data(), (int)_sessionIds.size(), &packet);
	}
}

CGamePlayer* CSectorManager::GetGamePlayer(CEntity* entity)
{
	if (entity->_type == EEntityType::Player)
		return ((Character*)entity)->GetGamePlayer();

	if (entity->_type == EEntityType::Spectator)
		return ((CSpectator*)entity)->GetGamePlayer();

	return nullptr;
}

FSessionId CSectorManager::GetSessionId(CEntity* entity)
{
	if (entity->_type == EEntityType::Player)
		return ((Character*)entity)->GetGamePlayer()->GetSessionId();

	if (entity->_type == EEntityType::Spectator)
		return ((CSpectator*)entity)->GetGamePlayer()->GetSessionId();

	return CSession::INVALID_SESSION_ID;
}
