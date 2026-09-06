#include "pch.h"
#include "CJPS.h"
#include <JCore/Profiler.h>
#include <JCore/CFreeList.h>
#include <JCore/DebugTypeRegistry.h>

CFreeList<CJPS::BaseNode> g_NodePool("JPS_Node", false);

CJPS::BaseNode* CJPS::CreateNode(int x, int y, float g, unsigned char dir)
{
	BaseNode* node = g_NodePool.Alloc();
	node->x = x;
	node->y = y;
	node->dir = dir;
	node->f = GetManhattanDist(x, y, _end.x, _end.y);
	node->g = g;
	node->h = node->f + node->g;
	node->type = BaseNode::OPEN;
	_nodes[y][x] = node;
	_openList.push(node);
    return node;
}

void CJPS::DeleteNode(int x, int y)
{
	g_NodePool.Free(_nodes[y][x]);
	_nodes[y][x] = nullptr;
}

bool CJPS::CheckObstacle(int x, int y)
{
    if (x < 0 || x >= _obstacles.width)
        return true;
    if (y < 0 || y >= _obstacles.height)
        return true;

    return _obstacles[y][x] == 1;
}

float CJPS::GetManhattanDist(int startX, int startY, int endX, int endY)
{
	int distX = endX - startX;
	int distY = endY - startY;
	if (distX < 0)
		distX = -distX;
	if (distY < 0)
		distY = -distY;
    return (float)(distX + distY);
}

CJPS::CJPS(const uint8_t* map, int width, int height)
	: _openList(width * height)
	, _obstacles(map, width, height)
	, _nodes(nullptr, width, height)
	, _start({ -1, -1 })
	, _end({ -1, -1 })
{
}

CJPS::~CJPS()
{
	ClearNode();
}

bool CJPS::SavePath()
{
	ClearPath();
	BaseNode* node = _nodes.map[_end.y *_nodes.width + _end.x];
	BaseNode* start = _nodes.map[_start.y *_nodes.width + _start.x];
	while (node != start)
	{
		node->index = 0;
		_path.push_front(Coord{ node->x, node->y });
		node = node->parent;
	}

	_path.push_front(Coord{ node->x, node->y });

	return true;
}

void CJPS::ClearPath()
{
	std::list<Coord>::iterator iter;
	for (iter = _path.begin(); iter != _path.end();)
	{
		iter = _path.erase(iter);
	}
}

void CJPS::MakePathPretty()
{
	std::list<Coord>::iterator curr;
	std::list<Coord>::iterator next;
	std::list<Coord>::iterator mid;
	for (curr = _path.begin(); curr != _path.end();)
	{
		next = curr;
		mid = ++next;
		if (mid == _path.end())
		{
			break;
		}

		if (++next == _path.end())
		{
			break;
		}

		if (CheckGridLine(*curr, *next))
		{
			curr++;
		}
		else
		{
			_path.erase(mid);
		}
	}
}

bool CJPS::CheckGridLine(Coord start, Coord end)
{
    int dx = abs(end.x - start.x);
    int dy = abs(end.y - start.y);
    bool inverted;
    int shortest;
    int longest;
    if (dx > dy)
    {
        longest = dx;
        shortest = dy;
        inverted = false;
    }
    else
    {
        longest = dy;
        shortest = dx;
        inverted = true;
    }

    int acc = longest / 2;

    int xStep;
    if (end.x - start.x > 0)
    {
        xStep = 1;
    }
    else
    {
        xStep = -1;
    }

    int yStep;
    if (end.y - start.y > 0)
    {
        yStep = 1;
    }
    else
    {
        yStep = -1;
    }

    int x = start.x;
    int y = start.y;
    int cnt = longest;

    while (cnt > 0)
    {
        acc += shortest;
        if (inverted)
        {
            y += yStep;
        }
        else
        {
			x += xStep;
        }

        if (acc >= longest)
        {
            acc -= longest;
            if (inverted)
            {
                x += xStep;
            }
            else
            {
				y += yStep;
            }
        }

        if (_obstacles[y][x] == 1)
        {
            return true;
        }

        cnt--;
    }

    return false;
}

