#pragma once
#include "CommonDefs.h"

#include "Renderer.h"
#include "Texture.h"
#include "Stage.h"
#include "StageData.h"
#include "Ending.h"
#include "Player.h"
#include "Arrow.h"
#include "Enemy.h"
#include "EnemyBullet.h"
#include "PowerCrystal.h"

#include "Boss1.h"
#include "Boss2.h"
#include "Boss3.h"
#include "Boss4.h"
#include "Boss5.h"
#include "Boss6.h"
#include "Boss7.h"
#include "Boss8.h"

class CApp
{
public:
    bool Initialize(HWND hWnd);
    void Update(float dt);
    void Render();

    void OnKeyDown(WPARAM key);
    void OnKeyUp(WPARAM key);
    void ClearInput();

private:
    // 진행 간격과 맵 범위입니다.
    static constexpr float FIXED_DT = 1.0f / 60.0f;
    static constexpr unsigned int SCROLL_TICKS = 64;
    static constexpr unsigned int LAST_SCROLL_ROW = 216;
    static constexpr int START_MAP_ROW = 220;
    static constexpr int PLAYFIELD_HEIGHT = 22 * TILE_SIZE;

    struct MapObject
    {
        bool active = false;
        bool collected = false;
        int x = 0, y = 0;
        int hits = 0;
        int maxHits = 6;
        int kind = 1;
        int picture = PictureHidden;
        int spawnRow = 0;
        int passageHeight = 0;
        bool passageRight = false;
    };

    struct WaveGenerator
    {
        bool active = false;
        EnemyType type = EnemyNone;
        bool shoots = false;
        int remaining = 0;
        int emitted = 0;
        int between = 0;
        int burstWait = 0;
        int burstRemaining = 0;
        int formation = -1;
        int x = 0;
        unsigned int nextTick = 0;
    };

    // 게임 진행
    void ProcessTick();
    void EnterIntro();
    void EnterTitle();
    void RestartStage(unsigned int scrollRow);

    unsigned int GetStageNumber() const
    {
        return (m_round * 8 + m_stage + 1) % 100;
    }

    // 전투
    void GenerateWave();
    void UpdateEnemies();
    void UpdateEnemyBullets();
    void CheckArrowHits(CEnemy& enemy);
    void CheckPlayerHits(CEnemy& enemy);
    void AddScore(unsigned int points);

    // 지형 및 물체
    void InitMapObject(MapObject& object, unsigned int index, int y = 0);
    void UpdateMapObjects(const InputState& input = {});
    bool IsWall(int x, int y) const;
    void CheckTerrain(const InputState& controls, int previousX, int previousY);

    // 렌더링
    void DrawTitle();
    void DrawMapObjects();
    void DrawEnemies();
    void DrawFirstBossSprites();
    void DrawSpriteBoss(CTexture& sheet);
    void ReserveSprite(int y, bool allowed[16]);
    void DrawSpriteRows(CTexture& image, int x, int y, int px, int py, const bool allowed[16]);
    void DrawHud();
    void DrawHudNumber(unsigned int value, int rightColumn, int columns, int y = 23 * TILE_SIZE);
    void DrawEnding();

    void StartStageForTest(unsigned int stage, bool bossRoom);
    void DrawKeyGuide();
    void DrawGuideText(const char* text, int x, int y);

    CStageMap m_stageMap;

    HWND m_hWnd = nullptr;
    CRenderer m_renderer;

    bool m_guideVisible = false;
    CTexture m_guideFont;

    // 배경 및 전환 화면
    CTexture m_stageBackground[8];
    CTexture m_endingMessage, m_endingRoom, m_endingLove, m_princess;
    CTexture m_hudBackground;
    CTexture m_hudDigits;
    CTexture m_gameOver;
    CTexture m_intro;
    CTexture m_title;
    CTexture m_playStart;
    CTexture m_stageStart;
    CTexture m_timerColon;

    // 진행 상태, 점수, 시간
    unsigned int m_stage = 0, m_round = 0;
    unsigned int m_demoStage = 0;
    int m_ammoDisplay = -1;
    unsigned int m_nextExtraLife = 100000;
    unsigned int m_highestStage = 0, m_stageAdvance = 1;
    bool m_warpRequested = false;
    unsigned int m_transitionTicks = 0, m_deathTransition = 0;
    eGameState m_state = STATE_INTRO;
    unsigned int m_screenTick = 0;
    unsigned int m_introStep = 0;
    unsigned int m_introWait = 0;
    unsigned int m_clockTick = 0;
    unsigned int m_clockOffset = 30;
    bool m_returningFromGameOver = false;
    bool m_returningFromDemo = false;
    bool m_demoStarted = false;
    unsigned int m_score = 0;
    unsigned int m_highScore = 0;
    unsigned int m_lives = 3;
    unsigned int m_scrollRows = 0;
    bool m_mapScrolled = false;
    unsigned int m_restartDelay = 0;
    unsigned int m_tick = 0;
    unsigned int m_stageClock = 0, m_freezeClock = 0;
    int m_freezeTicks = 0, m_freezeDisplay = -1;
    float m_accumulator = 0;

