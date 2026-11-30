#include "App.h"
#include <string>

static const int SPAWN_X[] = { 80, 40, 176, 128, 216, 127, 176, 40 };

// 다음 적 무리가 나올 차례인지 확인합니다.
// 기다리는 시간과 앞서 나온 적의 상태를 보고 새 무리를 준비합니다.
void CApp::GenerateWave()
{
    // 매번 새 적을 만들지 않고 원작에서 정한 간격마다 확인합니다.
    const EnemyWaveData* waves = WAVE_SCRIPTS[m_stage];
    unsigned int waveCount = WAVE_COUNTS[m_stage];
    if (m_scrollRows < m_waveStartRow || ((m_tick + m_clockOffset) & 30) != 0)
    {
        return;
    }
    if (m_waveWait > 0)
    {
        --m_waveWait;
        return;
    }
    if (!m_waveMayOverlap)
    {
        for (const WaveGenerator& wave : m_waveGenerators)
        {
            if (wave.active)
            {
                return;
            }
        }
        for (const CEnemy& enemy : m_enemies)
        {
            if (enemy.IsActive())
            {
                return;
            }
        }
    }

    for (WaveGenerator& wave : m_waveGenerators)
    {
        if (wave.active)
        {
            continue;
        }

        wave = {};
        wave.active = true;
        const EnemyWaveData& data = waves[m_nextWave];
        wave.type = data.type;
        wave.shoots = data.shoots;
        wave.active = data.type != EnemyNone;
        wave.remaining = data.count;
        if (m_round > 0 && wave.remaining != 1)
        {
            wave.remaining += 2;
        }
        if (data.formation)
        {
            wave.formation = (int)m_nextFormation;
        }
        // 새 적의 그림을 준비하는 시간을 기다립니다. 화면이 바뀌는 시점에는 조금 더 기다립니다.
        wave.nextTick = m_tick + ((m_stageClock & 63) == 63 ? 4 : 2);
        m_waveWait = data.wait;
        m_waveMayOverlap = data.overlap;
        m_nextWave = (m_nextWave + 1) % waveCount;
        break;
    }
}

