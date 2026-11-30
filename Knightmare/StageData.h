#pragma once

enum EnemyType
{
    EnemyWait, // 잠시 멈췄다가 되돌아가는 적입니다.
    EnemyCurve, // 중앙으로 모이며 내려오는 적입니다.
    EnemySwoop, // 반대편에서 안쪽으로 파고드는 적입니다.
    EnemySide, // 옆에서 들어와 맴도는 적입니다.
    EnemyTurn, // 플레이어 쪽으로 방향을 꺾는 적입니다.
    EnemyCross, // 중앙에서 방향을 바꾸는 적입니다.
    EnemyHeavy, // 느리지만 여러 번 맞혀야 하는 적입니다.
    EnemyMask, // 맞으면 모습을 바꾸는 적입니다.
    EnemyZigzag, // 좌우를 크게 가로지르는 적입니다.
    EnemyStop, // 멈춰서 옆으로 이동하는 적입니다.
    EnemyLoop, // 큰 곡선을 그리는 적입니다.
    EnemyRush, // 빠르게 달려드는 적입니다.
    EnemyOrb, // 맞으면 돌진하는 적입니다.
    EnemyHide, // 사격에 반응해 모습을 바꾸는 적입니다.
    EnemySmall, // 약한 직진형 적입니다.
    EnemySplit, // 맞으면 둘로 갈라지는 적입니다.
    EnemyNone // 적을 만들지 않고 기다리는 항목입니다.
};

enum MapObjectType
{
    MapLife,
    MapScore,
    MapBomb,
    MapFreeze,
    MapSolid,
    MapExit,
    MapBridge,
    MapPassage,
};

struct EnemyWaveData
{
    EnemyType type;
    int count;
    int wait;
    bool formation;
    bool overlap;
    bool shoots;
};

struct MapObjectData
{
    MapObjectType kind;
    unsigned int row;
    int x;
    int hits;
    int requiredHits;
    bool requiresProgress;
    int passageHeight;
    bool passageRight;
};

extern const EnemyWaveData* const WAVE_SCRIPTS[8];
extern const unsigned int WAVE_COUNTS[8];
extern const MapObjectData MAP_OBJECTS[8][52];
extern const unsigned int MAP_COUNTS[8];

struct DemoAction
{
    int duration;
    bool up;
    bool down;
    bool left;
    bool right;
    bool fire;
    bool finish;
};

const DemoAction& GetDemoAction(unsigned int tick);

struct EnemyData
{
    int hitTop;
    int hitLeft;
    int hitHeight;
    int hitWidth;
    int score;
    int specialScore;
    int bulletKind;
    int health;
    int formationSize;
    int burstWait;
    int spawnWait;
};

extern const EnemyData ENEMY_DATA[16];

struct WeaponData
{
    int spawnOffset;
    int hitWidth;
    int hitHeight;
    int bossWidth;
    int bossDamage;
    int shotLimit;
    bool piercing;
};

extern const WeaponData WEAPON_DATA[12];

enum WeaponType
{
    WeaponArrow,
    WeaponArrowAlternate,
    WeaponTwin,
    WeaponTwinUpgraded,
    WeaponSword,
    WeaponSwordUpgraded,
    WeaponBoomerang,
    WeaponBoomerangUpgraded,
    WeaponFire,
    WeaponFireUpgraded,
    WeaponFireArrow,
    WeaponFireArrowUpgraded,
};

enum PowerMode
{
    PowerNone,
    PowerShield,
    PowerInvisible,
    PowerContact,
};

enum MapPicture
{
    PictureHidden,
    PictureQuestion,
    PictureReward,
    PictureCollected,
    PictureWall,
    PictureExit,
    PictureBridge,
};

enum CrystalType
{
    CrystalWeapon,
    CrystalPower
};

struct CrystalSpawnData
{
    unsigned int row;
    CrystalType type;
};

extern const CrystalSpawnData CRYSTAL_SPAWNS[9];
extern const CrystalSpawnData LATE_CRYSTAL_SPAWNS[13];
