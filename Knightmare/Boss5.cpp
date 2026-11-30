#include "GameMath.h"
#include "Boss5.h"

void CFifthBoss::Clear()
{
    *this = CFifthBoss();
}

void CFifthBoss::Init()
{
    Clear();
    m_state = Entering;
    m_timer = 7200;
    m_y = 216;
    m_x = 112 * 256;
}

void CFifthBoss::Restart()
{
    m_bodyVisible = false;
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
}

void CFifthBoss::ChooseTarget(int playerX)
{
    int player = playerX & 252;
    int center = ((ToScreenPosition(m_x)) & 252) + 12;
    m_vx = player >= center ? 256 : -256;
    m_target = (player + (m_vx < 0 ? -32 : 32)) & 255;
}

void CFifthBoss::StartDefeat(CEnemyBullet bullets[8])
{
    m_state = Flashing;
    m_deathEntry = 4;
    m_timer = 64;
    m_defeated = m_damage >= 45;
    if (m_defeated)
    {
        m_score += 10000;
    }
    for (int i = 0; i < 8; ++i)
    {
        bullets[i].Kill();
    }
}

void CFifthBoss::MakePieces(int kind)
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

// 광선이 보이는 동안에만 보스가 피해
void CFifthBoss::Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool playerDead, bool frozen, int power)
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
        if ((tick & 127) == 0)
        {
            m_laser = (m_laser + 1) & 255;
        }
        m_drawLaser = (m_laser & 1) != 0;
        for (int a = 0; a < 3; ++a)
        {
            CArrow& arrow = arrows[a];
            if (!arrow.IsActive())
            {
                continue;
            }
            int width = arrow.GetBossWidth();
            int x = (arrow.GetX() - (ToScreenPosition(m_x)) + width - 12) & 255;
            int y = (arrow.GetY() - m_y - 14) & 255;
            if (x < width + 16 && y < 12)
            {
                arrow.Deactivate();
                if ((m_laser & 1) == 0)
                {
                    continue;
                }
                m_damage += arrow.GetBossDamage();
                if (m_damage >= 45)
                {
                    StartDefeat(bullets);
                    return;
                }
            }
        }
        if ((clock & 31) == 0)
        {
            int available = 0;
            for (int i = 0; i < 8; ++i)
            {
                available += !bullets[i].IsActive();
            }
            if (available >= 2)
            {
                int shot = 0;
                for (int i = 0; i < 8; ++i)
                {
                    CEnemyBullet& bullet = bullets[i];
                    if (bullet.IsActive())
                    {
                        continue;
                    }
                    bullet.Init((ToScreenPosition(m_x)) + 10 + (shot == 0 ? -21 : 21), m_y + 12, playerX, playerY, 12, 4);
                    if (++shot == 2)
                    {
                        break;
                    }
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
                m_vx = -m_vx;
                m_target = x < 32 ? 80 : 136;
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
        Clear();
        m_roomReady = true;
        m_finished = true;
        return;
    }
    if (m_state == Flashing)
    {
        m_bodyVisible = false;
        m_drawLaser = false;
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

bool CFifthBoss::TouchesPlayer(int x, int y) const
{
    if (m_state == Inactive || m_state >= Flashing)
    {
        return false;
    }
    int distanceX = (x + 13 - ((ToScreenPosition(m_x)) + 2)) & 255;
    int distanceY = (y + 13 - (m_y + 13)) & 255;
    return distanceX <= 46 && distanceY <= 42;
}
