#include "GameMath.h"
#include "Enemy.h"
#include "EnemyBullet.h"
#include "StageData.h"

// 공격을 받는 범위, 처치 점수

int CEnemy::GetBoxLeft() const
{
    return GetX() + ENEMY_DATA[m_type].hitLeft;
}

int CEnemy::GetBoxTop() const
{
    return GetY() + ENEMY_DATA[m_type].hitTop;
}

int CEnemy::GetBoxWidth() const
{
    return ENEMY_DATA[m_type].hitWidth;
}

int CEnemy::GetBoxHeight() const
{
    return ENEMY_DATA[m_type].hitHeight;
}

int CEnemy::GetScore(bool special) const
{
    return special ? ENEMY_DATA[m_type].specialScore : ENEMY_DATA[m_type].score;
}

bool CEnemy::CanBeHit(bool frozen) const
{
    if (!m_bActive || IsDead())
    {
        return false;
    }

    switch (m_type)
    {
    case EnemyWait:
        return frozen || (m_movePhase >= 3 && m_movePhase < 5);
    case EnemyMask:
        return m_movePhase < 4;
    case EnemyOrb:
        return frozen || m_movePhase < 3;
    case EnemySplit:
        return frozen || m_movePhase == 2 || m_movePhase == 5;
    default:
        return true;
    }
}

int CEnemy::GetBulletKind() const
{

    return m_type >= 0 && m_type < 16 ? ENEMY_DATA[m_type].bulletKind : 2;
}

// 처음 나타날 위치와 움직임.
void CEnemy::Init(int type, int x, unsigned int tick, int formation, bool canShoot, int playerX, int member, unsigned int clock, int playerY)
{
    m_bActive = true;
    m_split = false;
    m_type = type;
    m_x = x * 256 + (m_x & 255);
    m_y = 240 * 256 + (m_y & 255);
    m_vx = 0;
    m_vy = 128;
    if (type == EnemyCurve)
    {
        static const int COLUMNS[] = {40, 80, 127, 128, 176, 216};
        static const int DRIFT[] = {0, 5, -6, 6, -5, -1};
        for (int i = 0; i < 6; ++i)
        {
            if (x == COLUMNS[i])
            {
                m_vx = DRIFT[i] * 256;
            }
        }
        m_vy = 304;
    }
    if (type == EnemySwoop)
    {
        x = playerX >= 128 ? 16 : 240;
        m_x = x * 256 + (m_x & 255);
        m_vx = playerX >= 128 ? 896 : -896;
        m_vy = 512;
        m_targetX = playerX >= 128 ? 32 : 224;
    }
    m_movePhase = 2;
    m_targetPart = m_lap = m_side = m_flashPart = m_hitScore = 0;
    if (type == EnemyWait)
    {
        m_vx = x < 128 ? 512 : -512;
        m_vy = 1536;
    }
    if (type == EnemySide)
    {
        m_y = SetScreenPosition(m_y, 136);
        m_x = SetScreenPosition(m_x, x < 128 ? 16 : 240);
        m_vx = x < 128 ? 768 : -768;
        m_vy = -64;
        m_targetX = 128;
        m_targetY = 48;
    }
    if (type == EnemyTurn)
    {
        m_vy = 592;
    }
    if (type == EnemyCross)
    {
        m_x = SetScreenPosition(m_x, x < 128 ? 32 : 224);
        m_vy = 768;
        m_targetX = m_targetY = 0;
    }
    if (type == EnemyHeavy)
    {
        m_vy = 160;
    }
    if (type == EnemyHide || type == EnemySplit)
    {
        m_y = SetScreenPosition(m_y, 1);
        CEnemyBullet::AimVelocity(GetX(), 1, playerX, playerY, m_vx, m_vy);
    }
    if (type == EnemyMask)
    {
        m_side = x >= 128;
        m_x = SetScreenPosition(m_x, m_side ? 224 : 32);
        m_vy = 0;
    }
    if (type == EnemyRush)
    {
        static const int TARGET[] = {176, 144, 112, 80};
        m_y = SetScreenPosition(m_y, 1);
        CEnemyBullet::AimVelocity(GetX(), 1, playerX, TARGET[(clock >> 2) & 3] - 8, m_vx, m_vy);
        m_vx *= 5;
        m_vy *= 8;
    }
    if (type == EnemyOrb)
    {
        m_y = SetScreenPosition(m_y, 16);
        m_x = SetScreenPosition(m_x, x < 128 ? 16 : 240);
        m_vx = x < 128 ? 256 : -256;
        m_vy = 128;
        m_targetY = 16;
    }
    if (type == EnemyLoop)
    {
        bool fromLeft = x >= 128;
        m_x = (fromLeft ? 16 : 240) * 256 + (m_x & 255);
        m_y = 16 * 256 + (m_y & 255);
        m_vx = fromLeft ? 1408 : -1408;
        m_vy = 512;
        m_targetX = fromLeft ? 80 : 176;
        m_targetY = 80;
        m_movePhase = 2;
    }
    if (type == EnemyZigzag)
    {
        bool fromRight = x >= 128;
        m_x = SetScreenPosition(m_x, fromRight ? 232 : 24);
        m_targetX = fromRight ? 232 : 24;
        m_vx = fromRight ? -1536 : 1536;
        m_vy = 304;
        m_movePhase = fromRight ? 2 : 3;
    }
    if (type == EnemyStop)
    {
        m_vy = 256;
        m_movePhase = 2;
        m_wait = 0;
    }
    if (type == EnemyHide)
    {
        m_side = 1;
    }
    m_health = ENEMY_DATA[type].health;
    m_member = member;
    m_canShoot = canShoot;
    m_fireCount = 0;
    m_frame = 5;
    m_formation = formation;
    m_spawnTick = tick;
    m_deathStep = m_bonusStep = 0;
    m_hitTick = 0;
    m_bonusTick = 0;
    m_drawTick = tick;
}

