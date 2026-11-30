#include "GameMath.h"
#include "App.h"
#include "Stage.h"
#include <string>

bool CApp::Initialize(HWND hWnd)
{
    m_hWnd = hWnd;
    if (!m_renderer.Initialize(hWnd))
    {
        return false;
    }

    wchar_t executable[MAX_PATH] = {};
    if (!GetModuleFileNameW(nullptr, executable, MAX_PATH))
    {
        return false;
    }
    std::wstring directory(executable);
    directory.erase(directory.find_last_of(L"\\/") + 1);
    if (!m_stageMap.Load(directory.c_str()))
    {

        return false;
    }
    if (!m_playerBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Player\\normal.png").c_str()) || !m_playerShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Player\\normal_shadow.png").c_str()))
    {

        return false;
    }
    if (!m_weaponSheet.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Weapons\\weapons.png").c_str()))
    {

        return false;
    }
    for (int stage = 0; stage < 8; ++stage)
    {
        wchar_t path[64] = {};
        swprintf_s(path, L"Assets\\Stages\\stage_%02d.png", stage + 1);
        if (!m_stageBackground[stage].Load(m_renderer.GetDevice(), (directory + path).c_str()))
        {

            return false;
        }
    }
    if (!m_basicEnemyLayers.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_14_layers.png").c_str()))
    {

        return false;
    }
    if (!m_enemyDeathBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Effects\\enemy_death_layers.png").c_str()))
    {

        return false;
    }
    if (!m_hudBackground.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\hud.png").c_str()) || !m_hudDigits.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\digits.png").c_str()))
    {

        return false;
    }
    if (!m_playerFlash.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Player\\hit_flash.png").c_str()) || !m_playerDeath.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Player\\death_full.png").c_str()) || !m_gameOver.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\game_over.png").c_str()))
    {

        return false;
    }
    if (!m_curveEnemyBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_01.png").c_str()) || !m_curveEnemyShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_01_shadow.png").c_str()))
    {

        return false;
    }
    if (!m_intro.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\intro.png").c_str()) || !m_title.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\title.png").c_str()) || !m_playStart.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\play_start.png").c_str()) || !m_stageStart.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\stage_start.png").c_str()))
    {

        return false;
    }
    if (!m_mapQuestion.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\question.png").c_str()) || !m_mapScore.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\score.png").c_str()) || !m_mapCollected.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\collected.png").c_str()))
    {

        return false;
    }
    if (!m_swoopEnemyBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_02.png").c_str()) || !m_swoopEnemyShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_02_shadow.png").c_str()) || !m_enemyBulletBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Projectiles\\kind_02_variant_01.png").c_str()))
    {

        return false;
    }
    if (!m_turnEnemyBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_10.png").c_str()) || !m_turnEnemyShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_10_shadow.png").c_str()))
    {

        return false;
    }
    if (!m_slowEnemyBulletBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Projectiles\\kind_03_variant_02.png").c_str()))
    {

        return false;
    }
    if (!m_sideEnemyBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_08.png").c_str()) || !m_sideEnemyShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_08_shadow.png").c_str()) || !m_mapSolid.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\solid.png").c_str()))
    {

        return false;
    }
    if (!m_heavyEnemyLayers.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_09_layers.png").c_str()) || !m_directionBulletBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Projectiles\\kind_01_directions.png").c_str()))
    {

        return false;
    }
    if (!m_firstBossEntry.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_01_entry.png").c_str()) || !m_firstBossRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_01_room.png").c_str()) || !m_firstBossBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_01_body.png").c_str()) || !m_firstBossSprites.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_01_sprites.png").c_str()) || !m_bossBulletBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Projectiles\\kind_08_variant_07.png").c_str()) || !m_bossHud.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\hud_boss.png").c_str()) || !m_eighthBossSprites.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_08_sprites.png").c_str()) || !m_eighthBossEntry.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_08_entry.png").c_str()) || !m_eighthBossRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_08_room.png").c_str()) || !m_eighthBossBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_08_body.png").c_str()) || !m_endingMessage.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\ending_message.png").c_str()) || !m_endingRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\ending_room.png").c_str()) || !m_endingLove.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\ending_love.png").c_str()) || !m_princess.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Player\\princess.png").c_str()) || !m_seventhBossSprites.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_07_sprites.png").c_str()) || !m_seventhBossRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_07_room.png").c_str()) || !m_sixthBossSprites.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_06_sprites.png").c_str()) || !m_sixthBossEntry.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_06_entry.png").c_str()) || !m_sixthBossRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_06_room.png").c_str()) || !m_sixthBossBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_06_body.png").c_str()) || !m_sixthBossTongue.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_06_tongue.png").c_str()) || !m_fifthBossSprites.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_05_sprites.png").c_str()) || !m_fifthBossEntry.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_05_entry.png").c_str()) || !m_fifthBossRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_05_room.png").c_str()) || !m_fifthBossBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_05_body.png").c_str()) || !m_fifthBossLaser.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_05_laser.png").c_str()) || !m_fourthBossSprites.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_04_sprites.png").c_str()) || !m_fourthBossRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_04_room.png").c_str()) || !m_thirdBossSprites.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_03_sprites.png").c_str()) || !m_thirdBossRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_03_room.png").c_str()) || !m_secondBossRoom.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_02_room.png").c_str()) || !m_secondBossSprites.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Bosses\\boss_02_sprites.png").c_str()) || !m_bossDigits.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\digits_boss.png").c_str()))
    {

        return false;
    }
    if (!m_powerCrystalSheet.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Crystals\\power_crystal.png").c_str()) || !m_powerPlayerSheet.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Player\\power.png").c_str()))
    {

        return false;
    }
    if (!m_mapBomb.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\bomb.png").c_str()))
    {
        return false;
    }
    if (!m_mapFreeze.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\freeze.png").c_str()) || !m_timerColon.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\timer_colon.png").c_str()))
    {
        return false;
    }
    if (!m_mapLife.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\life.png").c_str()) || !m_mapExit.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\exit.png").c_str()))
    {
        return false;
    }
    if (!m_ambushEnemyLayers.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_00_layers.png").c_str()))
    {
        return false;
    }
    if (!m_riseEnemyBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_03.png").c_str()) || !m_riseEnemyShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_03_shadow.png").c_str()) || !m_chargeEnemyBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_04.png").c_str()) || !m_chargeEnemyShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_04_shadow.png").c_str()) || !m_aimEnemyBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_11.png").c_str()) || !m_aimEnemyShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_11_shadow.png").c_str()) || !m_orbEnemyBody.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_12.png").c_str()) || !m_orbEnemyShadow.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_12_shadow.png").c_str()) || !m_armoredEnemyLayers.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_07_layers.png").c_str()) || !m_rotatingBullet.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Projectiles\\kind_06_variant_05.png").c_str()) || !m_mapBridge.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Objects\\bridge.png").c_str()) || !m_largeEnemyLayers.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_06_layers.png").c_str()) || !m_ghostEnemyLayers.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_13_layers.png").c_str()) || !m_splitEnemyLayers.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_15_layers.png").c_str()) || !m_maskEnemyLayers.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Enemies\\type_05_layers.png").c_str()) || !m_bulletExit.Load(m_renderer.GetDevice(), (directory + L"Assets\\Sprites\\Projectiles\\bullet_exit.png").c_str()))
    {
        return false;
    }
    if (!m_guideFont.Load(m_renderer.GetDevice(), (directory + L"Assets\\UI\\debug_font.png").c_str()))
    {
        return false;
    }
    EnterIntro();
    return true;
}

