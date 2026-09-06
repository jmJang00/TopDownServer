#pragma once
#include <stdint.h>
#include <vector>
#include "MathUtil.h"
#include "Packet.h"
#include "CEntity.h"

class GridMap;
class CEntity;

enum ECollisionShape : uint8_t
{
    COLLISION_CIRCLE,
    COLLISION_BOX,
};

struct CollisionObject
{
    uint32_t type;
    bool isStatic;
    ECollisionShape shape;
    Vector2 position;
    union
    {
        float radius;
        Vector2 halfSize;
    };
    int32_t cellX;
    int32_t cellY;
    void* owner;

    void Reset()
    {
        type = 0;
		position = Vector2{ 0.f, 0.f };
        radius = 1.0f;
        cellX = -1;
        cellY = -1;
        owner = nullptr;
    }
};

struct RaycastHit
{
    bool hit;
    float distance;
    Vector2 position;
    CollisionObject* object;
    int32_t cellX;
    int32_t cellY;
};

class CollisionManager
{
public:
    // 가능한 셀 사이즈 1, 2, 4
    static constexpr int CELL_SIZE = 4;
    static constexpr float HALF_CELL_SIZE = (float)CELL_SIZE / 2;

	enum ECollisionType : uint32_t
    {
        NONE = 0,
        OBJECT_PLAYER = 1,
        OBJECT_ENEMY = 1 << 2,
        OBJECT_OBSTACLE = 1 << 3,
    };

    struct Cell
    {
        std::vector<CollisionObject*> objects;
        uint32_t rayQueryId;
    };

public:
    CollisionManager();

    bool Initialize(GridMap* map);

    void AddObject(CollisionObject* obj);
    void RemoveObject(CollisionObject* obj);
    void MoveObject(CollisionObject* obj, float x, float y);

    int GetObjectsCount();

    static void MakeCollider(CollisionObject* obj, CEntity* entity, 
        float radius, bool isStatic);

    static void MakeCollider(CollisionObject* obj, CEntity* entity, 
        float width, float height, bool isStatic);

    static ECollisionType GetCollisionType(CEntity* entity);

    // 여기서 targetRadius는 검색 범위를 의미함
    bool CheckWallCollision(float x, float y, float radius, float targetRadius) const;

    CollisionObject* FindObjectCollision(CollisionObject* self, uint32_t targetType, float targetRadius);

    bool Raycast(Vector2 start, Vector2 dir, float maxDistance, uint32_t targetType, float targetRadius, RaycastHit& outHit);

    bool CheckRaycastCellCollision(
        int mapX,
        int mapY,
        float traveled,
        float maxDistance,
        Vector2 start,
        Vector2 dir,
        uint32_t targetType,
		float targetRadius,
        RaycastHit& outHit);

	template<typename Func>
	void ForEach(
        int type,
		int x,
		int y,
		Func&& func)
	{
        if (x < 0 || x >= _width || y < 0 || y >= _height)
        {
            return;
        }

		const std::vector<CollisionObject*>& list = GetCell(x, y).objects;

        for (size_t i = 0; i < list.size(); ++i)
        {
			CollisionObject* other = list[i];

            if (other->type == type)
            {
				func(other->owner);
            }
        }
	}

    static bool RayVsCircle(Vector2 start, Vector2 dir, float maxDistance, CollisionObject* obj, float& outDistance);
    static bool RayVsBox(Vector2 start, Vector2 dir, float maxDistance, CollisionObject* obj, float& outDistance);

private:
    inline Cell& GetCell(int32_t x, int32_t y);
    inline const Cell& GetCell(int32_t x, int32_t y) const;

    inline bool IsValidCell(int32_t x, int32_t y) const;

    static inline int32_t ToCell(float v);
    static inline float Clamp(float v, float min, float max);

    static bool BoxVsCell(
        const Vector2& boxPos, const Vector2& boxHalfSize,
        float cellPosX, float cellPosY);

    static bool CircleVsCell(
        const Vector2& circlePos, float radius,
        float cellPosX, float cellPosY);

    static bool CollideWith(const CollisionObject& a, const CollisionObject& b);

    static bool CircleVsCircle(
        const Vector2& apos, float aradius,
        const Vector2& bpos, float bradius);

    static bool CircleVsBox(
        const Vector2& circlePos, float radius,
        const Vector2& boxPos, const Vector2& boxHalfSize);

    static bool BoxVsBox(
        const Vector2& apos, const Vector2& ahalfSize,
        const Vector2& bpos, const Vector2& bhalfSize);

private:
    uint32_t _rayQueryId;
    int32_t _objCnt;
    GridMap* _map;
    int32_t _width;
    int32_t _height;
    std::vector<Cell> _cells;
};
