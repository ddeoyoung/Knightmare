#include "GameMath.h"
#include "Boss4.h"

static int SignedByte(int value)
{
    value &= 255;
    return value < 128 ? value : value - 256;
}

void CFourthBoss::Begin(const CEnemyBullet bullets[8])
{
    Clear();
    m_state = Preparing;
    for (int i = 0; i < 8; ++i)
    {
        m_parts[i].x = bullets[i].GetFixedX();
        m_parts[i].y = bullets[i].GetFixedY();
    }
}

void CFourthBoss::Init()
{
    m_timer = m_damage = m_vx = m_vy = 0;
    m_background = m_score = m_shieldHits = 0;
    m_finished = m_playerHit = false;
    m_random = 1;
    m_state = Entering;
    m_x = ToFixedPosition(120);
    m_y = ToFixedPosition(216);
    MakeBody();
}

void CFourthBoss::Restart()
{
    for (Part& part : m_parts)
    {
        part = {};
    }
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
}

void CFourthBoss::MoveBody()
{
    int dy = SignedByte(32 - (ToScreenPosition(m_y)));
    int dx = SignedByte(120 - (ToScreenPosition(m_x)));
    m_vy = (short)(m_vy + dy);
    m_y = WrapPosition(m_y + m_vy);
    m_vx = (short)(m_vx + dx / 4);
    m_x = WrapPosition(m_x + m_vx);
}

void CFourthBoss::MakeBody()
{
    static const int BODY[9][4] = {
        {-4, 0, 96, 8},
        {-4, -10, 100, 15},
        {-4, 6, 104, 15},
        {12, -17, 108, 15},
        {12, -1, 112, 15},
        {12, 15, 116, 15},
        {28, -15, 120, 15},
        {28, 1, 124, 15},
        {28, 17, 128, 15},
    };
    int x = ToScreenPosition(m_x), y = ToScreenPosition(m_y);
    for (int i = 0; i < 9; ++i)
    {
        m_sprites[i] = {(x + BODY[i][1]) & 255, (y + BODY[i][0]) & 255, BODY[i][2], BODY[i][3]};
    }
    if (m_damage < 15)
    {
        m_sprites[0].color = 6;
    }
    else if (m_damage < 30)
    {
        m_sprites[0].color = 5;
    }
    else
    {
        m_sprites[0].color = 14;
    }
    for (int i = 0; i < 3; ++i)
    {
        m_sprites[9 + i] = {(x - 6 + i * 6) & 255, m_state >= Fighting ? 88 : (y + 56) & 255, 248, 1};
    }
}

void CFourthBoss::MakeParts()
{
    for (int i = 0; i < 8; ++i)
    {
        const Part& part = m_parts[i];
        m_sprites[14 + i] = {ToScreenPosition(part.x), part.state ? ToScreenPosition(part.y) : 224, part.pattern, 8};
    }
}

void CFourthBoss::SpawnPart(int playerX, int playerY)
{
    for (Part& part : m_parts)
    {
        if (part.state)
        {
            continue;
        }
        part.state = 1;
        part.kind = 11;
        part.x = SetScreenPosition(part.x, ToScreenPosition(m_x));
        part.y = SetScreenPosition(part.y, ToScreenPosition(m_y));
        CEnemyBullet::AimVelocity(ToScreenPosition(part.x), ToScreenPosition(part.y), playerX, playerY, part.vx, part.vy);
        part.vx *= 3;
        part.vy *= 3;
        part.pattern = 132;
        return;
    }
}