CJPS::BaseNode* CJPS::MoveLU(int x, int y, float g)
{
	bool foundCorner = false;
	int ny = y - 1;
	int nx = x - 1;
	unsigned char dir = BaseNode::LU | BaseNode::UU | BaseNode::LL;
	g += 1.4f;
	while (1)
	{
		if (CheckObstacle(nx, ny))
			break;

		if (nx == _end.x && ny == _end.y)
		{
			foundCorner = true;
		}

		if (CheckObstacle(nx, ny + 1) && !CheckObstacle(nx - 1, ny + 1))
		{
			dir |= BaseNode::LD;
			foundCorner = true;
		}
		else if (!foundCorner)
		{
			MoveLL(nx, ny, g, false, &foundCorner);
		}

		if (CheckObstacle(nx + 1, ny) && !CheckObstacle(nx + 1, ny - 1))
		{
			dir |= BaseNode::RU;
			foundCorner = true;
		}
		else if (!foundCorner)
		{
			MoveUU(nx, ny, g, false, &foundCorner);
		}

		if (foundCorner)
		{
			BaseNode* node = _nodes[ny][nx];
			if (node != nullptr)
			{
				if (node->type == BaseNode::OPEN)
				{
					if (node->g > g)
					{
						node->g = g;
						node->f = node->h + node->g;
						_openList.increaseKey(node);
					}
					node->dir |= dir;
					return node;
				}
				else
				{
					return nullptr;
				}
			}
			else
			{
				node = CreateNode(nx, ny, g, dir);
				return node;
			}
		}

		ny--;
		nx--;
		g += 1.4f;
	}

	return nullptr;
}

CJPS::BaseNode* CJPS::MoveRU(int x, int y, float g)
{
	bool foundCorner = false;
	int ny = y - 1;
	int nx = x + 1;
	unsigned char dir = BaseNode::RU | BaseNode::RR | BaseNode::UU;
	g += 1.4f;
	while (1)
	{
		if (CheckObstacle(nx, ny))
			break;

		if (nx == _end.x && ny == _end.y)
		{
			foundCorner = true;
		}

		if (CheckObstacle(nx, ny + 1) && !CheckObstacle(nx + 1, ny + 1))
		{
			dir |= BaseNode::RD;
			foundCorner = true;
		}
		else if (!foundCorner)
		{
			MoveRR(nx, ny, g, false, &foundCorner);
		}

		if (CheckObstacle(nx - 1, ny) && !CheckObstacle(nx - 1, ny - 1))
		{
			dir |= BaseNode::LU;
			foundCorner = true;
		}
		else if (!foundCorner)
		{
			MoveUU(nx, ny, g, false, &foundCorner);
		}

		if (foundCorner)
		{
			BaseNode* node = _nodes[ny][nx];
			if (node != nullptr)
			{
				if (node->type == BaseNode::OPEN)
				{
					if (node->g > g)
					{
						node->g = g;
						node->f = node->h + node->g;
						_openList.increaseKey(node);
					}
					node->dir |= dir;
					return node;
				}
				else
				{
					return nullptr;
				}
			}
			else
			{
				node = CreateNode(nx, ny, g, dir);
				return node;
			}
		}

		ny--;
		nx++;
		g += 1.4f;
	}

	return nullptr;

}