int CEnemy::GetY() const
{
    int y = ToScreenPosition(m_y);
    return y >= 232 ? y - 256 : y;
}

void CEnemy::Update(unsigned int tick, unsigned int clockOffset, int playerY, int playerX, bool playerShooting)
{
    m_split = false;
    if (!m_bActive)
    {
        return;
    }
    m_drawTick = tick;
    if (IsBonus())
    {
        if (++m_bonusStep >= 8)
        {
            m_bActive = false;
        }
        return;
    }
    if (IsDead())
    {
        if (++m_deathStep >= 18)
        {
            m_bActive = false;
        }
        return;
    }
    if (tick == m_spawnTick)
    {
        return;
    }

    if (m_type == EnemySplit && m_movePhase == 3)
    {
        m_vx = -1792;
        m_vy = 0;
        m_health = 1;
        m_fireCount = 0;
        m_frame = 0;
        m_wait = 4;
        m_movePhase = 4;
        m_split = true;
        return;
    }
    if (m_type == EnemyWait && (m_movePhase == 3 || m_movePhase == 4))
    {
        m_frame = 6 + (((tick + clockOffset) & 8) != 0);
        if (--m_wait == 0)
        {
            if (m_movePhase == 3)
            {
                m_wait = 8;
            }
            else
            {
                m_vy = -1536;
                m_frame = 5;
            }
            ++m_movePhase;
        }
        return;
    }
    if (m_type == EnemyMask)
    {
        if (m_movePhase == 2)
        {
            static const int VX[2][4] = {{384, 512, 640, 768}, {-384, -512, -640, -768}};
            static const int VY[] = {96, 144, 192, 256};
            int lap = m_lap < 4 ? m_lap : 3;
            m_vx = VX[m_side][lap];
            m_vy = VY[lap];
            m_movePhase = 3;
            return;
        }
        if (m_movePhase == 4)
        {
            m_hitScore += 100;
            m_frame = 7;
            m_flashPart = 2;
            m_wait = 6;
            m_movePhase = 5;
            return;
        }
        if (m_movePhase >= 5)
        {
            if (--m_wait != 0)
            {
                return;
            }
            if (m_movePhase == 5)
            {
                ++m_frame;
                m_wait = 6;
                if (--m_flashPart == 0)
                {
                    m_movePhase = 6;
                    m_wait = 32;
                }
            }
            else if (m_movePhase == 6)
            {
                m_frame = 9;
                m_flashPart = 2;
                m_wait = 6;
                m_movePhase = 7;
            }
            else
            {
                --m_frame;
                m_wait = 6;
                if (--m_flashPart == 0)
                {
                    if (m_lap < 4)
                    {
                        ++m_lap;
                    }
                    m_movePhase = 2;
                }
            }
            return;
        }
    }
    if (m_type == EnemyOrb && m_movePhase == 3)
    {
        CEnemyBullet::AimVelocity(GetX(), ToScreenPosition(m_y), playerX, playerY, m_vx, m_vy);
        m_vx *= 5;
        m_vy *= 8;
        m_movePhase = 4;
        return;
    }
    if ((m_type == EnemySide && m_movePhase == 3) || (m_type == EnemyCross && m_movePhase >= 3 && m_movePhase <= 5) || (m_type == EnemyOrb && m_movePhase == 2))
    {
        int pull = ((ToScreenPosition(m_y)) - m_targetY) & 255;
        if (pull >= 128)
        {
            pull -= 256;
        }
        m_vy -= (m_type == EnemySide || m_type == EnemyCross) ? pull >> 1 : pull;
    }

    if (m_type == EnemyCurve || m_type == EnemySwoop || m_type == EnemyZigzag || m_type == EnemyLoop || (m_type == EnemySide && m_movePhase == 3) || (m_type == EnemyCross && m_movePhase >= 3 && m_movePhase <= 5))
    {
        int pull = (GetX() - (m_type == EnemyCurve ? 128 : m_targetX)) & 255;
        if (pull >= 128)
        {
            pull -= 256;
        }
        if (m_type == EnemySwoop || m_type == EnemySide || m_type == EnemyCross)
        {
            pull >>= 1;
        }
        m_vx -= pull;
    }
    if (m_type == EnemyLoop && m_movePhase == 3)
    {
        int pull = (GetY() - m_targetY) & 255;
        if (pull >= 128)
        {
            pull -= 256;
        }
        m_vy -= pull;
    }
    m_frame = 5 + (m_type == EnemyZigzag ? (short)m_vx < 0 : ((tick + clockOffset) & 8) != 0);
    if (m_type == EnemyWait || m_type == EnemyRush)
    {
        m_frame = 5;
    }
    if (m_type == EnemySplit && m_movePhase >= 4)
    {
        m_frame += 2;
    }
    m_y = WrapPosition(m_y + m_vy);
    int y = ToScreenPosition(m_y);
    if (y >= 168 && y < 232)
    {
        m_bActive = false;
        return;
    }
    m_x = WrapPosition(m_x + m_vx);
    if (GetX() < 8 || GetX() >= 248)
    {
        m_bActive = false;
        return;
    }
    if (m_type == EnemyWait && m_movePhase == 2 && y >= 8 && y < 192 && ((playerY - y) & 255) < 80)
    {
        m_wait = 32;
        m_movePhase = 3;
    }
    if (m_type == EnemySide && m_movePhase == 2 && GetX() >= 124 && GetX() <= 132)
    {
        m_vy = 0;
        m_movePhase = 3;
    }
    if (m_type == EnemyTurn && m_movePhase == 2 && y >= 8 && y < 192 && ((playerY - y) & 255) < 80)
    {
        m_vx = playerX >= GetX() ? 639 : -639;
        m_movePhase = 3;
    }
    if (m_type == EnemyCross)
    {
        if (m_movePhase == 2 && y >= 80 && y < 224)
        {
            m_targetY = 80;
            m_targetX = GetX() < 128 ? 112 : 144;
            m_movePhase = 3;
        }
        else if (m_movePhase == 3 && y < 79)
        {
            m_targetX = 128;
            m_vx = 0;
            m_movePhase = 4;
        }
        else if (m_movePhase == 4 && y >= 80)
        {
            m_targetX = GetX() < 128 ? 144 : 112;
            m_vx = 0;
            m_movePhase = 5;
        }
        else if (m_movePhase == 5 && y < 79)
        {
            m_vx = 0;
            m_movePhase = 6;
        }
    }
    if (m_type == EnemyMask && ((!m_side && GetX() >= 224) || (m_side && GetX() < 33)))
    {
        m_side ^= 1;
        m_movePhase = 2;
    }
    if (m_type == EnemyOrb && m_movePhase == 2)
    {
        m_targetPart += 32;
        m_targetY = (m_targetY + (m_targetPart >> 8)) & 255;
        m_targetPart &= 255;
        if (y < 96)
        {
            if (GetX() < 24)
            {
                m_vx = 256;
            }
            else if (GetX() >= 232)
            {
                m_vx = -256;
            }
        }
    }
    if (m_type == EnemyStop)
    {
        if (m_movePhase == 2 && y < 192 && ((playerY - y) & 255) < 64)
        {
            m_vx = GetX() >= 128 ? -288 : 288;
            m_vy = 0;
            m_wait = 48;
            m_movePhase = 3;
        }
        else if (m_movePhase == 3 && ((m_wait = (m_wait - 1) & 255) == 0))
        {
            m_vx = 0;
            m_vy = 384;
        }
    }
    if (m_type == EnemyZigzag)
    {
        if (m_movePhase == 2 && GetX() >= 233)
        {
            m_vx = 1536;
            m_x = SetScreenPosition(m_x, 24);
            m_targetX = 24;
            m_movePhase = 3;
        }
        else if (m_movePhase == 3 && GetX() < 23)
        {
            m_vx = -1536;
            m_x = SetScreenPosition(m_x, 232);
            m_targetX = 232;
            m_movePhase = 2;
        }
    }
    if (m_type == EnemyLoop)
    {
        if (m_movePhase == 2 && y >= 56)
        {
            m_targetY = 104;
            m_targetX = 128;
            m_vy = 256;
            m_vx = GetX() >= 128 ? 1152 : -1152;
            m_movePhase = 3;
        }
        else if (m_movePhase == 3 && y < 56)
        {
            m_targetX = GetX() >= 128 ? 80 : 176;
            m_targetY = 80;
            m_vy = -512;
            m_vx = GetX() >= 128 ? -1248 : 1248;
            m_movePhase = 4;
        }
    }
    if (m_type == EnemyHide)
    {
        if (m_movePhase == 2)
        {
            if (m_side == 0)
            {
                m_frame = 0;
            }
            int visible = playerShooting ? 0 : 1;
            if (m_side != visible)
            {
                m_side = visible;
                m_wait = 8;
                m_movePhase = 3;
            }
        }
        else
        {
            if (m_wait & 1)
            {
                m_frame = 0;
            }
            if (--m_wait == 0)
            {
                m_movePhase = 2;
            }
        }
    }

    if (m_type == EnemySplit && m_movePhase == 4)
    {
        int x = GetX();
        if (x < 24 || x >= 232)
        {
            m_x = SetScreenPosition(m_x, x < 24 ? 24 : 231);
        }
        if (--m_wait == 0)
        {
            CEnemyBullet::AimVelocity(GetX(), ToScreenPosition(m_y), playerX, playerY, m_vx, m_vy);
            m_vx *= 2;
            m_vy *= 2;
            m_movePhase = 5;
        }
    }
}