// 적을 움직이고 탄을 발사한 뒤 맞거나 죽은 적을 처리합니다.
void CApp::UpdateEnemies()
{
    if (m_scrollRows >= 202)
    {
        for (CEnemyBullet& bullet : m_enemyBullets)
        {
            bullet.Kill();
        }
        // 보스방에 들어가기 전에 남은 적과 탄을 정리합니다. 죽는 그림이 시작되는 시점도 함께 맞춥니다.
        for (CEnemy& enemy : m_enemies)
        {
            if (enemy.IsActive() && !enemy.IsDead())
            {
                enemy.Kill(m_tick - 2);
                AddScore(enemy.GetScore(true));
            }
        }
    }
    if (m_freezeTicks == 0)
    {
        GenerateWave();
        for (WaveGenerator& wave : m_waveGenerators)
        {
            if (m_scrollRows >= 200)
            {
                break;
            }
            if (!wave.active || m_tick < wave.nextTick)
            {
                continue;
            }

            if (wave.burstRemaining == 0)
            {
                if (wave.between > 0)
                {
                    --wave.between;
                    continue;
                }
                if (wave.formation >= 0)
                {
                    wave.burstRemaining = ENEMY_DATA[wave.type].formationSize;
                    continue;
                }
            }
            else
            {
                if (wave.burstWait > 0)
                {
                    --wave.burstWait;
                    continue;
                }
                wave.burstWait = ENEMY_DATA[wave.type].burstWait;
                --wave.burstRemaining;
            }

            for (CEnemy& enemy : m_enemies)
            {
                if (enemy.IsActive())
                {
                    continue;
                }

                int x = SPAWN_X[wave.emitted & 7];
                bool first = wave.formation >= 0 ? m_formationSpawned[wave.formation] == 0 : wave.emitted == 0;
                if (first)
                {
                    wave.x = m_player.GetX() >= 135 ? 80 : 176;
                }
                if (wave.emitted == 0 || wave.formation >= 0)
                {
                    x = wave.x;
                }
                int formation = -1;
                if (wave.formation >= 0)
                {
                    formation = ((wave.formation << 4) | m_formationSpawned[wave.formation]) >> 4;
                    m_formationTarget[wave.formation] = ENEMY_DATA[wave.type].formationSize;
                    if (formation >= 4)
                    {
                        formation = -1;
                    }
                }
                int playerX = m_player.GetX();
                if (wave.type == EnemySwoop && formation >= 0)
                {
                    if (m_formationSpawned[formation] == 0)
                    {
                        m_swoopPlayerX = playerX;
                    }
                    playerX = m_swoopPlayerX;
                }
                enemy.Init(wave.type, x, m_tick, formation, wave.shoots, playerX, formation >= 0 ? m_formationSpawned[formation] & 15 : 0, m_tick + m_clockOffset, m_player.GetY());
                wave.between = ENEMY_DATA[wave.type].spawnWait;
                if (wave.formation >= 0)
                {
                    ++m_formationSpawned[wave.formation];
                }
                if (wave.burstRemaining == 0)
                {
                    ++wave.emitted;
                    --wave.remaining;
                    if (wave.remaining == 0)
                    {
                        wave.active = false;
                        if (wave.formation >= 0)
                        {
                            int next = (wave.formation + 1) & 3;
                            m_nextFormation = next;
                            m_formationSpawned[next] = 0;
                            m_formationTarget[next] = 0;
                            m_formationKills[next] = 0;
                        }
                    }
                }
                break;
            }
        }
    }

    for (CEnemy& enemy : m_enemies)
    {
        bool wasDying = enemy.IsActive() && enemy.IsDead() && !enemy.IsBonus();
        if (m_freezeTicks == 0 && enemy.ShouldShoot(m_tick, m_player.GetX(), m_player.GetY(), (((GetStageNumber() / 10) * 16 + GetStageNumber() % 10) - 1) & 15, m_round > 0))
        {
            int kind = enemy.GetBulletKind();
            int count;
            if (kind == 5)
            {
                count = 4;
            }
            else if (kind == 7)
            {
                count = 6;
            }
            else
            {
                count = 1;
            }
            int available = 0;
            for (const CEnemyBullet& bullet : m_enemyBullets)
            {
                available += !bullet.IsActive();
            }
            if (available >= count)
            {
                int shot = 0;
                for (CEnemyBullet& bullet : m_enemyBullets)
                {
                    if (bullet.IsActive())
                    {
                        continue;
                    }
                    int angleOffset = 0;
                    if (kind == 5)
                    {
                        angleOffset = shot * 16 - 8;
                    }
                    else if (kind == 7)
                    {
                        angleOffset = shot;
                    }
                    bullet.Init(enemy.GetX(), enemy.GetY(), m_player.GetX(), m_player.GetY(), kind, m_round > 0 ? 4 : m_stage, angleOffset);
                    if (++shot == count)
                    {
                        break;
                    }
                }
            }
        }
        if (m_freezeTicks == 0 || enemy.IsDead() || enemy.IsBonus())
        {
            bool shooting = m_arrows[0].IsActive() || m_arrows[1].IsActive() || m_arrows[2].IsActive();
            enemy.Update(m_tick, m_clockOffset, m_player.GetY(), m_player.GetX(), shooting);
        }
        if (enemy.NeedsSplit())
        {
            for (CEnemy& other : m_enemies)
            {
                if (!other.IsActive())
                {
                    enemy.Split(other);
                    break;
                }
            }
        }
        AddScore(enemy.TakeScore());
        if (wasDying && !enemy.IsActive() && !m_player.IsDead() && enemy.GetFormation() >= 0)
        {
            unsigned int& kills = m_formationKills[enemy.GetFormation()];
            ++kills;
            if (kills == m_formationTarget[enemy.GetFormation()])
            {
                AddScore(1000);
                enemy.StartBonus(m_tick);
            }
        }
        CheckArrowHits(enemy);
        CheckPlayerHits(enemy);
    }
}