CJPS::BaseNode* CJPS::MoveRD(int x, int y, float g)
{
	bool foundCorner = false;
	int ny = y + 1;
	int nx = x + 1;
	unsigned char dir = BaseNode::RD | BaseNode::RR | BaseNode::DD;
	g += 1.4f;
	while (1)
	{
		if (CheckObstacle(nx, ny))
			break;


		if (nx == _end.x && ny == _end.y)
		{
			foundCorner = true;
		}

		if (CheckObstacle(nx, ny - 1) && !CheckObstacle(nx + 1, ny - 1))
		{
			dir |= BaseNode::RU;
			foundCorner = true;
		}
		else if (!foundCorner)
		{
			MoveRR(nx, ny, g, false, &foundCorner);
		}

		if (CheckObstacle(nx - 1, ny) && !CheckObstacle(nx - 1, ny + 1))
		{
			dir |= BaseNode::LD;
			foundCorner = true;
		}
		else if (!foundCorner)
		{
			MoveDD(nx, ny, g, false, &foundCorner);
		}

		if (foundCorner)
		{
			BaseNode* node = _nodes[ny][nx];
			if (node != nullptr)
			{
				if (node->type == BaseNode::OPEN)
				{
					if (node->g > g)
					{
						node->g = g;
						node->f = node->h + node->g;
						_openList.increaseKey(node);
					}
					node->dir |= dir;
					return node;
				}
				else
				{
					return nullptr;
				}
			}
			else
			{
				node = CreateNode(nx, ny, g, dir);
				return node;
			}
		}

		ny++;
		nx++;
		g += 1.4f;
	}

	return nullptr;

}

CJPS::BaseNode* CJPS::MoveLD(int x, int y, float g)
{
	bool foundCorner = false;
	int ny = y + 1;
	int nx = x - 1;
	unsigned char dir = BaseNode::LD | BaseNode::LL | BaseNode::DD;
	g += 1.4f;
	while (1)
	{
		if (CheckObstacle(nx, ny))
			break;


		if (nx == _end.x && ny == _end.y)
		{
			foundCorner = true;
		}

		if (CheckObstacle(nx, ny - 1) && !CheckObstacle(nx - 1, ny - 1))
		{
			dir |= BaseNode::LU;
			foundCorner = true;
		}
		else if (!foundCorner)
		{
			MoveLL(nx, ny, g, false, &foundCorner);
		}

		if (CheckObstacle(nx + 1, ny) && !CheckObstacle(nx + 1, ny + 1))
		{
			dir |= BaseNode::RD;
			foundCorner = true;
		}
		else if (!foundCorner)
		{
			MoveDD(nx, ny, g, false, &foundCorner);
		}

		if (foundCorner)
		{
			BaseNode* node = _nodes[ny][nx];
			if (node != nullptr)
			{
				if (node->type == BaseNode::OPEN)
				{
					if (node->g > g)
					{
						node->g = g;
						node->f = node->h + node->g;
						_openList.increaseKey(node);
					}
					node->dir |= dir;
					return node;
				}
				else
				{
					return nullptr;
				}
			}
			else
			{
				node = CreateNode(nx, ny, g, dir);
				return node;
			}
		}

		ny++;
		nx--;
		g += 1.4f;
	}

	return nullptr;
}

CJPS::BaseNode* CJPS::MoveLL(int x, int y, float g, bool shouldMakeNode, bool* foundCorner)
{
	int nx = x - 1;
	int ny = y;
	g += 1.0f;
	bool hasCorner = false;
	unsigned char dir = BaseNode::LL;
	*foundCorner = false;
	while (1)
	{
		if (CheckObstacle(nx, ny))
			break;

		if (nx == _end.x && ny == _end.y)
		{
			hasCorner = true;
		}

		if (CheckObstacle(nx, ny - 1) && !CheckObstacle(nx - 1, ny - 1))
		{
			dir |= BaseNode::LU;
			hasCorner = true;
		}

		if (CheckObstacle(nx, ny + 1) && !CheckObstacle(nx - 1, ny + 1))
		{
			dir |= BaseNode::LD;
			hasCorner = true;
		}

		if (hasCorner)
		{
			BaseNode* node = _nodes[ny][nx];
			*foundCorner = true;
			if (node != nullptr)
			{
				if (node->type == BaseNode::OPEN)
				{
					if (node->g > g)
					{
						node->g = g;
						node->f = node->h + node->g;
						if (node->type == BaseNode::OPEN)
						{
							_openList.increaseKey(node);
						}
					}
					node->dir |= dir;
					return node;
				}
				else
				{
					return nullptr;
				}
			}
			else
			{
				if (shouldMakeNode)
				{
					node = CreateNode(nx, ny, g, dir);
					return node;
				}
				else
				{
					return nullptr;
				}
			}
		}

		nx--;
		g += 1.0f;
	}

    return nullptr;
}

