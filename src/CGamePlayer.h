#pragma once
#include <JNet/CSession.h>
#include "Player.h"
#include "Packet.h"
#include "WeaponType.h"

class Character;
class CChest;
class CSpectator;
struct ResultInfo;

class CGamePlayer
{
public:
    Player* player;
    bool connected;
    bool ready;
    bool weaponSelected;
    bool removed;
    bool isWinner;
    CChest* openedChest;
    CSpectator* spectator;
    WeaponType weapon;
	int16_t rank;
	int32_t score;
	int32_t exp;
	int32_t kill;
    Character* character;
    int accountNo;

    CGamePlayer()
        : player(nullptr)
        , ready(false)
        , weaponSelected(false)
        , weapon(WeaponType::Rifle)
        , openedChest(nullptr)
        , accountNo(-1)
        , connected(false)
        , spectator(nullptr)
        , removed(false)
        , character(nullptr)
        , isWinner(false)
		, score(0)
        , exp(0)
        , kill(0)
        , rank(0)
    {
    }

    void Reset(Player* myPlayer, int number)
    {
		character = nullptr;
		player = myPlayer;
        accountNo = number;
		ready = false;
        removed = false;
		weaponSelected = false;
        connected = false;
        openedChest = nullptr;
        spectator = nullptr;
        isWinner = false;
        score = 0;
        exp = 0;
        kill = 0;
        rank = 0;
		weapon = WeaponType::Rifle;
    }

    FSessionId GetSessionId() 
    { 
        if (!connected)
        {
            return CSession::INVALID_SESSION_ID;
        }
        return player->sessionId;
    }
};
