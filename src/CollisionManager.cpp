#include "pch.h"
#include <math.h>
#include "CollisionManager.h"
#include "GridMap.h"
#include "CEntity.h"

static int gDeltaX[9] = { -1, -1, 0, 1, 1, 1, 0, -1, 0 };
static int gDeltaY[9] = { 0, -1, -1, -1, 0, 1, 1, 1, 0 };

CollisionManager::CollisionManager() 
    : _map(nullptr)
    , _width(0)
    , _height(0)
    , _objCnt(0)
    , _rayQueryId(0)
{
}

bool CollisionManager::Initialize(GridMap* map)
{
    if (map == nullptr)
        return false;

    _map = map;
    _width = map->GetWidth() / CELL_SIZE;
    _height = map->GetHeight() / CELL_SIZE;
    _objCnt = 0;
    _rayQueryId = 0;

    _cells.resize(_width * _height);

    return true;
}

void CollisionManager::AddObject(CollisionObject* obj)
{
    if (!IsValidCell(obj->cellX, obj->cellY))
        return;

    GetCell(obj->cellX, obj->cellY).objects.push_back(obj);

    _objCnt++;
}

void CollisionManager::RemoveObject(CollisionObject* obj)
{
    if (!IsValidCell(obj->cellX, obj->cellY))
        return;

    std::vector<CollisionObject*>& list = GetCell(obj->cellX, obj->cellY).objects;

    for (size_t i = 0; i < list.size(); ++i)
    {
        if (list[i] == obj)
        {
            list[i] = list.back();
            list.pop_back();
			_objCnt--;
            return;
        }
    }
}

void CollisionManager::MoveObject(CollisionObject* obj, float x, float y)
{
    int32_t newCellX = ToCell(x);
    int32_t newCellY = ToCell(y);

    if (!IsValidCell(newCellX, newCellY))
        return;

    if (newCellX != obj->cellX || newCellY != obj->cellY)
    {
        RemoveObject(obj);

        obj->cellX = newCellX;
        obj->cellY = newCellY;

        GetCell(newCellX, newCellY).objects.push_back(obj);
		_objCnt++;
    }

    obj->position.x = x;
    obj->position.y = y;
}

int CollisionManager::GetObjectsCount()
{
    return _objCnt;
}

void CollisionManager::MakeCollider(CollisionObject* obj, CEntity* entity, 
    float radius, bool isStatic)
{
    Vector2 pos = entity->GetPosition();
    obj->position.x = pos.x;
    obj->position.y = pos.y;
	obj->cellX = ToCell(pos.x);
	obj->cellY = ToCell(pos.y);
    obj->type = GetCollisionType(entity);
    obj->shape = ECollisionShape::COLLISION_CIRCLE;
    obj->radius = radius;
    obj->isStatic = isStatic;
    obj->owner = entity;
}

void CollisionManager::MakeCollider(CollisionObject* obj, CEntity* entity, 
    float width, float height, bool isStatic)
{
    Vector2 pos = entity->GetPosition();
    obj->position.x = pos.x;
    obj->position.y = pos.y;
	obj->cellX = ToCell(pos.x);
	obj->cellY = ToCell(pos.y);
    obj->type = GetCollisionType(entity);
    obj->shape = ECollisionShape::COLLISION_BOX;
    obj->halfSize.x = width / 2;
    obj->halfSize.y = height / 2;
    obj->isStatic = isStatic;
    obj->owner = entity;
}

CollisionManager::ECollisionType CollisionManager::GetCollisionType(CEntity* entity)
{
    switch (entity->_type)
    {
        case EEntityType::Player:
            return OBJECT_PLAYER;
        case EEntityType::Bullet:
            return NONE;
        case EEntityType::Enemy:
            return OBJECT_ENEMY;
        case EEntityType::Chest:
            return OBJECT_OBSTACLE;
        case EEntityType::Spectator:
            return NONE;
		default:
            return NONE;
    }
}

