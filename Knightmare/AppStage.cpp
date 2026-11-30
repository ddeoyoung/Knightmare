#include "App.h"
#include <string>

// 죽은 뒤 다시 시작할 위치와 그 근처에 있던 물체를 복원합니다.
// 적과 탄을 비우고 플레이어의 무기와 이동 상태도 처음으로 돌립니다.
void CApp::RestartStage(unsigned int scrollRow)
{
    m_scrollRows = scrollRow;
    m_waveStartRow = scrollRow + 3;
    m_tick = scrollRow * SCROLL_TICKS;
    m_stageClock = m_tick & 255;
    m_freezeClock = 0;
    m_freezeTicks = 0;
    m_freezeDisplay = -1;
    m_restartDelay = 120;
    m_deathTransition = 0;
    m_player.Init();
    m_powerCrystal.Init();
    m_ammoDisplay = -1;
    for (CPowerCrystal::Sprite& sprite : m_powerPictures)
    {
        sprite = {};
    }
    for (bool& wall : m_playerWalls)
    {
        wall = false;
    }
    m_playerVisible = false;
    for (CArrow& arrow : m_arrows)
    {
        arrow = CArrow();
    }
    for (CEnemy& enemy : m_enemies)
    {
        enemy.Clear();
    }
    for (CEnemy& enemy : m_enemyPictures)
    {
        enemy.Clear();
    }
    for (CEnemy& enemy : m_enemyNextPictures)
    {
        enemy.Clear();
    }
    for (CEnemyBullet& bullet : m_enemyBullets)
    {
        bullet.Clear();
    }
    for (CEnemyBullet& bullet : m_bulletPictures)
    {
        bullet.Clear();
    }
    for (CEnemyBullet& bullet : m_bulletNextPictures)
    {
        bullet.Clear();
    }
    m_spriteTurn = 0;
    for (WaveGenerator& wave : m_waveGenerators)
    {
        wave = {};
    }
    for (unsigned int& kills : m_formationKills)
    {
        kills = 0;
    }
    for (unsigned int& spawned : m_formationSpawned)
    {
        spawned = 0;
    }
    for (unsigned int& target : m_formationTarget)
    {
        target = 0;
    }
    m_stageAdvance = 1;
    m_warpRequested = false;
    m_nextMapObject = 0;
    while (m_nextMapObject < MAP_COUNTS[m_stage] && MAP_OBJECTS[m_stage][m_nextMapObject].row < scrollRow)
    {
        ++m_nextMapObject;
    }
    for (MapObject& object : m_mapObjects)
    {
        object = {};
    }
    if (scrollRow > 0 && scrollRow < 216)
    {
        int slot = 0;
        for (unsigned int i = 0; i < m_nextMapObject && slot < 8; ++i)
        {
            unsigned int row = MAP_OBJECTS[m_stage][i].row;
            if (row >= scrollRow - 24)
            {
                InitMapObject(m_mapObjects[slot++], i, ((scrollRow - row) * 8) & 255);
            }
        }
    }
    m_bossEntryScrolled = false;
    m_tongueContact = false;
    m_bossStarted = m_stage <= 7 && scrollRow >= 207;
    if (m_stage == 7 && m_bossStarted && m_eighthBoss.IsActive())
    {
        m_eighthBoss.Restart();
    }
    else
    {
        m_eighthBoss.Clear();
        if (m_stage == 7 && m_bossStarted)
        {
            m_eighthBoss.Begin(m_firstBoss);
        }
    }
    if (m_stage == 6 && m_bossStarted && m_seventhBoss.IsActive())
    {
        m_seventhBoss.Restart();
    }
    else
    {
        m_seventhBoss.Clear();
        if (m_stage == 6 && m_bossStarted)
        {
            m_seventhBoss.Begin(m_enemies);
        }
    }
    if (m_stage == 5 && m_bossStarted && m_sixthBoss.IsActive())
    {
        m_sixthBoss.Restart();
    }
    else
    {
        m_sixthBoss.Clear();
        if (m_stage == 5 && m_bossStarted)
        {
            m_sixthBoss.Begin();
        }
    }
    if (m_stage == 4 && m_bossStarted && m_fifthBoss.IsActive())
    {
        m_fifthBoss.Restart();
    }
    else
    {
        m_fifthBoss.Clear();
        if (m_stage == 4 && m_bossStarted)
        {
            m_fifthBoss.Begin();
        }
    }
    if (m_stage == 3 && m_bossStarted && m_fourthBoss.IsActive())
    {
        m_fourthBoss.Restart();
    }
    else
    {
        m_fourthBoss.Clear();
        if (m_stage == 3 && m_bossStarted)
        {
            m_fourthBoss.Begin(m_enemyBullets);
        }
    }
    if (m_stage == 2 && m_bossStarted && m_thirdBoss.IsActive())
    {
        m_thirdBoss.Restart();
    }
    else
    {
        m_thirdBoss.Clear();
        if (m_stage == 2 && m_bossStarted)
        {
            m_thirdBoss.Begin();
        }
    }
    if (m_stage == 1 && m_bossStarted && m_secondBoss.IsActive())
    {
        m_secondBoss.Restart();
    }
    else
    {
        m_secondBoss.Clear();
        if (m_stage == 1 && m_bossStarted)
        {
            m_secondBoss.Begin(m_enemyBullets);
        }
    }
    if (m_stage == 0 && m_bossStarted && m_firstBoss.IsActive())
    {
        m_firstBoss.Restart();
    }
    else
    {
        m_firstBoss.Clear(true);
        if (m_stage == 0 && m_bossStarted)
        {
            m_firstBoss.Begin();
        }
    }
    for (CFirstBoss::Sprite& sprite : m_bossPictures)
    {
        sprite = {};
    }
    m_nextWave = 0;
    m_nextFormation = 0;
    m_waveWait = 0;
    m_waveMayOverlap = false;
    ClearInput();
    m_state = STATE_READY;
}

