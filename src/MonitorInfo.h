#pragma once
#include <algorithm>
#include <climits>
#include <cstdint>
#include <map>
#include <mutex>

inline const wchar_t* gMonitorTypeName[]
{
    // System
    L"KernalUsage",
    L"UserUsage",
    L"WorkingSetMb",
    L"PrivateMb",

    // Server
    L"SessionCount",
    L"RoomCount",

    // Network
    L"SendTps",
    L"RecvTps",
    L"SendKbps",
    L"RecvKbps",
    L"AcceptTps",
    L"DisconnectTps",
};

enum class EMonitorType : uint8_t
{
    // System
    KCpuUsage,
    UCpuUsage,
    WorkingSet,
    PrivateBytes,

    // Server
    SessionCount,
    RoomCount,

    // Network
    SendTps,
    RecvTps,
    SendBytesPerSec,
    RecvBytesPerSec,
    AcceptCount,
    DisconnectCount,

    Count
};

struct FMonitorRecord
{
    EMonitorType _type = EMonitorType::Count;

    double _avg = 0.0;

    int _min = INT_MAX;
    int _max = INT_MIN;

    uint64_t _cnt = 0;
};

class CMonitorInfo
{
public:
    void Add(EMonitorType type)
    {
        std::lock_guard<std::mutex> lock(_lock);

        auto [iter, inserted] = _records.try_emplace(type);

        if (!inserted)
        {
            return;
        }

        iter->second._type = type;
    }

    bool Remove(EMonitorType type)
    {
        std::lock_guard<std::mutex> lock(_lock);

        return _records.erase(type) != 0;
    }

    bool Update(EMonitorType type, int val)
    {
        std::lock_guard<std::mutex> lock(_lock);

        auto iter = _records.find(type);

        if (iter == _records.end())
        {
            return false;
        }

        FMonitorRecord& record = iter->second;

        ++record._cnt;

        record._avg +=
            (static_cast<double>(val) - record._avg)
            / static_cast<double>(record._cnt);

        record._max = std::max(record._max, val);
        record._min = std::min(record._min, val);

        return true;
    }

    bool Extract(EMonitorType type, FMonitorRecord& outRecord)
    {
        std::lock_guard<std::mutex> lock(_lock);

        auto iter = _records.find(type);

        if (iter == _records.end())
        {
            return false;
        }

        FMonitorRecord& record = iter->second;

        outRecord = record;

        if (record._cnt == 0)
        {
            outRecord._avg = 0.0;
            outRecord._min = 0;
            outRecord._max = 0;
        }

        record._cnt = 0;
        record._avg = 0.0;
        record._min = INT_MAX;
        record._max = INT_MIN;

        return true;
    }

    void Clear()
    {
        std::lock_guard<std::mutex> lock(_lock);

        _records.clear();
    }

private:
    std::mutex _lock;
    std::map<EMonitorType, FMonitorRecord> _records;
};