bool CollisionManager::CheckWallCollision(float x, float y, float radius, float targetRadius) const
{
    int32_t minX = ToCell(x - targetRadius);
    int32_t minY = ToCell(y - targetRadius);
    int32_t maxX = ToCell(x + targetRadius);
    int32_t maxY = ToCell(y + targetRadius);
    Vector2 circlePos;
    circlePos.x = x;
    circlePos.y = y;

    for (int32_t gy = minY; gy <= maxY; ++gy)
    {
        for (int32_t gx = minX; gx <= maxX; ++gx)
        {
            if (_map->IsBlocked(gx * CELL_SIZE, gy * CELL_SIZE))
            {
				if (CircleVsCell(circlePos, radius, (float)gx, (float)gy))
					return true;
            }
            else
            {
                const std::vector<CollisionObject*>& list = GetCell(gx, gy).objects;

                for (size_t i = 0; i < list.size(); ++i)
                {
                    CollisionObject* obj = list[i];
                    if (!obj->isStatic)
                    {
                        continue;
                    }

                    bool collided = false;

					switch (obj->shape)
					{
					case ECollisionShape::COLLISION_CIRCLE:
						collided = CircleVsCircle(circlePos, radius, obj->position, obj->radius);
						break;

					case ECollisionShape::COLLISION_BOX:
						collided = CircleVsBox(circlePos, radius, obj->position, obj->halfSize);
						break;
					}

					if (collided)
						return true;
                }
            }
        }
    }

    return false;
}

CollisionObject* CollisionManager::FindObjectCollision(CollisionObject* self, uint32_t targetType, float targetRadius)
{
    int32_t minX = ToCell(self->position.x - targetRadius);
    int32_t minY = ToCell(self->position.y - targetRadius);
    int32_t maxX = ToCell(self->position.x + targetRadius);
    int32_t maxY = ToCell(self->position.y + targetRadius);

    for (int32_t gy = minY; gy <= maxY; ++gy)
    {
        for (int32_t gx = minX; gx <= maxX; ++gx)
        {
            if (!IsValidCell(gx, gy))
                continue;

            std::vector<CollisionObject*>& list = GetCell(gx, gy).objects;

            for (size_t i = 0; i < list.size(); ++i)
            {
                CollisionObject* other = list[i];

                if (other == self || !(other->type & targetType) || other->isStatic)
                    continue;

                if (CollideWith(*self, *other))
                    return other;
            }
        }
    }

    return nullptr;
}

bool CollisionManager::Raycast(Vector2 start, Vector2 dir, float maxDistance, 
    uint32_t targetType, float targetRadius, RaycastHit& outHit)
{
    _rayQueryId++;

    outHit.hit = false;

    dir = Normalize(dir);

    int32_t cellX = ToCell(start.x);
    int32_t cellY = ToCell(start.y);

    // 현재 셀 검사는 고의적으로 제외

    // 각 축으로 셀 하나를 지나는 데 필요한 거리
    float deltaDistX = (dir.x == 0.0f) ? 999999.0f : fabsf(CELL_SIZE / dir.x);
    float deltaDistY = (dir.y == 0.0f) ? 999999.0f : fabsf(CELL_SIZE / dir.y);

    int32_t stepX;
    int32_t stepY;

    float sideDistX;
    float sideDistY;

    int32_t mapX = cellX * CELL_SIZE;
    int32_t mapY = cellY * CELL_SIZE;

    if (dir.x < 0) 
    { 
        stepX = -1; 
        sideDistX = (start.x - mapX) / CELL_SIZE * deltaDistX; 
    }
    else 
    { 
        stepX = 1; 
        sideDistX = (dir.x == 0.0f) ? deltaDistX : ((mapX + CELL_SIZE) - start.x) / CELL_SIZE * deltaDistX; 
    }

	if (dir.y < 0)
	{
		stepY = -1; 
        sideDistY = (start.y - mapY) / CELL_SIZE * deltaDistY;
	}
	else 
    { 
        stepY = 1; 
        sideDistY = (dir.y == 0.0f) ? deltaDistY : ((mapY + CELL_SIZE) - start.y) / CELL_SIZE * deltaDistY; 
    }

    float traveled = 0.0f;

    while (traveled <= maxDistance)
    {
        // 지금까지 찾은 표적보다 멀리 왔으면 그 앞에 벽도 더 가까운 표적도 없다
        if (outHit.hit && outHit.distance <= traveled)
        {
            return true;
        }

        if (CheckRaycastCellCollision(cellX, cellY, traveled, 
            maxDistance, start, dir, targetType, targetRadius, outHit))
        {
            return true;
        }

		if (sideDistX < sideDistY)
		{
			traveled = sideDistX;
			sideDistX += deltaDistX;
			cellX += stepX;
		}
		else if (sideDistX > sideDistY)
		{
			traveled = sideDistY;
			sideDistY += deltaDistY;
			cellY += stepY;
		}
		else
		{
			traveled = sideDistX;
			sideDistY += deltaDistY;
			sideDistX += deltaDistX;
			cellY += stepY;
			cellX += stepX;
		}
    }

	return outHit.hit;
}