bool CApp::IsWall(int x, int y) const
{
    if (m_stage == 5 && m_bossStarted)
    {
        int tile = m_sixthBoss.GetTongueTile(x, y);
        if (tile >= 0)
        {
            return (tile >= 67 && tile <= 127) || (tile >= 163 && tile <= 223);
        }
    }
    for (const MapObject& object : m_mapObjects)
    {
        if (!m_mapScrolled && object.active && object.picture == PictureBridge && object.y >= 16)
        {
            int left = (object.x - 9) & ~7, top = (object.y - 16) & ~7;
            if (x >= left && x < left + 32 && y >= top && y < top + 32)
            {
                return false;
            }
        }
        if (m_mapScrolled || (!object.active && object.picture != PictureExit) || object.picture == PictureHidden || object.picture == PictureBridge)
        {
            continue;
        }
        int left = object.x & ~7;
        int top = object.y & ~7;
        if (x >= left && x < left + 16 && y >= top && y < top + 16)
        {
            return object.picture == PictureWall;
        }
    }
    return m_stageMap.IsWall(m_scrollRows, x, y, m_stage);
}

// 벽에 막힌 움직임을 되돌리고 보스에 닿았는지 확인합니다.
// 스크롤 때문에 화면 아래로 밀렸을 때도 사망을 처리합니다.
void CApp::CheckTerrain(const InputState& controls, int previousX, int previousY)
{
    if (m_player.IsDead())
    {
        return;
    }
    int x = m_player.GetX();
    int y = m_player.GetY();
    bool wall[8] = {
        IsWall( x + 4, y + 1), IsWall( x + 11, y + 1),
        IsWall( x + 2, y + 8), IsWall( x + 13, y + 8),
        IsWall( x + 4, y + 14), IsWall( x + 11, y + 14),
        IsWall( x + 4, y - 7), IsWall( x + 11, y - 7)
    };
    for (int i = 0; i < 8; ++i)
    {
        m_playerWalls[i] = wall[i];
    }
    bool stopY = (controls.up && wall[0] && wall[1]) || (controls.down && wall[4] && wall[5]);
    bool stopX = (controls.left && (wall[2] || (wall[0] && wall[4]))) || (controls.right && (wall[3] || (wall[1] && wall[5])));
    int fixedX = m_player.GetFixedX();
    int fixedY = m_player.GetFixedY();
    if (stopX)
    {
        fixedX = previousX;
    }
    if (stopY)
    {
        fixedY = previousY;
    }
    m_player.SetPosition(fixedX, fixedY);
    if (m_stage == 7 && m_bossStarted && m_eighthBoss.TouchesPlayer(m_player.GetX(), m_player.GetY()))
    {
        m_player.Kill();
        ClearInput();
        return;
    }
    if (m_stage == 0 && m_bossStarted && m_firstBoss.TouchesPlayer(m_player.GetX(), m_player.GetY()))
    {
        m_player.Kill();
        ClearInput();
        return;
    }
    if (m_stage == 1 && m_bossStarted && m_secondBoss.TouchesPlayer(m_player.GetX(), m_player.GetY()))
    {
        m_player.Kill();
        ClearInput();
        return;
    }
    m_tongueContact = m_stage == 5 && m_bossStarted && m_sixthBoss.TouchesTongue(m_player.GetX(), m_player.GetY());
    if (m_stage == 6 && m_bossStarted && m_seventhBoss.TouchesPlayer(m_player.GetX(), m_player.GetY()))
    {
        m_player.Kill();
        ClearInput();
        return;
    }
    if (m_stage == 5 && m_bossStarted && m_sixthBoss.TouchesPlayer(m_player.GetX(), m_player.GetY()))
    {
        m_player.Kill();
        ClearInput();
        return;
    }
    if (m_stage == 4 && m_bossStarted && m_fifthBoss.TouchesPlayer(m_player.GetX(), m_player.GetY()))
    {
        m_player.Kill();
        ClearInput();
        return;
    }
    if (m_stage == 3 && m_bossStarted && m_fourthBoss.TouchesPlayer(m_player.GetX(), m_player.GetY()))
    {
        m_player.Kill();
        ClearInput();
        return;
    }
    if (m_stage == 2 && m_bossStarted && m_thirdBoss.TouchesPlayer(m_player.GetX(), m_player.GetY()))
    {
        m_player.Kill();
        ClearInput();
        return;
    }
    // 화면 아래까지 밀리면 더 내려가지 못하게 하고 사망을 처리합니다.
    if (m_player.GetY() >= 160)
    {
        m_player.SetPosition(m_player.GetFixedX(), (ToFixedPosition(159)) | (m_player.GetFixedY() & 255));
        m_player.Kill();
        ClearInput();
    }
}

