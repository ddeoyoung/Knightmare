#include "GameMath.h"
#include "Boss3.h"

static int SignedByte(int value)
{
    value &= 255;
    return value < 128 ? value : value - 256;
}

void CThirdBoss::Init()
{
    Clear();
    m_state = Entering;
    m_x = ToFixedPosition(120);
    m_y = ToFixedPosition(216);
    MakeBody();
}

void CThirdBoss::Restart()
{
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
}

void CThirdBoss::MoveBody()
{
    int dy = SignedByte(32 - (ToScreenPosition(m_y)));
    int dx = SignedByte(120 - (ToScreenPosition(m_x)));
    m_vy = (short)(m_vy + dy);
    m_y = WrapPosition(m_y + m_vy);
    m_vx = (short)(m_vx + dx / 4);
    m_x = WrapPosition(m_x + m_vx);
}

void CThirdBoss::MakeBody()
{
    static const int BODY[3][6][4] = {
        {
            {0, 0, 144, 1},
            {0, -13, 148, 1},
            {0, 13, 168, 1},
            {16, -8, 152, 1},
            {9, 1, 140, 15},
            {16, 8, 172, 1},
        },
        {
            {0, 0, 144, 1},
            {0, -13, 156, 1},
            {0, 13, 176, 1},
            {16, -8, 152, 1},
            {9, 1, 140, 15},
            {16, 8, 172, 1},
        },
        {
            {3, -8, 160, 1},
            {3, 8, 180, 1},
            {19, -8, 164, 1},
            {19, 8, 184, 1},
            {9, 4, 136, 15},
            {19, 8, 184, 1},
        },
    };
    if (m_state >= Fighting)
    {
        m_animation = (m_animation + 1) & 63;
        if (!m_animation)
        {
            m_closed ^= 1;
        }
    }
    int pose = m_state < Fighting || m_closed ? 2 : (m_animation & 4) != 0;
    int x = ToScreenPosition(m_x), y = ToScreenPosition(m_y);
    for (int i = 0; i < 6; ++i)
    {
        m_sprites[i] = {(x + BODY[pose][i][1]) & 255, (y + BODY[pose][i][0]) & 255,
            BODY[pose][i][2], BODY[pose][i][3]};
    }
    if (m_damage < 10)
    {
        m_sprites[4].color = 15;
    }
    else if (m_damage < 20)
    {
        m_sprites[4].color = 10;
    }
    else
    {
        m_sprites[4].color = 5;
    }
    m_sprites[6] = {x, m_state >= Fighting ? 84 : (y + 52) & 255, 200, 1};
}

void CThirdBoss::MakePieces(int kind)
{
    static const int OFFSET[5][2] = {{0, 0}, {8, -16}, {18, 16}, {26, 20}, {31, -6}};
    for (int i = 0; i < 10; ++i)
    {
        int pair = i / 2;
        int pattern;
        if (kind == 0)
        {
            if (i & 1)
            {
                pattern = 72;
            }
            else
            {
                pattern = 68;
            }
        }
        else if (kind == 1)
        {
            if (i & 1)
            {
                pattern = 80;
            }
            else
            {
                pattern = 76;
            }
        }
        else if (i & 1)
        {
            pattern = 255;
        }
        else
        {
            pattern = 84;
        }
        int color;
        if (kind == 2)
        {
            if (i & 1)
            {
                color = 0;
            }
            else
            {
                color = 6;
            }
        }
        else if (i & 1)
        {
            color = 6;
        }
        else
        {
            color = 10;
        }
        int dx;
        if (i & 1)
        {
            dx = 0;
        }
        else if (kind == 0)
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
        int dy;
        if (i & 1)
        {
            dy = 0;
        }
        else if (kind == 0)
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
        m_sprites[i] = {((ToScreenPosition(m_x)) + OFFSET[pair][1] + dx) & 255,
            ((ToScreenPosition(m_y)) + OFFSET[pair][0] + dy) & 255, pattern, color};
    }
}