CJPS::BaseNode* CJPS::MoveUU(int x, int y, float g, bool shouldMakeNode, bool* foundCorner)
{
	int nx = x;
	int ny = y - 1;
	g += 1.0f;
	bool hasCorner = false;
	unsigned char dir = BaseNode::UU;
	while (1)
	{
		if (CheckObstacle(nx, ny))
			break;


		if (nx == _end.x && ny == _end.y)
		{
			hasCorner = true;
		}

		if (CheckObstacle(nx - 1, ny) && !CheckObstacle(nx - 1, ny - 1))
		{
			dir |= BaseNode::LU;
			hasCorner = true;
		}

		if (CheckObstacle(nx + 1, ny) && !CheckObstacle(nx + 1, ny - 1))
		{
			dir |= BaseNode::RU;
			hasCorner = true;
		}

		if (hasCorner)
		{
			BaseNode* node = _nodes[ny][nx];
			*foundCorner = true;
			if (node != nullptr)
			{
				if (node->type == BaseNode::OPEN)
				{
					if (node->g > g)
					{
						node->g = g;
						node->f = node->h + node->g;
						if (node->type == BaseNode::OPEN)
						{
							_openList.increaseKey(node);
						}
					}
					node->dir |= dir;
					return node;
				}
				else
				{
					return nullptr;
				}
			}
			else
			{
				if (shouldMakeNode)
				{
					node = CreateNode(nx, ny, g, dir);
					return node;
				}
				else
				{
					return nullptr;
				}
			}
		}

		ny--;
		g += 1.0f;
	}

    return nullptr;
}

CJPS::BaseNode* CJPS::MoveDD(int x, int y, float g, bool shouldMakeNode, bool* foundCorner)
{
	int nx = x;
	int ny = y + 1;
	g += 1.0f;
	bool hasCorner = false;
	unsigned char dir = BaseNode::DD;
	while (1)
	{
		if (CheckObstacle(nx, ny))
			break;


		if (nx == _end.x && ny == _end.y)
		{
			hasCorner = true;
		}

		if (CheckObstacle(nx - 1, ny) && !CheckObstacle(nx - 1, ny + 1))
		{
			dir |= BaseNode::LD;
			hasCorner = true;
		}

		if (CheckObstacle(nx + 1, ny) && !CheckObstacle(nx + 1, ny + 1))
		{
			dir |= BaseNode::RD;
			hasCorner = true;
		}

		if (hasCorner)
		{
			BaseNode* node = _nodes[ny][nx];
			*foundCorner = true;
			if (node != nullptr)
			{
				if (node->type == BaseNode::OPEN)
				{
					if (node->g > g)
					{
						node->g = g;
						node->f = node->h + node->g;
						if (node->type == BaseNode::OPEN)
						{
							_openList.increaseKey(node);
						}
					}
					node->dir |= dir;
					return node;
				}
				else
				{
					return nullptr;
				}
			}
			else
			{
				if (shouldMakeNode)
				{
					node = CreateNode(nx, ny, g, dir);
					return node;
				}
				else
				{
					return nullptr;
				}
			}
		}

		ny++;
		g += 1.0f;
	}

    return nullptr;
}