bool CollisionManager::CheckRaycastCellCollision(
	int mapX,
	int mapY,
	float traveled,
	float maxDistance,
	Vector2 start,
	Vector2 dir,
	uint32_t targetType,
    float targetRadius,
	RaycastHit & outHit)
{
	if (!IsValidCell(mapX, mapY))
		return false;

	if (_map->IsBlocked(mapX * CELL_SIZE, mapY * CELL_SIZE))
	{
		outHit.hit = true;
		outHit.object = nullptr;
		outHit.cellX = mapX;
		outHit.cellY = mapY;
		outHit.distance = traveled;
		outHit.position.x = start.x + dir.x * traveled;
		outHit.position.y = start.y + dir.y * traveled;

		return true;
	}

    int32_t minX = ToCell(mapX * CELL_SIZE - targetRadius);
    int32_t minY = ToCell(mapY * CELL_SIZE - targetRadius);
    int32_t maxX = ToCell((mapX + 1) * CELL_SIZE + targetRadius);
    int32_t maxY = ToCell((mapY + 1) * CELL_SIZE + targetRadius);

    for (int32_t my = minY; my <= maxY; ++my)
    {
        for (int32_t mx = minX; mx <= maxX; ++mx)
        {
            if (!IsValidCell(mx, my))
            {
                continue;
            }

            Cell& cell = GetCell(mx, my);
            if (cell.rayQueryId == _rayQueryId)
            {
                continue;
            }

            cell.rayQueryId = _rayQueryId;
            std::vector<CollisionObject*>& list = cell.objects;

            for (size_t i = 0; i < list.size(); ++i)
            {
                CollisionObject* obj = list[i];

                if ((obj->type & targetType) == 0)
                    continue;

                float hitDistance;
                bool collided = false;

                switch (obj->shape)
                {
                case ECollisionShape::COLLISION_CIRCLE:
                    collided = RayVsCircle(start, dir, maxDistance, obj, hitDistance);
                    break;

                case ECollisionShape::COLLISION_BOX:
                    collided = RayVsBox(start, dir, maxDistance, obj, hitDistance);
                    break;
                }

                // 옆 셀의 표적도 검사하므로 바로 확정하지 않고 가장 가까운 것만 남긴다
                if (collided && (!outHit.hit || hitDistance < outHit.distance))
                {
                    outHit.hit = true;
                    outHit.object = obj;
                    outHit.cellX = mapX;
                    outHit.cellY = mapY;
                    outHit.distance = hitDistance;

                    outHit.position.x = start.x + dir.x * hitDistance;
                    outHit.position.y = start.y + dir.y * hitDistance;
                }
            }
        }
    }

	return false;
}

inline CollisionManager::Cell& CollisionManager::GetCell(int32_t x, int32_t y)
{
    return _cells[y * _width + x];
}

inline const CollisionManager::Cell& CollisionManager::GetCell(int32_t x, int32_t y) const
{
    return _cells[y * _width + x];
}

inline bool CollisionManager::IsValidCell(int32_t x, int32_t y) const
{
    return (uint32_t)x < (uint32_t)_width && (uint32_t)y < (uint32_t)_height;
}

inline int32_t CollisionManager::ToCell(float v)
{
    return (int32_t)floorf(v) / CELL_SIZE;
}

inline float CollisionManager::Clamp(float v, float min, float max)
{
    if (v < min)
        return min;

    if (v > max)
        return max;

    return v;
}

bool CollisionManager::CircleVsCircle(
    const Vector2& apos, float aradius,
    const Vector2& bpos, float bradius)
{
    float dx = apos.x - bpos.x;
    float dy = apos.y - bpos.y;

    float radius = aradius + bradius;

    return dx * dx + dy * dy <= radius * radius;
}

bool CollisionManager::CircleVsCell(
    const Vector2& circlePos, float radius,
    float cellPosX, float cellPosY)
{
    float nearestX = Clamp(
        circlePos.x,
        cellPosX * CELL_SIZE,
        (cellPosX + 1) * CELL_SIZE);

    float nearestY = Clamp(
        circlePos.y,
        cellPosY * CELL_SIZE,
        (cellPosY + 1) * CELL_SIZE);

    float dx = circlePos.x - nearestX;
    float dy = circlePos.y - nearestY;

    return dx * dx + dy * dy <= radius * radius;
}

