#include "GameMath.h"
#include "Boss1.h"

static int SignedByte(int value)
{
    value &= 255;
    return value >= 128 ? value - 256 : value;
}

void CFirstBoss::Clear(bool keepSatellites)
{
    Satellite satellites[3];
    for (int i = 0; i < 3; ++i)
    {
        satellites[i] = m_satellites[i];
    }
    *this = CFirstBoss();
    if (keepSatellites)
    {
        SetSatellites(satellites);
    }
}

void CFirstBoss::SetSatellites(const Satellite satellites[3])
{
    for (int i = 0; i < 3; ++i)
    {
        m_satellites[i] = satellites[i];
        m_satellites[i].state = 0;
    }
}

void CFirstBoss::Init()
{
    Clear(true);
    m_state = Entering;
    m_timer = 3600;
    m_y = 216;
    m_x = 112 * 256;
}

void CFirstBoss::Restart()
{
    m_satSide = 0;
    m_bodyVisible = false;
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
    for (Satellite& satellite : m_satellites)
    {
        satellite.state = 0;
    }
}

void CFirstBoss::ChooseTarget(int playerX)
{
    int player = playerX & 252;
    int center = ((ToScreenPosition(m_x)) & 252) + 12;
    if (player == center)
    {
        m_vx = 0;
    }
    else if (player > center)
    {
        m_vx = 256;
    }
    else
    {
        m_vx = -256;
    }
    m_target = player;
}

void CFirstBoss::StartDefeat(CEnemyBullet bullets[8])
{
    m_state = Flashing;
    m_deathEntry = 4;
    m_timer = 64;
    m_defeated = m_damage >= 20;
    if (m_defeated)
    {
        m_score += 10000;
    }
    for (int i = 0; i < 8; ++i)
    {
        bullets[i].Kill();
    }
}

// 보스와 함께 나오는 작은 적
// 달려드는 동작과 공격을 받는 처리 포함
void CFirstBoss::UpdateSatellites(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], bool playerDead, bool frozen, int power)
{
    if ((tick & 1) != 0)
    {
        return;
    }
    // 작은 적마다 등장하는 시간
    static const int SPAWN[] = {58, 255, 170};
    for (int i = 0; i < 3; ++i)
    {
        Satellite& s = m_satellites[i];
        s.clock = (s.clock + 1) & 255;
        bool born = false;
        if (s.clock == SPAWN[i] && s.state == 0)
        {
            ++m_satSide;
            bool right = (m_satSide & 1) != 0;
            s.state = 2;
            s.x = SetScreenPosition(s.x, right ? 240 : 16);
            s.y = SetScreenPosition(s.y, 16);
            s.vx = right ? -256 : 256;
            s.vy = 128;
            s.targetY = 16;
            s.targetPart = 0;
            s.frame = 28;
            s.count = 0;
            s.health = 1;
            born = true;
        }
        if (s.state && !born)
        {
            if (s.state >= 5)
            {
                int phase = s.state - 5;
                s.frame = phase + 1 + ((clock & 2) != 0);
                if (s.frame == 4)
                {
                    s.frame = 0;
                }
                s.count = (s.count - 1) & 255;
                if (s.count == 0)
                {
                    if (s.state == 7)
                    {
                        s.state = 0;
                        s.y = SetScreenPosition(s.y, 224);
                    }
                    else
                    {
                        ++s.state;
                        s.count = 6;
                    }
                }
            }
            else if (s.state == 3)
            {
                int vx, vy;
                CEnemyBullet::AimVelocity(ToScreenPosition(s.x), ToScreenPosition(s.y), playerX, playerY, vx, vy);
                s.vx = vx * 5;
                s.vy = vy * 8;
                s.state = 4;
            }
            else
            {
                bool wave = s.state == 2;
                if (wave)
                {
                    s.vy = (short)(s.vy - SignedByte((ToScreenPosition(s.y)) - s.targetY));
                }
                s.frame = 28 + ((clock & 8) != 0);
                s.y = WrapPosition(s.y + s.vy);
                int y = ToScreenPosition(s.y);
                if (y >= 168 && y < 232)
                {
                    s.state = 0;
                    s.y = SetScreenPosition(s.y, 224);
                }
                else
                {
                    s.x = WrapPosition(s.x + s.vx);
                    int x = ToScreenPosition(s.x);
                    if (x < 8 || x >= 248)
                    {
                        s.state = 0;
                        s.y = SetScreenPosition(s.y, 224);
                    }
                }
                if (wave)
                {
                    s.targetPart += 32;
                    s.targetY = (s.targetY + (s.targetPart >> 8)) & 255;
                    s.targetPart &= 255;
                    if ((ToScreenPosition(s.y)) < 96)
                    {
                        if ((ToScreenPosition(s.x)) < 24)
                        {
                            s.vx = 256;
                        }
                        else if ((ToScreenPosition(s.x)) >= 232)
                        {
                            s.vx = -256;
                        }
                    }
                }
            }
        }
        if (s.state && s.state < 5)
        {
            for (int a = 0; a < 3; ++a)
            {
                CArrow& arrow = arrows[a];
                if ((s.state < 3 || frozen) && arrow.Hits((ToScreenPosition(s.x)) - 6, (ToScreenPosition(s.y)) - 6, 12, 12))
                {
                    if (!arrow.IsPiercing())
                    {
                        arrow.Deactivate();
                    }
                    if (frozen)
                    {
                        s.health = 0;
                        s.state = 5;
                        s.count = 6;
                        m_score += 200;
                    }
                    else
                    {
                        s.state = 3;
                    }
                }
            }
            int x = ToScreenPosition(s.x), y = ToScreenPosition(s.y);
            if (!playerDead && power != 2 && x - 6 <= playerX + 13 && x + 6 >= playerX + 3 && y - 6 <= playerY + 13 && y + 6 >= playerY + 3)
            {
                if (power != 3)
                {
                    m_playerHit = true;
                    playerDead = true;
                }
                s.state = 5;
                s.count = 6;
            }
        }
        int group = 6 - i;
        int frame = s.frame == 28 ? 28 : 29;
        int satelliteY = s.state ? ToScreenPosition(s.y) : 202;
        m_sprites[group * 2] = {(ToScreenPosition(s.x)) - 8,
            (satelliteY - 8) & 255, 192 + (frame == 28 ? 0 : 4), 15};
        m_sprites[group * 2 + 1] = {(ToScreenPosition(s.x)) - 8,
            (satelliteY + 9) & 255, 200, 1};
    }
}