CJPS::BaseNode* CJPS::MoveRR(int x, int y, float g, bool shouldMakeNode, bool* foundCorner)
{
	int nx = x + 1;
	int ny = y;
	g += 1.0f;
	bool hasCorner = false;
	unsigned char dir = BaseNode::RR;
	while (1)
	{
		if (CheckObstacle(nx, ny))
			break;

		if (nx == _end.x && ny == _end.y)
		{
			hasCorner = true;
		}

		if (CheckObstacle(nx, ny - 1) && !CheckObstacle(nx + 1, ny - 1))
		{
			dir |= BaseNode::RU;
			hasCorner = true;
		}

		if (CheckObstacle(nx, ny + 1) && !CheckObstacle(nx + 1, ny + 1))
		{
			dir |= BaseNode::RD;
			hasCorner = true;
		}

		if (hasCorner)
		{
			BaseNode* node = _nodes[ny][nx];
			*foundCorner = true;
			if (node != nullptr)
			{
				if (node->type == BaseNode::OPEN)
				{
					if (node->g > g)
					{
						node->g = g;
						node->f = node->h + node->g;
						if (node->type == BaseNode::OPEN)
						{
							_openList.increaseKey(node);
						}
					}
					node->dir |= dir;
					return node;
				}
				else
				{
					return nullptr;
				}
			}
			else
			{
				if (shouldMakeNode)
				{
					node = CreateNode(nx, ny, g, dir);
					return node;
				}
				else
				{
					return nullptr;
				}
			}
		}

		nx++;
		g += 1.0f;
	}

    return nullptr;
}

bool CJPS::JPSFindPath(Coord start, Coord end)
{
	_start = start;
	_end = end;

	BaseNode* startNode = CreateNode(_start.x, _start.y, 0.0f, 0b11111111);
    startNode->f = GetManhattanDist(_start.x, _start.y, _end.x, _end.y);
    startNode->h = startNode->g + startNode->f;

    while (_openList.size())
    {
		BaseNode* node = nullptr;
        _openList.pop(&node);
		_closeList.push_back(node);
		node->type = BaseNode::CLOSE;
        int x = node->x;
        int y = node->y;
		float g = node->g;
		if (x == _end.x && y == _end.y)
		{
			SavePath();
			MakePathPretty();
			ClearNode();
			return true;
		}

        if (node->dir & BaseNode::LL)
        {
			bool foundCorner = false;
            BaseNode* nodeLL = MoveLL(x, y, g, true, &foundCorner);
			if (nodeLL != nullptr)
			{
				nodeLL->parent = node;
			}
        }

        if (node->dir & BaseNode::UU)
        {
			bool foundCorner = false;
			BaseNode* nodeUU = MoveUU(x, y, g, true, &foundCorner);
			if (nodeUU != nullptr)
			{
				nodeUU->parent = node;
			}
        }

        if (node->dir & BaseNode::RR)
        {
			bool foundCorner = false;
			BaseNode* nodeRR = MoveRR(x, y, g, true, &foundCorner);
			if (nodeRR != nullptr)
			{
				nodeRR->parent = node;
			}
        }

        if (node->dir & BaseNode::DD)
        {
			bool foundCorner = false;
			BaseNode* nodeDD = MoveDD(x, y, g, true, &foundCorner);
			if (nodeDD != nullptr)
			{
				nodeDD->parent = node;
			}
        }

        if (node->dir & BaseNode::LU)
        {
			BaseNode* nodeLU = MoveLU(x, y, g);
			if (nodeLU != nullptr)
			{
				nodeLU->parent = node;
			}
        }

        if (node->dir & BaseNode::RU)
        {
			BaseNode* nodeRU = MoveRU(x, y, g);
			if (nodeRU != nullptr)
			{
				nodeRU->parent = node;
			}
        }

        if (node->dir & BaseNode::RD)
        {
			BaseNode* nodeRD = MoveRD(x, y, g);
			if (nodeRD != nullptr)
			{
				nodeRD->parent = node;
			}
        }

        if (node->dir & BaseNode::LD)
        {
			BaseNode* nodeLD = MoveLD(x, y, g);
			if (nodeLD != nullptr)
			{
				nodeLD->parent = node;
			}
        }
    }

	ClearNode();
	return false;
}

void CJPS::ClearNode()
{
	BaseNode* node = nullptr;
	while (_openList.pop(&node))
	{
		DeleteNode(node->x, node->y);
	}

	std::list<BaseNode*>::iterator iter;
	for (iter = _closeList.begin(); iter != _closeList.end();)
	{
		BaseNode* node = *iter;
		iter = _closeList.erase(iter);
		DeleteNode(node->x, node->y);
	}
}