bool CollisionManager::BoxVsCell(
    const Vector2& boxPos, const Vector2& boxHalfSize,
    float cellPosX, float cellPosY)
{
    return
        fabsf(boxPos.x - (cellPosX * CELL_SIZE + HALF_CELL_SIZE)) <=
            boxHalfSize.x + HALF_CELL_SIZE &&
        fabsf(boxPos.y - (cellPosY * CELL_SIZE + HALF_CELL_SIZE)) <=
            boxHalfSize.y + HALF_CELL_SIZE;
}

bool CollisionManager::CircleVsBox(
    const Vector2& circlePos, float radius,
    const Vector2& boxPos, const Vector2& boxHalfSize)
{
    float nearestX = Clamp(
        circlePos.x,
        boxPos.x - boxHalfSize.x,
        boxPos.x + boxHalfSize.x);

    float nearestY = Clamp(
        circlePos.y,
        boxPos.y - boxHalfSize.y,
        boxPos.y + boxHalfSize.y);

    float dx = circlePos.x - nearestX;
    float dy = circlePos.y - nearestY;

    return dx * dx + dy * dy <= radius * radius;
}

bool CollisionManager::BoxVsBox(
    const Vector2& apos, const Vector2& ahalfSize,
	const Vector2& bpos, const Vector2& bhalfSize)
{
    return fabsf(apos.x - bpos.x) <= ahalfSize.x + bhalfSize.x &&
           fabsf(apos.y - bpos.y) <= ahalfSize.y + bhalfSize.y;
}

bool CollisionManager::CollideWith(const CollisionObject& a, const CollisionObject& b)
{
    switch (a.shape)
    {
    case ECollisionShape::COLLISION_CIRCLE:
        switch (b.shape)
        {
        case ECollisionShape::COLLISION_CIRCLE:
            return CircleVsCircle(a.position, a.radius,
                                  b.position, b.radius);
        case ECollisionShape::COLLISION_BOX:
            return CircleVsBox(a.position, a.radius,
                               b.position, b.halfSize);
        }
        break;

    case ECollisionShape::COLLISION_BOX:
        switch (b.shape)
        {
        case ECollisionShape::COLLISION_CIRCLE:
            return CircleVsBox(b.position, b.radius,
                               a.position, a.halfSize);

        case ECollisionShape::COLLISION_BOX:
			return BoxVsBox(a.position, a.halfSize,
							b.position, b.halfSize);
        }
        break;
    }

    return false;
}

bool CollisionManager::RayVsCircle(Vector2 start, Vector2 dir, float maxDistance, CollisionObject* obj, float& outDistance)
{
    float ox = start.x - obj->position.x;
    float oy = start.y - obj->position.y;

    float b = ox * dir.x + oy * dir.y;
    float c = ox * ox + oy * oy - obj->radius * obj->radius;

    float h = b * b - c;

    if (h < 0.0f)
        return false;

    h = sqrtf(h);

    float t = -b - h;

    if (t < 0.0f)
        t = -b + h;

    if (t < -0.01f || t > maxDistance)
        return false;

    outDistance = t;

    return true;
}

bool CollisionManager::RayVsBox(
    Vector2 start,
    Vector2 dir,
    float maxDistance,
    CollisionObject* obj,
    float& outDistance)
{
    float minX = obj->position.x - obj->halfSize.x;
    float maxX = obj->position.x + obj->halfSize.x;
    float minY = obj->position.y - obj->halfSize.y;
    float maxY = obj->position.y + obj->halfSize.y;

    float tMin = 0.0f;
    float tMax = maxDistance;

    // X axis
    if (dir.x == 0.0f)
    {
        if (start.x < minX || start.x > maxX)
            return false;
    }
    else
    {
        float tx1 = (minX - start.x) / dir.x;
        float tx2 = (maxX - start.x) / dir.x;

        if (tx1 > tx2)
        {
            float temp = tx1;
            tx1 = tx2;
            tx2 = temp;
        }

        if (tx1 > tMin)
            tMin = tx1;

        if (tx2 < tMax)
            tMax = tx2;

        if (tMin > tMax)
            return false;
    }

    // Y axis
    if (dir.y == 0.0f)
    {
        if (start.y < minY || start.y > maxY)
            return false;
    }
    else
    {
        float ty1 = (minY - start.y) / dir.y;
        float ty2 = (maxY - start.y) / dir.y;

        if (ty1 > ty2)
        {
            float temp = ty1;
            ty1 = ty2;
            ty2 = temp;
        }

        if (ty1 > tMin)
            tMin = ty1;

        if (ty2 < tMax)
            tMax = ty2;

        if (tMin > tMax)
            return false;
    }

    outDistance = tMin;
    return true;
}