#pragma once

#include <vector>
#include <random>
#include <cstdint>

template<typename T>
class CWeightedRandom
{
private:
    struct Entry
    {
        T Value;
        uint32_t CumulativeWeight;
    };

public:
    void Reserve(size_t count)
    {
        _entries.reserve(count);
    }

    void Add(const T& value, uint32_t weight)
    {
        if (weight == 0)
            return;

        _totalWeight += weight;

        _entries.push_back({
            value,
            _totalWeight
        });
    }

    const T* Next()
    {
        if (_entries.empty())
            return nullptr;

        std::uniform_int_distribution<uint32_t> dist(1, _totalWeight);
        uint32_t value = dist(_rng);

        for (const Entry& entry : _entries)
        {
            if (value <= entry.CumulativeWeight)
                return &entry.Value;
        }

        return nullptr;
    }

    void Clear()
    {
        _entries.clear();
        _totalWeight = 0;
    }

    bool Empty() const
    {
        return _entries.empty();
    }

    uint32_t TotalWeight() const
    {
        return _totalWeight;
    }

private:
    std::vector<Entry> _entries;
    uint32_t _totalWeight = 0;

    std::mt19937 _rng{ std::random_device{}() };
};