void CApp::Update(float dt)
{
    // 창을 움직이다 돌아왔을 때 밀린 시간을 한꺼번에 처리하지 않도록 제한합니다.
    if (dt > 0.25f)
    {
        dt = 0.25f;
    }

    m_accumulator += dt;
    while (m_accumulator >= FIXED_DT)
    {
        ProcessTick();
        m_accumulator -= FIXED_DT;
    }
}

// 시작 화면, 전투, 사망, 다음 스테이지로 넘어가는 처리를 진행합니다.
// 화면에 그릴 값과 실제 움직임을 처리하는 순서는 원작에 맞춰 유지합니다.
void CApp::ProcessTick()
{
    if (m_guideVisible)
    {
        return;
    }
    ++m_clockTick;
    if (m_transitionTicks > 0)
    {
        --m_transitionTicks;
    }
    if (m_deathTransition > 0)
    {
        if (--m_deathTransition == 0)
        {
            --m_lives;
            if (m_lives == 0)
            {
                m_state = STATE_GAME_OVER;
                m_screenTick = 0;
                ClearInput();
            }
            else
            {
                const EnemyWaveData* waves = WAVE_SCRIPTS[m_stage];
                int entry = (int)m_nextWave - 2;
                while (entry >= 0 && waves[entry].wait != 0)
                {
                    --entry;
                }
                unsigned int spriteTurn = m_spriteTurn;
                RestartStage((m_scrollRows / 24) * 24);
                m_spriteTurn = spriteTurn;
                m_nextWave = entry < 0 ? 0 : entry + 1;
            }
        }
        return;
    }
    if (m_state == STATE_INTRO)
    {
        if (m_screenTick++ == 0)
        {
            return;
        }
        if (m_introStep < 14)
        {
            if ((m_clockTick & 1) != 0 && ++m_introStep == 14)
            {
                m_introWait = 256;
            }
        }
        else if (--m_introWait == 0)
        {
            EnterTitle();
        }
        return;
    }
    if (m_state == STATE_TITLE)
    {
        if (++m_screenTick == 256)
        {
            m_state = STATE_DEMO;
            m_demoStarted = false;
        }
        return;
    }
    if (m_state == STATE_DEMO && !m_demoStarted)
    {
        m_stage = m_demoStage;
        m_round = 0;
        m_firstBoss.Clear();
        m_ending.Clear();
        InputState held = m_input;
        held.firePressed = false;
        RestartStage(0);
        m_input = held;
        m_state = STATE_DEMO;
        m_demoStarted = true;
        m_clockOffset = m_clockTick;
        m_restartDelay = 0;
        return;
    }
    if (m_state == STATE_START)
    {
        ++m_screenTick;
        if (m_screenTick == 66)
        {
            m_stage = m_round = 0;
            m_firstBoss.Clear();
            m_ending.Clear();
            m_demoStage = 0;
            m_score = 0;
            m_nextExtraLife = 100000;
            m_lives = 3;
        }
        if (m_screenTick == 67)
        {
            InputState held = m_input;
            held.firePressed = false;
            RestartStage(0);
            m_input = held;
            // 시작 안내가 끝날 때까지 기다린 뒤 플레이를 시작합니다.
            m_restartDelay = 301;
        }
        return;
    }
    if (m_state == STATE_ENDING)
    {
        m_ending.Update(m_clockTick, m_transitionTicks);
        if (m_ending.IsFinished())
        {
            m_firstBoss.SetSatellites(m_eighthBoss.GetSatellites());
            unsigned int spriteTurn = m_spriteTurn;
            --m_lives;
            RestartStage(0);
            m_spriteTurn = spriteTurn;
            m_player.CopyPower(m_endingPower);
            m_restartDelay = 1;
        }
        return;
    }
    if (m_state == STATE_CLEAR)
    {
        if (m_screenTick++ == 0)
        {
            if (m_stage + m_stageAdvance >= 8)
            {
                m_endingStage = GetStageNumber();
                m_endingLives = m_lives;
                m_endingPower = m_player;
                m_ending.Begin(m_player.GetFixedX(), m_player.GetFixedY(), m_player.GetPhase(), m_player.GetDrawFrame(), (m_playerWalls[0] && m_playerWalls[1]) || (m_playerWalls[6] && m_playerWalls[7]));
                m_round += (m_stage + m_stageAdvance) / 8;
                m_stage = (m_stage + m_stageAdvance) % 8;
                ++m_lives;
                m_state = STATE_ENDING;
                return;
            }
            if (m_highestStage < 4 && m_stage + m_stageAdvance >= m_highestStage)
            {
                m_highestStage = m_stage + m_stageAdvance;
            }
            return;
        }
        m_stage += m_stageAdvance;
        CPlayer power = m_player;
        unsigned int spriteTurn = m_spriteTurn;
        RestartStage(0);
        m_spriteTurn = spriteTurn;
        m_player.CopyPower(power);
        m_restartDelay = m_transitionTicks + 1;
        return;
    }
    if (m_state == STATE_READY)
    {
        m_input.firePressed = false;
        if (--m_restartDelay == 0)
        {
            m_state = STATE_PLAY;
            m_clockOffset = m_clockTick;
        }
        return;
    }
    if (m_state == STATE_GAME_OVER)
    {
        if (++m_screenTick == 300)
        {
            EnterIntro();
        }
        return;
    }

    for (int i = 0; i < 7; ++i)
    {
        m_enemyPictures[i] = m_enemyNextPictures[i];
    }
    for (int i = 0; i < 8; ++i)
    {
        m_bulletPictures[i] = m_bulletNextPictures[i];
    }
    const CFirstBoss::Sprite* bossSprites[] = {
        m_firstBoss.GetSprites(), m_secondBoss.GetSprites(), m_thirdBoss.GetSprites(), m_fourthBoss.GetSprites(),
        m_fifthBoss.GetSprites(), m_sixthBoss.GetSprites(), m_seventhBoss.GetSprites(), m_eighthBoss.GetSprites()
    };
    for (int i = 0; i < 22; ++i)
    {
        m_bossPictures[i] = bossSprites[m_stage][i];
    }
    for (int i = 0; i < 2; ++i)
    {
        m_powerPictures[i] = m_powerCrystal.GetSprites()[i];
    }
    m_spriteTurn = m_spriteTurn == 0 ? 11 : m_spriteTurn - 1;
    ++m_tick;
    m_stageClock = (m_stageClock + 1) & 255;
    bool frozen = m_freezeTicks > 0;
    if (frozen)
    {
        m_freezeDisplay = m_freezeTicks - 1;
        if (--m_freezeTicks == 0)
        {
            m_stageClock = m_freezeClock;
        }
    }
    InputState controls = m_input;
    if (m_state == STATE_DEMO)
    {
        const DemoAction& action = GetDemoAction(m_tick);
        if (action.finish)
        {
            m_demoStage = (m_demoStage + 1) % 5;
            EnterIntro();
            return;
        }
        controls.up = action.up;
        controls.down = action.down;
        controls.left = action.left;
        controls.right = action.right;
        controls.fire = action.fire;
        // 자동 시연의 사격 입력은 매번 새로 누른 키로 처리합니다.
        controls.firePressed = controls.fire;
    }
    m_mapScrolled = false;
    if (!frozen && !m_player.IsDead() && m_stageClock % SCROLL_TICKS == 0 && m_scrollRows < LAST_SCROLL_ROW)
    {
        ++m_scrollRows;
        m_mapScrolled = true;
        m_ammoDisplay = -1;
        m_freezeDisplay = -1;
        // 배경이 내려오는 만큼 플레이어 위치도 함께 밀어냅니다.
        if ((m_playerWalls[0] && m_playerWalls[1]) || (m_playerWalls[6] && m_playerWalls[7]))
        {
            m_player.SetPosition(m_player.GetFixedX(), WrapPosition(m_player.GetFixedY() + ToFixedPosition(8)));
        }
        for (MapObject& object : m_mapObjects)
        {
            if (object.active)
            {
                object.y += 8;
            }
        }
    }

    if (m_bossStarted && m_stage == 7 && m_eighthBoss.IsActive())
    {
        int previousState = m_eighthBoss.GetState();
        m_eighthBoss.Update(m_stageClock, m_tick + m_clockOffset, m_player.GetX(), m_player.GetY(), m_arrows, m_enemyBullets, m_player.IsDead(), m_freezeTicks > 0, m_player.GetPowerMode());
        if (m_eighthBoss.GetScore() > 0)
        {
            AddScore(m_eighthBoss.GetScore());
        }
        if (previousState == 6 && m_eighthBoss.GetState() == 7)
        {
            m_transitionTicks = 498;
        }
        if (previousState < 6 && m_eighthBoss.GetState() >= 6)
        {
            for (CEnemyBullet& bullet : m_bulletNextPictures)
            {
                bullet.Kill();
            }
        }
        if (m_eighthBoss.HitPlayer())
        {
            m_player.Kill();
            ClearInput();
        }
    }
    if (m_bossStarted && m_stage == 6 && m_seventhBoss.IsActive())
    {
        int previousState = m_seventhBoss.GetState();
        m_seventhBoss.Update(m_stageClock, m_tick + m_clockOffset, m_player.GetX(), m_player.GetY(), m_arrows, m_enemyBullets, m_player.IsDead(), m_player.GetPowerMode(), m_freezeTicks > 0, m_scrollRows);
        if (m_seventhBoss.GetScore() > 0)
        {
            AddScore(m_seventhBoss.GetScore());
        }
        if (previousState < 4 && m_seventhBoss.GetState() >= 4)
        {
            for (CEnemyBullet& bullet : m_bulletNextPictures)
            {
                bullet.Kill();
            }
        }
        if (m_seventhBoss.HitPlayer())
        {
            m_player.Kill();
            ClearInput();
        }
    }
    if (m_bossStarted && m_stage == 5 && m_sixthBoss.IsActive())
    {
        int previousState = m_sixthBoss.GetState();
        m_sixthBoss.Update(m_stageClock, m_tick + m_clockOffset, m_player.GetX(), m_player.GetY(), m_arrows, m_enemyBullets, m_player.IsDead(), false, m_player.GetPowerMode(), m_tongueContact);
        if (m_sixthBoss.GetScore() > 0)
        {
            AddScore(m_sixthBoss.GetScore());
        }
        if (previousState < 4 && m_sixthBoss.GetState() >= 4)
        {
            for (CEnemyBullet& bullet : m_bulletNextPictures)
            {
                bullet.Kill();
            }
        }
        if (m_sixthBoss.HitPlayer())
        {
            m_player.Kill();
            ClearInput();
        }
    }
    if (m_bossStarted && m_stage == 4 && m_fifthBoss.IsActive())
    {
        int previousState = m_fifthBoss.GetState();
        m_fifthBoss.Update(m_stageClock, m_tick + m_clockOffset, m_player.GetX(), m_player.GetY(), m_arrows, m_enemyBullets);
        if (m_fifthBoss.GetScore() > 0)
        {
            AddScore(m_fifthBoss.GetScore());
        }
        if (previousState < 4 && m_fifthBoss.GetState() >= 4)
        {
            for (CEnemyBullet& bullet : m_bulletNextPictures)
            {
                bullet.Kill();
            }
        }
    }
    if (m_bossStarted && m_stage == 3 && m_fourthBoss.IsActive())
    {
        m_fourthBoss.Update(m_stageClock, m_tick + m_clockOffset, m_player.GetX(), m_player.GetY(), m_arrows, m_player.IsDead(), m_player.GetPowerMode(), m_player.GetShieldCharge());
        if (m_fourthBoss.GetScore() > 0)
        {
            AddScore(m_fourthBoss.GetScore());
        }
        if (m_fourthBoss.GetShieldHits() > 0)
        {
            m_player.DamageShield(m_fourthBoss.GetShieldHits() * 4);
        }
        if (m_fourthBoss.HitPlayer())
        {
            m_player.Kill();
            ClearInput();
        }
    }
    if (m_bossStarted && m_stage == 2 && m_thirdBoss.IsActive())
    {
        int previousState = m_thirdBoss.GetState();
        m_thirdBoss.Update(m_stageClock, m_tick + m_clockOffset, m_player.GetX(), m_player.GetY(), m_arrows, m_enemyBullets);
        if (m_thirdBoss.GetScore() > 0)
        {
            AddScore(m_thirdBoss.GetScore());
        }
        if (previousState < 5 && m_thirdBoss.GetState() >= 5)
        {
            for (CEnemyBullet& bullet : m_bulletNextPictures)
            {
                bullet.Kill();
            }
        }
    }
    if (m_bossStarted && m_stage == 1 && m_secondBoss.IsActive())
    {
        m_secondBoss.Update(m_stageClock, m_tick + m_clockOffset, m_player.GetX(), m_player.GetY(), m_arrows, m_player.IsDead(), m_player.GetPowerMode(), m_player.GetShieldCharge());
        if (m_secondBoss.GetShieldHits() > 0)
        {
            m_player.DamageShield(m_secondBoss.GetShieldHits() * 4);
        }
        if (m_secondBoss.GetScore() > 0)
        {
            AddScore(m_secondBoss.GetScore());
        }
        if (m_secondBoss.HitPlayer())
        {
            m_player.Kill();
            ClearInput();
        }
    }
    if (m_bossStarted && m_stage == 0 && m_firstBoss.IsActive())
    {
        int previousState = m_firstBoss.GetState();
        m_firstBoss.Update(m_stageClock, m_tick + m_clockOffset, m_player.GetX(), m_player.GetY(), m_arrows, m_enemyBullets, m_player.IsDead(), m_freezeTicks > 0, m_player.GetPowerMode());
        if (m_firstBoss.GetScore() > 0)
        {
            AddScore(m_firstBoss.GetScore());
        }
        if (previousState < 4 && m_firstBoss.GetState() >= 4)
        {
            for (CEnemyBullet& bullet : m_bulletNextPictures)
            {
                bullet.Kill();
            }
        }
        if (m_firstBoss.HitPlayer())
        {
            m_player.Kill();
            ClearInput();
        }
    }
    int previousX = m_player.GetFixedX();
    int previousY = m_player.GetFixedY();
    int exitStep = m_player.GetExitStep();
    int powerAmmo = m_player.GetPowerAmmo();
    int powerMode = m_player.GetPowerMode();
    m_player.Update(controls, m_tick + m_clockOffset);
    if (!m_player.IsDead() && !m_player.IsExiting() && powerMode >= 2)
    {
        m_ammoDisplay = m_player.GetPowerMode() < 2 ? 0 : powerAmmo;
    }
    if (m_player.IsExiting())
    {
        m_playerVisible = m_player.IsExitVisible();
        if (exitStep == 0)
        {
            if (m_stage != 7)
            {
                m_transitionTicks = 366;
            }
            for (CArrow& arrow : m_arrows)
            {
                arrow.Clear();
            }
        }
        if (m_player.IsExitFinished())
        {
            m_state = STATE_CLEAR;
            m_screenTick = 0;
        }
        return;
    }
    m_playerVisible = true;
    m_input.firePressed = false;
    if (m_player.IsDeathFinished())
    {
        if (m_state == STATE_DEMO)
        {
            m_demoStage = (m_demoStage + 1) % 5;
            EnterIntro();
            return;
        }
        m_deathTransition = 2;
        return;
    }
    CheckTerrain(controls, previousX, previousY);
    if (m_player.ShouldFire())
    {

        int weapon = m_player.GetWeapon();
        bool fired = false;
        for (int i = 0; i < WEAPON_DATA[weapon].shotLimit; ++i)
        {
            if (m_arrows[i].IsActive())
            {
                continue;
            }
            if (weapon / 2 == 4 && (m_arrows[1].IsActive() && m_arrows[2].IsActive()))
            {
                break;
            }
            m_arrows[i].InitWeapon(m_player.GetX(), m_player.GetY(), weapon);
            if (weapon / 2 == 4)
            {
                m_arrows[1].InitSide(m_arrows[0], 1);
                m_arrows[2].InitSide(m_arrows[0], 2);
            }
            fired = true;
            break;
        }
        // 세 갈래 탄을 쏜 뒤에는 원작처럼 발사 동작을 바로 끝냅니다.
        if (!fired || weapon == WeaponFire || (weapon == WeaponFireUpgraded && ((m_player.GetX() + 22) & 255) >= 6))
        {
            m_player.CancelFire();
        }
    }
    m_player.CaptureDrawState();
    const bool bossFinished[] = {
        m_firstBoss.IsFinished(), m_secondBoss.IsFinished(), m_thirdBoss.IsFinished(), m_fourthBoss.IsFinished(),
        m_fifthBoss.IsFinished(), m_sixthBoss.IsFinished(), m_seventhBoss.IsFinished(), m_eighthBoss.IsFinished()
    };
    if (m_bossStarted && bossFinished[m_stage] && !m_player.IsDead())
    {
        m_player.BeginExit();
        return;
    }
    if (m_stage <= 7 && m_scrollRows == 207 && !m_bossStarted)
    {
        if (m_stage == 7)
        {
            m_eighthBoss.Begin(m_firstBoss);
        }
        else if (m_stage == 6)
        {
            m_seventhBoss.Begin(m_enemies);
        }
        else if (m_stage == 5)
        {
            m_sixthBoss.Begin();
        }
        else if (m_stage == 4)
        {
            m_fifthBoss.Begin();
        }
        else if (m_stage == 3)
        {
            m_fourthBoss.Begin(m_enemyBullets);
        }
        else if (m_stage == 2)
        {
            m_thirdBoss.Begin();
        }
        else if (m_stage == 1)
        {
            m_secondBoss.Begin(m_enemyBullets);
        }
        else
        {
            m_firstBoss.Begin();
        }
        m_bossStarted = true;
        m_bossEntryScrolled = true;
    }
    // 원작처럼 두 번에 한 번씩 적과 화살이 닿았는지 확인합니다.
    if ((m_stageClock & 1) != 0)
    {
        if (!m_bossStarted)
        {
            // 이번 이동 전에 보이던 적의 모습을 따로 저장합니다.
            for (int i = 0; i < 7; ++i)
            {
                m_enemyNextPictures[i] = m_enemies[i];
            }
            UpdateEnemies();
        }
        if ((m_stage != 1 && m_stage != 3) || !m_bossStarted)
        {
            UpdateEnemyBullets();
        }
        m_powerCrystal.Update(m_tick + m_clockOffset, m_scrollRows, m_player.GetX(), m_player.GetY(), m_player.IsDead(), m_bossStarted || m_freezeTicks > 0, m_stage, m_player.GetWeapon());
        if (m_powerCrystal.GetPickup() >= 0 || m_powerCrystal.GetWeaponPickup() >= 0)
        {
            AddScore(m_powerCrystal.GetScore());
            if (m_powerCrystal.GetWeaponPickup() >= 0)
            {
                m_player.ApplyWeapon(m_powerCrystal.GetWeaponPickup());
            }
            else
            {
                m_player.ApplyPower(m_powerCrystal.GetPickup());
            }
        }
    }

    // 화살도 원작처럼 두 번에 한 번씩 움직입니다.
    if ((m_stageClock & 1) == 0)
    {
        if (m_scrollRows < 216)
        {
            UpdateMapObjects(controls);
        }
        for (CArrow& arrow : m_arrows)
        {
            arrow.Update(m_player.GetX(), m_player.GetY());
            if (m_powerCrystal.Hit(arrow))
            {
                arrow.Clear();
            }
        }
    }
    if (m_warpRequested)
    {
        m_warpRequested = false;
        m_transitionTicks = 90;
        m_state = STATE_CLEAR;
        m_screenTick = 0;
    }
}

void CApp::EnterIntro()
{
    m_returningFromGameOver = m_state == STATE_GAME_OVER;
    m_returningFromDemo = m_state == STATE_DEMO;
    m_state = STATE_INTRO;
    m_screenTick = 0;
    m_introStep = 0;
    m_introWait = 0;
    ClearInput();
}

void CApp::EnterTitle()
{
    m_state = STATE_TITLE;
    m_screenTick = 0;
}
