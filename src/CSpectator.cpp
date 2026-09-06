#include "pch.h"
#include "CSpectator.h"
#include "CEntityManager.h"
#include "CGameContent.h"
#include "Character.h"
#include "Proxy.h"

CSpectator::CSpectator()
{
	_target = nullptr;
	_player = nullptr;
	_pos = {};
}

CSpectator::~CSpectator()
{

}

void CSpectator::Initialize(const Vector2& target, CGamePlayer* player)
{
	_pos = target;
	_target = nullptr;
	_player = player;
}

void CSpectator::SpawnTo(int tick, CGamePlayer* player)
{
}

void CSpectator::DespawnTo(int tick, CGamePlayer* player)
{
}

void CSpectator::SpawnToSector(int tick)
{
}

void CSpectator::DespawnToSector(int tick)
{
}

void CSpectator::OnSpawn(int tick)
{
	_player->spectator = this;
	ChangeTargetFirst();
}

void CSpectator::OnDespawn(int tick)
{
	_player->spectator = nullptr;
}

Vector2 CSpectator::GetPosition()
{
	return _pos;
}

CGamePlayer* CSpectator::GetGamePlayer()
{
	return _player;
}

void CSpectator::Tick(int tick, float dt, CollisionManager* collision)
{
	if (_target != nullptr)
	{
		_pos = _target->GetPosition();
	}

	MoveSector(_pos.x, _pos.y);
}

void CSpectator::Release()
{
	if (_target != nullptr)
	{
		ChangeTargetToNull();
	}
}

void CSpectator::ChangeTarget(Character* entity)
{
	_target = entity;
	_target->AddSpectator(this);
	// ½ºÆù ÈÄ·Î ½ÃÁ¡À» ´ÊÃã
	_game->GetProxy()->S_NtfSpectateUser(_player->GetSessionId(), _game->GetCurrentTick(), _target->_id);
}

void CSpectator::ChangeTargetToNull()
{
	_target->RemoveSpectator(this);
	_target = nullptr;
}

void CSpectator::ChangeTargetToNext()
{
	if (_target != nullptr)
	{ 
		Character* nextTarget = (Character*)_game->GetEntityMng()->FindNext(EEntityType::Player, _target->_id);
		ChangeTargetToNull();
		if (nextTarget)
		{
			ChangeTarget(nextTarget);
		}
	}
	else
	{
		ChangeTargetFirst();
	}
}

void CSpectator::ChangeTargetToPrev()
{
	if (_target != nullptr)
	{
		Character* nextTarget = (Character*)_game->GetEntityMng()->FindPrev(EEntityType::Player, _target->_id);
		ChangeTargetToNull();
		if (nextTarget)
		{
			ChangeTarget(nextTarget);
		}
	}
	else
	{
		ChangeTargetFirst();
	}
}

void CSpectator::ChangeTargetFirst()
{
	if (_target != nullptr)
	{
		ChangeTargetToNull();
	}

	Character* nextTarget = (Character*)_game->GetEntityMng()->FindFirst(EEntityType::Player);
	if (nextTarget)
	{
		ChangeTarget(nextTarget);
	}
}



