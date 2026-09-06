#pragma once
#include <cstdint>

// GridMap 클래스의 전방 선언 (헤더 의존성 최소화)
// 사용하는 부분에서는 그리드 맵을 포함해야 함
class GridMap;

class ShadowCaster
{
public:
	// GridMap 객체와 시야 지정용 콜백(SetVisibleFunc(int, int))만 받는다
	template <typename SetVisibleFunc>
	void ComputeFOV(const GridMap& gridMap, int cx, int cy, int radius,
		SetVisibleFunc setVisible)
	{
		// 플레이어 자신의 위치는 항상 보임
		setVisible(cx, cy);

		// 8방향 좌표 변환 행렬
		const int multipliers[8][4] = {
			{ 1,  0,  0, -1}, { 0,  1, -1,  0}, { 0,  1,  1,  0}, { 1,  0,  0,  1},
			{-1,  0,  0,  1}, { 0, -1,  1,  0}, { 0, -1, -1,  0}, {-1,  0,  0, -1}
		};

		for (int i = 0; i < 8; i++)
		{
			CastLight(gridMap, cx, cy, 1, 1.0f, 0.0f, radius,
				multipliers[i][0], multipliers[i][1], multipliers[i][2], multipliers[i][3],
				setVisible);
		}
	}

private:
	template <typename SetVisibleFunc>
	void CastLight(const GridMap& gridMap, int cx, int cy, int row, float startSlope, float endSlope, int radius,
		int xx, int xy, int yx, int yy,
		SetVisibleFunc& setVisible)
	{
		if (startSlope < endSlope) return;

		for (int y = row; y <= radius; y++)
		{
			bool prevBlocked = false;

			for (int x = y; x >= 0; x--)
			{
				float leftSlope = (x - 0.5f) / (y + 0.5f);
				float rightSlope = (x + 0.5f) / (y - 0.5f);

				if (rightSlope > startSlope) continue;
				if (leftSlope < endSlope) break;

				int mapX = cx + x * xx + y * xy;
				int mapY = cy + x * yx + y * yy;

				// 원형 시야 체크
				if (x * x + y * y <= radius * radius)
				{
					setVisible(mapX, mapY);
				}

				bool blocked = gridMap.IsBlocked(mapX, mapY);

				if (blocked)
				{
					if (!prevBlocked)
					{
						CastLight(gridMap, cx, cy, y + 1, startSlope, leftSlope, radius, xx, xy, yx, yy, setVisible);
						prevBlocked = true;
					}
				}
				else
				{
					if (prevBlocked)
					{
						startSlope = rightSlope;
						prevBlocked = false;
					}
				}
			}

			if (prevBlocked) break;
		}
	}
};
