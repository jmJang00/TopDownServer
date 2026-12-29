// Character.h
#pragma once

#include <JNet/CSession.h>
#include <unordered_set>
#include "CEntity.h"
#include "TickHistory.h"
#include "Packet.h"
#include "CollisionManager.h"
#include "CGamePlayer.h"
#include "ItemType.h"

class CGameContent;
class CollisionManager;
class CTickScheduler;
class CEntityManager;
class Player;
class Proxy;
class CGamePlayer;
class CAIBrain;
class CJPS;
class CChest;
class CSectorManager;
class CSpawnManager;
class CSpectator;

struct CharacterInput
{
    Vector2 moveTarget;
    float targetAngle;
    uint8_t flags;
};

struct FForce
{
    Vector2 velocity;
    float damping;
    int32_t remainTick;
};

struct CharacterState
{
    Vector2 pos;
    Vector2 target;

    float currentAngle;
    float targetAngle;

    bool shoot;
    FForce force;
};

class Character : public CEntity
{
public:
	enum CharacterInputFlags
	{
		CHARACTER_INPUT_MOVE = 1 << 0,
		CHARACTER_INPUT_ROTATE = 1 << 1,
		CHARACTER_INPUT_PROJECTILE = 1 << 2,
		CHARACTER_INPUT_HITSCAN = 1 << 3,
		CHARACTER_INPUT_HITSCAN_HIT = 1 << 4,
	};

    static constexpr int HISTORY_SIZE = 64;

    // AI가 새로 겨눌 각도가 이미 도는 목표 각도와 이보다 적게 차이 나면 회전 입력을 넣지 않는다(도).
    // 공격 거리 20에서 1도는 약 0.35라 피격 반경보다 작다.
    static constexpr float AI_ROTATE_MIN_ANGLE = 1.f;

public:

    Character();
    ~Character();

	virtual void Tick(int tick, float dt, CollisionManager* collision) override;
    virtual void Release() override;
	virtual void OnDespawn(int tick) override;
	virtual void OnSpawn(int tick) override;

    bool ValidateInputTick(int& inputTick, int serverTick, bool correctTick);

    bool AddMoveInput(int currentTick, int tick, const Vector2& target);
    bool AddRotateInput(int currentTick, int tick, float angle);
    bool AddProjectileInput(int currentTick, int tick);
    bool AddHitscanInput(int currentTick, int tick, const Vector2& start, const Vector2& end);
    bool AddHitscanHitInput(int currentTick, int tick, Character* targetCharacter);

    // 컨텐츠 함수
    int GetDamage();
    bool TakeDamage(int damage, CGamePlayer* player);
    int Reload(int tick);
    bool PickUpItem(int tick, const FItemData* item, int quantity);
    void UseItem(int tick, FItemInfo info);
    void UseItem(int tick, const FItemData* item, int quantity);
    bool UseInventoryItem(int tick, int inventoryTick, int cursor);
    bool DropInventoryItem(int tick, int inventoryTick, int cursor);
    bool UseInventoryItem(int tick, int inventoryTick, FItemInfo info);

private:
    void OnKill(int tick, CGamePlayer* player);

public:
    int GetReservedInputs(const CharacterInput** outInputPtr, const int** outTickPtr);

    void Setup(
        CTickScheduler* scheduler,
        CollisionManager* collision,
        CEntityManager* entity,
        CSectorManager* sector,
		CSpawnManager* spawn,
        Proxy* proxy,
        GridMap* map,
        CJPS* pathFinder);

	void Initialize(
		const Vector2& pos,
		CGamePlayer* player,
        WeaponType weapon);

    Vector2 ComputeProjectileSpawnPos(const Vector2& currPos, const Vector2& dir) const;

public:
    // 시스템 기능
    void AddSpectator(CSpectator* spectator);
    void RemoveSpectator(CSpectator* spectator);

    void SpawnTo(int tick, CGamePlayer* player) override;
    void DespawnTo(int tick, CGamePlayer* player) override;
    void SpawnToSector(int tick) override;
    void DespawnToSector(int tick) override;

public:
    // Get 함수
    unsigned short GetWeapon() { return (unsigned short)_weapon; }
    unsigned short GetHP() { return _hp; }
    Vector2 GetPosition() override;
    bool CanFire(int tick);
    float GetRotation();
    const CharacterState& GetState() const;
    void PredictState(int predictTick, CharacterState& state);
    bool GetState(int tick, CharacterState& state) const;
    bool PredictOrGetState(int tick, CharacterState& state);
    FSessionId GetSessionId();
    int GetAccountId();
    float GetRange() { return _maxRange; }
    bool IsBot();
    FSessionId* GetSessionPtr();
    int GetSessionSize();
    CGamePlayer* GetGamePlayer();
    CollisionObject* GetCollider();
    float GetRadius() { return _radius; }
    CChest* GetChest() { return _chest; }

public:
    void ActivateBrain(int tick);
    void DeactivateBrain();
    void AddForce(const Vector2& direction, float magnitude, float damping, int32_t durationTick);

private:

    void ProcessInput(int tick, const CharacterInput& input, CharacterState& state);
    void TickRotation(float dt, bool simulate, CharacterState& state);
    void TickMovement(float dt, CollisionManager* collision, bool simulate, CharacterState& state);
    void TickShoot(int tick);

public:
    // AI 전용 호출 함수
    void AIMovementInput(int tick, Vector2 target);
    void AIRotateInput(int tick, float angle);
    void AIAttackInput(int tick, Character* ch, float threshold);

private:

    static CTlsMemoryPool<Character> _pool;

private:

    CharacterState _state;
    CGamePlayer* _player;
    CChest* _chest;
    CAIBrain* _brain;
    bool _brainActive;
    std::vector<FSessionId> _sessionIds;
    std::unordered_set<CSpectator*> _spectators;
    TickHistory<CharacterState, CharacterInput, HISTORY_SIZE>* _history;

    CSpawnManager* _spawn;
    CSectorManager* _sector;
    CollisionManager* _collision;
    CTickScheduler* _scheduler;
    CEntityManager* _entity;
    Proxy* _proxy;

    CollisionObject _collider;

    int _shields;
    int _remainingAmmo;
    int _weaponDamage;
    WeaponType _weapon;
    unsigned short _hp;
    unsigned short _maxHp;
    int _lastFireTick;
    float _moveSpeed;
    float _rotateSpeed;
    float _stopThreshold;
    float _bulletSpeed;
    float _maxRange;
    Vector2 _spawnOffset;
    float _radius;
    float _hitRadius;
    int _fireDelayTick;
};