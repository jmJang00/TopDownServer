#pragma once
#include <list>
#include <vector>
#include <JNet/CSession.h>
#include "Proxy.h"

constexpr int RANGE_MOVE_TOP = 0;
constexpr int RANGE_MOVE_LEFT = 0;
constexpr int RANGE_MOVE_RIGHT = 200;
constexpr int RANGE_MOVE_BOTTOM = 200;

constexpr int SECTOR_SIZE = 20;
constexpr int SECTOR_MAX_X = (RANGE_MOVE_RIGHT - 1) / SECTOR_SIZE + 1;
constexpr int SECTOR_MAX_Y = (RANGE_MOVE_BOTTOM - 1) / SECTOR_SIZE + 1;

class CTopDownServer;
class CGameContent;
class CEntityManager;
class CEntity;
class Character;
class CGamePlayer;

struct Position
{
	int x;
	int y;
};

struct Rect
{
	Rect(int startX, int startY, int endX, int endY)
	{
		if (startX > endX)
		{
			start.x = endX;
			end.x = startX;
		}
		else
		{
			start.x = startX;
			end.x = endX;
		}

		if (startY > endY)
		{
			start.y = endY;
			end.y = startY;
		}
		else
		{
			start.y = startY;
			end.y = endY;
		}
	}

	Rect(Position& posA, Position& posB)
	{
		if (posA.x > posB.x)
		{
			start.x = posB.x;
			end.x = posA.x;
		}
		else
		{
			start.x = posA.x;
			end.x = posB.x;
		}

		if (posA.y > posB.y)
		{
			start.y = posB.y;
			end.y = posA.y;
		}
		else
		{
			start.y = posA.y;
			end.y = posB.y;
		}
	}

	Position start;
	Position end;
};

struct SectorAround 
{
	int count;
	Position around[9];
};

class CSectorManager
{
public:
	CSectorManager(Proxy* proxy, CTopDownServer* server, CEntityManager* entityMng);

	void AddSector(int tick, int x, int y, CEntity* entity);

	void RemoveSector(int tick, CEntity* entity);

	bool UpdateSector(int tick, CEntity* entity);

	void GetSectorAround(int sectorX, int sectorY, SectorAround* sectorAround);

	void GetOverlappingSector(Rect* rect, SectorAround* sectorAround);

	bool GetUpdateSectorAround(CEntity* entity, SectorAround* removeSector, SectorAround* addSector);

	void GetSessionsOneSector(int sectorX, int sectorY, CEntity* except);
	void GetSessionsAround(CEntity* entity, bool sendMe);
	void ClearAndGetSessionsAround(CEntity* entity, bool sendMe);

	void SyncStateAroundTo(int tick, CEntity* entity);
	void DesyncStateAroundTo(int tick, CEntity* entity);
	void SyncStateOneSectorTo(int tick, int sectorX, int sectorY, CEntity* entity);
	void DesyncStateOneSectorTo(int tick, int sectorX, int sectorY, CEntity* entity);
	
	void ClearSessions();

	void SendPacket(MessageArgs& packet);

private:
	CGamePlayer* GetGamePlayer(CEntity* entity);
	FSessionId GetSessionId(CEntity* entity);
	
	Proxy* _proxy;
	CTopDownServer* _server;
	CEntityManager* _entityMng;
	CGameContent* _game;
	std::vector<FSessionId> _sessionIds;
	std::list<CEntity*> _sectors[SECTOR_MAX_Y][SECTOR_MAX_X];
};