// 구슬을 움직이다가 시간이 지나면 멈춰서 깜빡
// 그 구슬이 플레이어나 방패에 닿았는지도 확인
void CFourthBoss::UpdateParts(unsigned int clock, int playerX, int playerY, bool playerDead, int power, int shieldCharge)
{
    if (clock & 1)
    {
        for (Part& part : m_parts)
        {
            if (part.state != 1)
            {
                continue;
            }
            part.y = WrapPosition(part.y + part.vy);
            int y = ToScreenPosition(part.y);
            if (y >= 168 && y < 232)
            {
                part.state = 0;
                part.y = SetScreenPosition(part.y, 224);
                continue;
            }
            part.x = WrapPosition(part.x + part.vx);
            int x = ToScreenPosition(part.x);
            if (x < 8 || x >= 248)
            {
                part.state = 0;
                part.y = SetScreenPosition(part.y, 224);
            }
        }
    }
    for (Part& part : m_parts)
    {
        if (part.state != 1)
        {
            continue;
        }
        if (part.count)
        {
            if (--part.count == 0)
            {
                part.state = 2;
                part.kind = 15;
                part.count = 24;
            }
        }
        else if (SignedByte((ToScreenPosition(part.y)) - playerY + 40) >= 0)
        {
            m_random = m_random * 214013u + 2531011u;
            int distance = (ToScreenPosition(part.x)) - playerX;
            if (distance < 0)
            {
                distance = -distance;
            }
            part.count = (((m_random >> 16) & 15) + 8 + (SignedByte(distance) >> 1)) & 255;
        }
    }
    for (Part& part : m_parts)
    {
        if (part.state != 2)
        {
            continue;
        }
        part.pattern = (part.count & 4) ? 140 : 136;
        if (--part.count == 0)
        {
            part.state = 0;
            part.y = SetScreenPosition(part.y, 224);
        }
    }
    if (!playerDead)
    {
        for (Part& part : m_parts)
        {
            if (part.state == 0)
            {
                continue;
            }
            int x = ToScreenPosition(part.x), y = ToScreenPosition(part.y);
            int width = part.kind == 15 ? 16 : 8;
            int height = part.kind == 15 ? 12 : 8;
            if (power == 1 && x <= playerX + 16 && x + width >= playerX && y <= playerY - 1 && y + height >= playerY - 9)
            {
                part.state = 0;
                part.y = SetScreenPosition(part.y, 224);
                ++m_shieldHits;
                shieldCharge -= 4;
                if (shieldCharge < 0)
                {
                    power = 0;
                }
            }
            else if (!playerDead && power != 2 && x <= playerX + 13 && x + width >= playerX + 3 && y <= playerY + 13 && y + height >= playerY + 3 && power != 3)
            {
                m_playerHit = playerDead = true;
            }
        }
    }
    MakeParts();
}

void CFourthBoss::MakePieces(int kind)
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

void CFourthBoss::StartDefeat()
{
    m_state = Flashing;
    m_timer = 64;
    if (m_damage >= 45)
    {
        m_score += 10000;
    }
    for (Part& part : m_parts)
    {
        part.state = 0;
        part.y = SetScreenPosition(part.y, 224);
    }
    MakeParts();
}

bool CFourthBoss::TouchesPlayer(int x, int y) const
{
    if (m_state == Inactive || m_state >= Flashing)
    {
        return false;
    }
    int distanceX = (x + 13 - ((ToScreenPosition(m_x)) - 9)) & 255;
    int distanceY = (y + 13 - ((ToScreenPosition(m_y)) + 3)) & 255;
    return distanceX <= 36 && distanceY <= 42;
}

void CFourthBoss::Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], bool playerDead, int power, int shieldCharge)
{
    m_score = m_shieldHits = 0;
    m_playerHit = false;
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
            StartDefeat();
            MakeBody();
            return;
        }
        MoveBody();
        UpdateParts(clock, playerX, playerY, playerDead, power, shieldCharge);
        for (int i = 0; i < 3; ++i)
        {
            CArrow& arrow = arrows[i];
            int width = arrow.GetBossWidth();
            int edge = width + 1;
            if (!arrow.IsActive() || ((arrow.GetX() - (ToScreenPosition(m_x)) + edge) & 255) >= edge + 11 || ((arrow.GetY() - (ToScreenPosition(m_y)) + 249) & 255) >= 5)
            {
                continue;
            }
            arrow.Deactivate();
            m_damage += arrow.GetBossDamage();
            if (m_damage >= 45)
            {
                StartDefeat();
                MakeBody();
                return;
            }
        }
        if ((clock & 31) == 0)
        {
            SpawnPart(playerX, playerY);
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
