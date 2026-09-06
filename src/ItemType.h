#pragma once

enum class EItemType : uint32_t
{
    ExpPack = 0,
    HealPack,
    AmmoP,
    AmmoH,
    Grenade,
    //...
    Max,
    None
};

struct FItemData
{
    EItemType type;
    int capacity;
    bool isPickable;
    bool isInventoryable;
    bool manuallyUsable;
    uint32_t weight;
};

struct FItemInfo
{
    EItemType itemId;
    uint32_t quantity;
};

