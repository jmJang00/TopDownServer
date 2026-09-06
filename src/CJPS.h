#pragma once
#include "Heap.h"
#include <list>

class CJPS
{
public:
	struct BaseNode
	{
		enum Dir
		{
			LL = 1,
			LU = 1 << 1,
			UU = 1 << 2,
			RU = 1 << 3,
			RR = 1 << 4,
			RD = 1 << 5,
			DD = 1 << 6,
			LD = 1 << 7,
		};

		enum Type
		{
			OPEN,
			CLOSE,
		};

		BaseNode() = default;

		BaseNode(int x, int y, float g, 
			float h, float f, unsigned char dir,
			BaseNode* parent, Type type, int index)
			: x(x)
			, y(y)
			, g(g)
			, h(h)
			, f(f)
			, dir(dir)
			, parent(parent)
			, type(type)
			, index(index)
		{
		}

		int x = 0;
		int y = 0;
		float g = 0;
		float h = 0;
		float f = 0;
		unsigned char dir = 0;
		BaseNode* parent = nullptr;
		Type type = OPEN;
		int index = 0;
	};

	class NodeCompare
	{
	public:
		bool operator()(BaseNode* a, BaseNode* b)
		{
			return a->h < b->h;
		}
	};

	struct Coord
	{
		int x;
		int y;
	};

	template <class T>
	struct Map
	{
		T* map;
		int height;
		int width;

		Map() = default;

		Map(const T* newMap, int newWidth, int newHeight)
			: map(nullptr)
			, width(newWidth)
			, height(newHeight)
		{
			map = new T[width * height];
			if (newMap != nullptr)
			{
				memcpy(map, newMap, sizeof(T) * width * height);
			}
			else
			{
				memset(map, 0, sizeof(T) * width * height);
			}
		}

		~Map()
		{
			delete[] map;
		}

		T* operator[](int x)
		{
			return map + width * x;
		}
	};

	CJPS(const uint8_t* map, int width, int height);
	~CJPS();

	bool SavePath();

	void ClearPath();

	void MakePathPretty();

	bool JPSFindPath(Coord start, Coord end);

	void ClearNode();

	std::list<Coord>::iterator begin()
	{
		return _path.begin();
	}

	std::list<Coord>::iterator end()
	{
		return _path.end();
	}

private:
	BaseNode* CreateNode(int x, int y, float g, unsigned char dir);
	
	void DeleteNode(int x, int y);

	float GetManhattanDist(int startX, int startY, int endX, int endY);

	bool CheckObstacle(int x, int y);

	bool CheckGridLine(Coord start, Coord end);

	BaseNode* MoveLU(int x, int y, float g);

	BaseNode* MoveRU(int x, int y, float g);

	BaseNode* MoveRD(int x, int y, float g);

	BaseNode* MoveLD(int x, int y, float g);

	BaseNode* MoveLL(int x, int y, float g, bool shouldMakeNode, bool* foundCorner);

	BaseNode* MoveUU(int x, int y, float g, bool shouldMakeNode, bool* foundCorner);

	BaseNode* MoveDD(int x, int y, float g, bool shouldMakeNode, bool* foundCorner);

	BaseNode* MoveRR(int x, int y, float g, bool shouldMakeNode, bool* foundCorner);

	Coord _start;
	Coord _end;
	Map<uint8_t> _obstacles;
	Map<BaseNode*> _nodes;
	Heap<BaseNode, NodeCompare> _openList;
	std::list<BaseNode*> _closeList;
	std::list<Coord> _path;
};