void CFirstBoss::MakePieces(int kind)
{
    static const int OFFSET[5][2] = {{0, 0}, {8, -16}, {18, 16}, {26, 20}, {31, -6}};
    for (int i = 0; i < 10; ++i)
    {
        int pair = i / 2;
        bool front = (i & 1) == 0;
        int dx;
        if (front)
        {
            if (kind == 0)
            {
                dx = 4;
            }
            else if (kind == 1)
            {
                dx = 2;
            }
            else
            {
                dx = 0;
            }
        }
        else
        {
            dx = 0;
        }
        int dy;
        if (front)
        {
            if (kind == 0)
            {
                dy = 5;
            }
            else if (kind == 1)
            {
                dy = 8;
            }
            else
            {
                dy = 0;
            }
        }
        else
        {
            dy = 0;
        }
        int pattern;
        if (kind == 0)
        {
            if (front)
            {
                pattern = 68;
            }
            else
            {
                pattern = 72;
            }
        }
        else if (kind == 1)
        {
            if (front)
            {
                pattern = 76;
            }
            else
            {
                pattern = 80;
            }
        }
        else if (front)
        {
            pattern = 84;
        }
        else
        {
            pattern = 255;
        }
        int color;
        if (kind == 2)
        {
            if (front)
            {
                color = 6;
            }
            else
            {
                color = 0;
            }
        }
        else if (front)
        {
            color = 10;
        }
        else
        {
            color = 6;
        }
        m_sprites[i] = {((ToScreenPosition(m_x)) + OFFSET[pair][1] + dx) & 255,
            (m_y + OFFSET[pair][0] + dy) & 255, pattern, color};
    }
}