void CEnemy::Kill(unsigned int tick)
{
    if (m_bActive && !IsDead())
    {
        m_hitTick = tick;
    }
}

bool CEnemy::Hit(unsigned int tick)
{
    if (!m_bActive || IsDead())
    {
        return false;
    }
    if (!CanBeHit())
    {
        return false;
    }
    if (m_type == EnemySplit && m_movePhase == 2)
    {
        m_movePhase = 3;
        return false;
    }
    if (m_type == EnemyOrb)
    {
        m_movePhase = 3;
        return false;
    }
    if (--m_health > 0)
    {
        if (m_type == EnemyMask)
        {
            m_movePhase = 4;
        }
        return false;
    }
    Kill(tick);
    return true;
}

void CEnemy::StartBonus(unsigned int tick)
{
    m_bActive = true;
    m_bonusTick = tick;
    m_bonusStep = 0;
}

bool CEnemy::ShouldShoot(unsigned int tick, int playerX, int playerY, unsigned int stage, bool hard)
{
    if (!m_bActive || IsDead() || tick == m_spawnTick || (ToScreenPosition(m_y)) >= 192)
    {
        return false;
    }
    if (m_type < 0 || m_type >= 16 || m_type == EnemyOrb)
    {
        return false;
    }
    if (m_type == EnemySplit && m_movePhase == 3)
    {
        return false;
    }
    if (m_type == EnemyMask && m_movePhase != 3)
    {
        return false;
    }
    if (m_type == EnemyWait)
    {
        if (m_movePhase != 3 || m_wait != 1)
        {
            return false;
        }
        if (stage < 4 && !hard && !m_canShoot)
        {
            return false;
        }
        int dx = ((playerX + 8) & 255) - GetX();
        int dy = ((playerY + 8) & 255) - GetY();
        return (dx >= 24 || dx <= -24) && (dy >= 24 || dy <= -24);
    }
    if (stage < 3 && m_fireCount == 255)
    {
        return false;
    }
    m_fireCount = (m_fireCount + 1) & 255;
    static const int FIRE_COUNT[] = {3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 5, 4};
    static const int FIRE_TICKS[16][5] = {
        {16, 80, 144, 0, 0},
        {16, 80, 144, 0, 0},
        {16, 40, 72, 0, 0},
        {48, 8, 80, 0, 0},
        {11, 40, 72, 0, 0},
        {16, 96, 176, 0, 0},
        {80, 160, 240, 0, 0},
        {24, 112, 192, 0, 0},
        {16, 56, 144, 0, 0},
        {24, 96, 168, 0, 0},
        {32, 80, 128, 0, 0},
        {2, 12, 23, 0, 0},
        {16, 80, 144, 0, 0},
        {16, 80, 144, 0, 0},
        {16, 48, 80, 112, 144},
        {16, 48, 80, 112, 0},
    };
    int count = FIRE_COUNT[m_type] - (stage < 3 ? 1 : 0);
    bool fire = false;
    for (int i = 0; i < count; ++i)
    {
        fire = fire || m_fireCount == FIRE_TICKS[m_type][i];
    }
    if (!fire || (stage < 4 && !hard && !m_canShoot))
    {
        return false;
    }
    if (stage < 4 && !hard && m_formation >= 0 && (m_member & 1) != 0)
    {
        return false;
    }
    int dx = ((playerX + 8) & 255) - GetX();
    int dy = ((playerY + 8) & 255) - GetY();
    return (dx >= 24 || dx <= -24) && (dy >= 24 || dy <= -24);
}

void CEnemy::Split(CEnemy& other)
{
    m_split = false;
    other = *this;
    other.m_vx = 1792;
}
