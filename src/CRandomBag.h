#pragma once

#include <vector>
#include <random>
#include <algorithm>

class CRandomBag
{
public:
    void Initialize(int count)
    {
        _indices.resize(count);

        for (int i = 0; i < count; ++i)
            _indices[i] = i;

        Shuffle();
    }

    int Next()
    {
        if (_cursor == _indices.size())
            Shuffle();

        return _indices[_cursor++];
    }

    int Count()
    {
        return _indices.size();
    }

private:
    void Shuffle()
    {
        _cursor = 0;

        for (int i = static_cast<int>(_indices.size()) - 1; i > 0; --i)
        {
            std::uniform_int_distribution<int> dist(0, i);
            int j = dist(_rng);

            std::swap(_indices[i], _indices[j]);
        }
    }

private:
    std::vector<int> _indices;
    size_t _cursor = 0;
    std::mt19937 _rng{ std::random_device{}() };
};