    // 플레이어, 크리스탈
    CTexture m_playerBody;
    CTexture m_playerShadow;
    CTexture m_playerFlash;
    CTexture m_playerDeath;
    CTexture m_weaponSheet;
    CTexture m_powerCrystalSheet;
    CTexture m_powerPlayerSheet;

    //  몬스터
    CTexture m_enemyDeathBody;
    CTexture m_basicEnemyLayers;
    CTexture m_curveEnemyBody;
    CTexture m_curveEnemyShadow;
    CTexture m_swoopEnemyBody;
    CTexture m_swoopEnemyShadow;
    CTexture m_heavyEnemyLayers;
    CTexture m_riseEnemyBody, m_riseEnemyShadow;
    CTexture m_chargeEnemyBody, m_chargeEnemyShadow;
    CTexture m_aimEnemyBody, m_aimEnemyShadow;
    CTexture m_orbEnemyBody, m_orbEnemyShadow;
    CTexture m_ambushEnemyLayers, m_maskEnemyLayers, m_largeEnemyLayers, m_splitEnemyLayers, m_ghostEnemyLayers;
    CTexture m_armoredEnemyLayers, m_rotatingBullet, m_bulletExit;
    CTexture m_directionBulletBody;
    CTexture m_sideEnemyBody;
    CTexture m_sideEnemyShadow;
    CTexture m_turnEnemyBody;
    CTexture m_turnEnemyShadow;
    CTexture m_enemyBulletBody;
    CTexture m_slowEnemyBulletBody;

    // 보스
    CTexture m_firstBossEntry;
    CTexture m_firstBossRoom;
    CTexture m_firstBossBody;
    CTexture m_firstBossSprites;
    CTexture m_bossBulletBody;
    CTexture m_bossHud;
    CTexture m_bossDigits;
    CTexture m_eighthBossSprites, m_eighthBossEntry, m_eighthBossRoom, m_eighthBossBody;
    CTexture m_seventhBossSprites, m_seventhBossRoom;
    CTexture m_sixthBossSprites, m_sixthBossEntry, m_sixthBossRoom, m_sixthBossBody, m_sixthBossTongue;
    CTexture m_fifthBossSprites, m_fifthBossEntry, m_fifthBossRoom, m_fifthBossBody, m_fifthBossLaser;
    CTexture m_fourthBossSprites, m_fourthBossRoom;
    CTexture m_thirdBossSprites, m_thirdBossRoom;
    CTexture m_secondBossSprites, m_secondBossRoom;

    // 적 렌더링 순서
    CPowerCrystal m_powerCrystal;
    CPowerCrystal::Sprite m_powerPictures[2];
    unsigned int m_waveStartRow = 3;
    int m_swoopPlayerX = 120;
    CArrow m_arrows[3];
    CEnemy m_enemies[7];
    CEnemyBullet m_enemyBullets[8];
    CEnemyBullet m_bulletPictures[8];
    CEnemyBullet m_bulletNextPictures[8];
    CEnemy m_enemyPictures[7];
    CEnemy m_enemyNextPictures[7];
    unsigned int m_spriteTurn = 0;
    unsigned int m_spriteRows[SCREEN_HEIGHT] = {};
    WaveGenerator m_waveGenerators[2];
    unsigned int m_formationKills[4] = {};
    unsigned int m_formationSpawned[4] = {};
    unsigned int m_formationTarget[4] = {};
    unsigned int m_nextWave = 0;
    unsigned int m_nextFormation = 0;
    unsigned int m_waveWait = 0;
    bool m_waveMayOverlap = false;

    // 보스 전투
    CFirstBoss m_firstBoss;
    CSecondBoss m_secondBoss;
    CThirdBoss m_thirdBoss;
    CFourthBoss m_fourthBoss;
    CFifthBoss m_fifthBoss;
    CSixthBoss m_sixthBoss;
    CSeventhBoss m_seventhBoss;
    CEighthBoss m_eighthBoss;
    bool m_tongueContact = false;
    CFirstBoss::Sprite m_bossPictures[22];
    bool m_bossStarted = false;
    bool m_bossEntryScrolled = false;

    // 엔딩
    CEnding m_ending;
    CPlayer m_endingPower;
    unsigned int m_endingStage = 8, m_endingLives = 3;

    // 맵 오브젝트 텍스처
    CTexture m_mapSolid;
    CTexture m_mapQuestion;
    CTexture m_mapScore;
    CTexture m_mapBomb;
    CTexture m_mapLife, m_mapExit, m_mapBridge;
    CTexture m_mapCollected;
    CTexture m_mapFreeze;

    // 플레이어
    // 키입력
    CPlayer m_player;
    bool m_playerWalls[8] = {};
    InputState m_input;
    bool m_playerVisible = false;

    // 맵 오브젝트
    MapObject m_mapObjects[8];
    unsigned int m_nextMapObject = 0;
};