void CApp::InitMapObject(MapObject& object, unsigned int index, int y)
{
    object = {};
    const MapObjectData& data = MAP_OBJECTS[m_stage][index];
    if (data.requiresProgress && m_highestStage < m_stage + 1)
    {
        return;
    }
    object.active = true;
    object.y = y;
    object.x = data.x;
    object.spawnRow = data.row;
    object.kind = data.kind;
    object.hits = data.hits;
    object.maxHits = data.requiredHits;
    object.passageHeight = data.passageHeight;
    object.passageRight = data.passageRight;
}

// 블록을 쏜 횟수를 세고 열린 보석이나 출구에 닿았는지 확인합니다.
// 숨은 다리와 화면 반대쪽으로 이어지는 통로도 여기서 처리합니다.
void CApp::UpdateMapObjects(const InputState& input)
{
    for (MapObject& object : m_mapObjects)
    {
        if (!object.active)
        {
            if (m_nextMapObject < MAP_COUNTS[m_stage] && MAP_OBJECTS[m_stage][m_nextMapObject].row == m_scrollRows)
            {
                InitMapObject(object, m_nextMapObject++);
            }
            continue;
        }
        if (object.y >= (object.picture == PictureBridge ? 192 : PLAYFIELD_HEIGHT))
        {
            object = {};
            continue;
        }
        if (object.kind == MapPassage)
        {
            int height = object.passageHeight;
            int left = m_player.GetX() + 3, top = m_player.GetY() + 3;
            bool direction = object.passageRight ? input.right : input.left;
            if (direction && left <= object.x + 8 && left + 10 >= object.x && top <= object.y + height && top + 10 >= object.y)
            {
                int x = (-m_player.GetX() - 16) & 255;
                m_player.SetPosition((x << 8) | (m_player.GetFixedX() & 255), m_player.GetFixedY());
            }
            continue;
        }
        if (object.hits >= object.maxHits)
        {
            if (object.kind == MapBridge)
            {
                object.picture = PictureBridge;
                object.collected = true;
                continue;
            }
            if (object.kind == MapExit)
            {
                object.picture = PictureExit;
                int left = m_player.GetX() + 3, top = m_player.GetY() + 3;
                if (!m_player.IsDead() && left <= object.x + 8 && left + 10 >= object.x && top <= object.y + 8 && top + 10 >= object.y)
                {
                    m_stageAdvance = object.spawnRow == 136 || object.spawnRow == 188 || object.spawnRow == 134 || object.spawnRow == 62 ? 2 : 1;
                    m_warpRequested = true;
                    object.active = false;
                }
                continue;
            }
            if (object.kind == MapSolid)
            {
                object.picture = PictureWall;
                object.collected = true;
                continue;
            }
            object.picture = object.collected ? 3 : 2;
            int left = m_player.GetX() + 3;
            int top = m_player.GetY() + 3;
            if (!object.collected && !m_player.IsDead() && left <= object.x + 8 && left + 10 >= object.x && top <= object.y + 8 && top + 10 >= object.y)
            {
                object.collected = true;
                if (object.kind == MapLife)
                {
                    if (m_lives < 100)
                    {
                        ++m_lives;
                    }
                }
                else if (object.kind == MapBomb)
                {
                    for (CEnemy& enemy : m_enemies)
                    {
                        if (!enemy.IsActive() || enemy.IsDead())
                        {
                            continue;
                        }
                        enemy.Kill(m_tick);
                        AddScore(enemy.GetScore(true));
                    }
                    for (CEnemyBullet& bullet : m_enemyBullets)
                    {
                        bullet.Kill();
                    }
                }
                else if (object.kind == MapFreeze)
                {
                    m_freezeTicks = 601;
                    m_freezeClock = m_stageClock;
                    for (CEnemyBullet& bullet : m_enemyBullets)
                    {
                        bullet.Kill();
                    }
                }
                else
                {
                    AddScore(500);
                }
            }
            continue;
        }
        // 이번에는 맞기 전 그림을 유지하고, 바뀐 모습은 다음 처리부터 보여줍니다.
        object.picture = object.hits > 0 ? 1 : 0;
        for (CArrow& arrow : m_arrows)
        {
            if (!arrow.Hits(object.x, object.y, 8, 8))
            {
                continue;
            }
            arrow.Deactivate();
            ++object.hits;
            break;
        }
    }
}