void CApp::AddScore(unsigned int points)
{
    if (m_state == STATE_DEMO)
    {
        return;
    }
    m_score += points;
    if (m_score > 999999)
    {
        m_score %= 1000000;
        m_highScore = 999999;
        return;
    }
    if (m_score >= m_nextExtraLife)
    {
        if (m_lives < 100)
        {
            ++m_lives;
        }
        m_nextExtraLife += 100000;
    }
    if (m_score > m_highScore)
    {
        m_highScore = m_score;
    }
}

void CApp::CheckArrowHits(CEnemy& enemy)
{
    if (!enemy.CanBeHit(m_freezeTicks > 0) || enemy.GetY() < -6)
    {
        return;
    }
    for (CArrow& arrow : m_arrows)
    {
        if (!arrow.Hits(enemy.GetBoxLeft(), enemy.GetBoxTop(), enemy.GetBoxWidth(), enemy.GetBoxHeight()))
        {
            continue;
        }
        bool killed;
        if ((arrow.IsPiercing() && enemy.GetType() != EnemyMask && enemy.GetType() != EnemyOrb && enemy.GetType() != EnemySplit) || (m_freezeTicks > 0 && (enemy.GetType() == EnemyWait || enemy.GetType() == EnemyMask || enemy.GetType() == EnemyOrb || enemy.GetType() == EnemySplit)))
        {
            if (!arrow.IsPiercing())
            {
                arrow.Deactivate();
            }
            enemy.Kill(m_tick);
            killed = true;
        }
        else
        {
            if (!arrow.IsPiercing())
            {
                arrow.Deactivate();
            }
            killed = enemy.Hit(m_tick);
        }
        if (killed)
        {
            AddScore(enemy.GetScore(m_freezeTicks > 0));
        }
        break;
    }
}

void CApp::CheckPlayerHits(CEnemy& enemy)
{
    if (m_player.IsDead() || m_player.GetPowerMode() == PowerInvisible)
    {
        return;
    }
    int left = m_player.GetX() + 3;
    int top = m_player.GetY() + 3;
    if (!enemy.IsActive() || enemy.IsDead())
    {
        return;
    }
    if (left > enemy.GetBoxLeft() + enemy.GetBoxWidth() || left + 10 < enemy.GetBoxLeft() || top > enemy.GetBoxTop() + enemy.GetBoxHeight() || top + 10 < enemy.GetBoxTop())
    {
        return;
    }
    enemy.Kill(m_tick);
    if (m_player.GetPowerMode() == PowerContact)
    {
        AddScore(enemy.GetScore(m_freezeTicks > 0));
        return;
    }
    m_player.Kill();
    ClearInput();
}

void CApp::UpdateEnemyBullets()
{
    for (int i = 0; i < 8; ++i)
    {
        CEnemyBullet& bullet = m_enemyBullets[i];
        m_bulletNextPictures[i] = bullet;
        if (!bullet.IsActive())
        {
            bullet.Park();
            continue;
        }
        int power = m_player.GetPowerMode();
        if (!m_player.IsDead() && power == PowerShield && bullet.HitsBox(m_player.GetX(), m_player.GetY() - 9, 16, 8))
        {
            bullet.Kill();
            m_player.BlockBullet(bullet.GetKind());
        }
        else if (!m_player.IsDead() && power != PowerInvisible && bullet.Hits(m_player.GetX() + 3, m_player.GetY() + 3))
        {
            bullet.Kill();
            if (power != PowerContact)
            {
                m_player.Kill();
                ClearInput();
            }
        }
        if (!m_player.IsDead() && bullet.IsActive() && bullet.GetKind() == 6 && !bullet.IsDying())
        {
            for (CArrow& arrow : m_arrows)
            {
                if (!arrow.Hits(bullet.GetX(), bullet.GetY(), 10, 10))
                {
                    continue;
                }
                if (!arrow.IsPiercing())
                {
                    arrow.Deactivate();
                }
                bullet.Hit();
                break;
            }
        }
        bullet.Move();
    }
}