// 본체를 움직이고 플레이어 유도 공격
void CFirstBoss::Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool playerDead, bool frozen, int power)
{
    m_defeated = false;
    m_score = 0;
    m_playerHit = false;
    if (m_state == Inactive)
    {
        return;
    }
    if (m_state == Preparing)
    {
        Init();
        return;
    }
    if (m_state == Entering)
    {
        if ((tick & 63) == 1)
        {
            m_y = (m_y + 8) & 255;
            if (m_y < 128 && m_y >= 32)
            {
                ChooseTarget(playerX);
                m_state = Fighting;
            }
        }
        return;
    }
    if (m_state == Fighting)
    {
        m_roomReady = true;
        m_bodyVisible = true;
        m_drawX = (ToScreenPosition(m_x)) & ~7;
        m_drawY = m_y & ~7;
        m_drawFrame = m_frame;
        m_timer = WrapPosition(m_timer - 1);
        if (!m_timer)
        {
            StartDefeat(bullets);
            return;
        }
        m_frame = (tick & 16) != 0;
        UpdateSatellites(tick, clock, playerX, playerY, arrows, playerDead, frozen, power);
        for (int a = 0; a < 3; ++a)
        {
            CArrow& arrow = arrows[a];
            if (!arrow.IsActive())
            {
                continue;
            }
            int width = arrow.GetBossWidth();
            int x = (arrow.GetX() - (ToScreenPosition(m_x)) + width - 14) & 255;
            int y = (arrow.GetY() - m_y - 8) & 255;
            if (x < width + 12 && y < 16)
            {
                arrow.Deactivate();
                m_damage += arrow.GetBossDamage();
                if (m_damage >= 20)
                {
                    StartDefeat(bullets);
                    return;
                }
            }
        }
        if ((clock & 31) == 0)
        {
            for (int b = 0; b < 8; ++b)
            {
                CEnemyBullet& bullet = bullets[b];
                if (!bullet.IsActive())
                {
                    bullet.Init((ToScreenPosition(m_x)) + 10, m_y + 12, playerX, playerY, 8);
                    break;
                }
            }
        }
        if (m_wait)
        {
            if (--m_wait == 0)
            {
                ChooseTarget(playerX);
            }
        }
        else if ((((ToScreenPosition(m_x)) & 252) + 12) == m_target)
        {
            m_wait = 80;
        }
        else
        {
            m_x = WrapPosition(m_x + m_vx);
            int x = ToScreenPosition(m_x);
            if (x < 32 || x >= 191)
            {
                m_x = SetScreenPosition(m_x, x < 32 ? 32 : 191);
                m_wait = 80;
            }
        }
        return;
    }
    if (m_state == Flashing)
    {
        m_background = (clock & 2) ? 14 : 0;
    }
    else if (m_state == Breaking)
    {
        MakePieces((clock & 8) ? 1 : 0);
    }
    else if (m_state == Fading)
    {
        MakePieces((clock & 8) ? 1 : 2);
    }
    else if (m_state == Finishing)
    {
        if ((clock & 8) == 0)
        {
            MakePieces(2);
        }
        else
        {
            for (int i = 0; i < 10; ++i)
            {
                m_sprites[i] = {224, 224, 224, 224};
            }
        }
    }
    --m_timer;
    if (m_timer > 0)
    {
        return;
    }
    if (m_state == Finishing)
    {
        Satellite satellites[3];
        for (int i = 0; i < 3; ++i)
        {
            satellites[i] = m_satellites[i];
        }
        int side = m_satSide;
        Clear();
        for (int i = 0; i < 3; ++i)
        {
            m_satellites[i] = satellites[i];
        }
        m_satSide = side;
        m_roomReady = true;
        m_finished = true;
        return;
    }
    if (m_state == Flashing)
    {
        m_bodyVisible = false;
        m_background = 0;
        m_x = (((ToScreenPosition(m_x)) + 18) & 255) * 256 + (m_x & 255);
        for (Sprite& sprite : m_sprites)
        {
            sprite = {224, 224, 224, 224};
        }
    }
    m_timer = 48;
    ++m_state;
}

bool CFirstBoss::TouchesPlayer(int x, int y) const
{
    if (m_state == Inactive || m_state >= Flashing)
    {
        return false;
    }
    int distanceX = (x + 13 - ((ToScreenPosition(m_x)) + 2)) & 255;
    int distanceY = (y + 13 - (m_y + 2)) & 255;
    return distanceX <= 46 && distanceY <= 46;
}