void CThirdBoss::StartDefeat(CEnemyBullet bullets[8])
{
    m_state = Flashing;
    m_timer = 64;
    if (m_damage >= 30)
    {
        m_score += 10000;
    }
    for (CEnemyBullet* bullet = bullets; bullet != bullets + 8; ++bullet)
    {
        bullet->Kill();
    }
    for (int i = 14; i < 22; ++i)
    {
        m_sprites[i].y = 224;
    }
}

bool CThirdBoss::TouchesPlayer(int x, int y) const
{
    if (m_state == Inactive || m_state >= Flashing)
    {
        return false;
    }
    int distanceX = (x + 13 - ((ToScreenPosition(m_x)) + 16)) & 255;
    int distanceY = (y + 13 - ((ToScreenPosition(m_y)) + 16)) & 255;
    return distanceX <= 18 && distanceY <= 18;
}

// 여러 방향 공격
void CThirdBoss::Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8])
{
    m_score = 0;
    if (!m_state)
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
            m_y = WrapPosition(m_y + (ToFixedPosition(8)));
            if ((ToScreenPosition(m_y)) >= 32 && (ToScreenPosition(m_y)) < 128)
            {
                m_state = StartingFight;
            }
        }
        MakeBody();
        return;
    }
    if (m_state == StartingFight)
    {
        m_vy = 256;
        m_vx = 640;
        m_timer = 7200;
        m_state = Fighting;
        MakeBody();
        return;
    }
    if (m_state == Fighting)
    {
        m_timer = WrapPosition(m_timer - 1);
        if (!m_timer)
        {
            StartDefeat(bullets);
            MakeBody();
            return;
        }
        MoveBody();
        for (int i = 0; i < 3; ++i)
        {
            CArrow& arrow = arrows[i];
            int width = arrow.GetBossWidth();
            int edge = width + (m_closed ? 3 : -2);
            int hitWidth = edge + (m_closed ? 19 : 14);
            int hitHeight = m_closed ? 26 : 17;
            int arrowX = (arrow.GetX() - ToScreenPosition(m_x) + edge) & 255;
            int arrowY = (arrow.GetY() - ToScreenPosition(m_y) + (m_closed ? -2 : -5)) & 255;
            if (!arrow.IsActive() || arrowX >= hitWidth || arrowY >= hitHeight)
            {
                continue;
            }
            arrow.Deactivate();
            if (m_closed)
            {
                continue;
            }
            m_damage += arrow.GetBossDamage();
            if (m_damage >= 30)
            {
                StartDefeat(bullets);
                MakeBody();
                return;
            }
        }
        if (!m_closed && (clock & 31) == 0)
        {
            int available = 0;
            for (int i = 0; i < 8; ++i)
            {
                available += !bullets[i].IsActive();
            }
            if (available >= 7)
            {
                int shot = 0;
                for (int i = 0; i < 8 && shot < 7; ++i)
                {
                    if (bullets[i].IsActive())
                    {
                        continue;
                    }
                    bullets[i].Init(ToScreenPosition(m_x), ToScreenPosition(m_y), playerX, playerY, 10, 2, shot * 10 - 32);
                    ++shot;
                }
            }
        }
        MakeBody();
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
    else if (clock & 8)
    {
        for (int i = 0; i < 10; ++i)
        {
            m_sprites[i] = {224, 224, 224, 224};
        }
    }
    else
    {
        MakePieces(2);
    }
    --m_timer;
    if (m_timer > 0)
    {
        return;
    }
    if (m_state == Finishing)
    {
        Clear();
        m_finished = true;
        return;
    }
    if (m_state == Flashing)
    {
        m_background = 0;
        for (Sprite& sprite : m_sprites)
        {
            sprite = {224, 224, 224, 224};
        }
    }
    m_timer = 48;
    ++m_state;
}
