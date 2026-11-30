#include "GameMath.h"
#include "Boss2.h"

static int SignedByte(int value)
{
    value &= 255;
    return value < 128 ? value : value - 256;
}

void CSecondBoss::Begin(const CEnemyBullet bullets[8])
{
    Clear();
    m_state = Preparing;
    // 탄 칸을 다시 써도 이전 위치에 남아 있던 작은 이동량은 이어서 사용
    for (int i = 0; i < 8; ++i)
    {
        m_parts[i].x = bullets[i].GetFixedX();
        m_parts[i].y = bullets[i].GetFixedY();
    }
}

void CSecondBoss::Init()
{
    m_timer = m_damage = m_vx = m_vy = 0;
    m_background = m_score = m_shieldHits = 0;
    m_finished = m_playerHit = false;
    m_counter = 0;
    m_state = Entering;
    m_x = ToFixedPosition(120);
    m_y = ToFixedPosition(216);
    MakeBody();
}

void CSecondBoss::Restart()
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

void CSecondBoss::MoveBody()
{
    int dy = SignedByte(32 - (ToScreenPosition(m_y)));
    int dx = SignedByte(120 - (ToScreenPosition(m_x)));
    m_vy = (short)(m_vy + ((dy * 64) >> 3));
    m_y = WrapPosition(m_y + m_vy);
    m_vx = (short)(m_vx + dx / 8);
    m_x = WrapPosition(m_x + m_vx);
}

void CSecondBoss::MoveParts(unsigned int clock)
{
    for (Part& part : m_parts)
    {
        if (!part.state)
        {
            continue;
        }
        int dy = SignedByte(part.targetY - (ToScreenPosition(part.y)));
        if (!dy)
        {
            part.phase = (part.phase + 1) & 255;
        }
        part.vy = (short)(part.vy + (dy >> 2));
        int dx = 0;
        if ((part.phase & 128) == 0)
        {
            dx = SignedByte(part.targetX - (ToScreenPosition(part.x)));
            if (!dx && part.phase >= 2)
            {
                part.phase |= 128;
            }
        }
        part.vx = (short)(part.vx + (dx >> 2));
        if (part.state != 2)
        {
            part.pattern = 124 + (clock & 12);
        }
        if (part.state == 1)
        {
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
        if (part.state && part.vy < 0 && ((((ToScreenPosition(m_y)) - (ToScreenPosition(part.y)) + 24) & 255) < 56) && ((((ToScreenPosition(m_x)) - (ToScreenPosition(part.x)) + 48) & 255) < 80))
        {
            part.state = 0;
            part.y = SetScreenPosition(part.y, 224);
        }
    }
}

// 구슬이 방패나 플레이어, 화살에 닿았는지 확인
// 방패가 막은 횟수와 구슬 제거 여부를 함께 처리
void CSecondBoss::HitParts(CArrow arrows[3], int playerX, int playerY, bool playerDead, int power, int shieldCharge)
{
    if (playerDead)
    {
        return;
    }
    for (Part& part : m_parts)
    {
        if (part.state != 1)
        {
            continue;
        }
        int x = ToScreenPosition(part.x), y = ToScreenPosition(part.y);
        if (!playerDead && power == 1 && x <= playerX + 16 && x + 10 >= playerX && y <= playerY - 1 && y + 10 >= playerY - 9)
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
        else if (!playerDead && power != 2 && x <= playerX + 13 && x + 10 >= playerX + 3 && y <= playerY + 13 && y + 10 >= playerY + 3)
        {
            if (power != 3)
            {
                m_playerHit = true;
                playerDead = true;
            }
        }
        for (int i = 0; i < 3; ++i)
        {
            CArrow& arrow = arrows[i];
            if (!arrow.Hits(ToScreenPosition(part.x), ToScreenPosition(part.y), 10, 10))
            {
                continue;
            }
            arrow.Deactivate();
            part.state = 0;
            part.y = SetScreenPosition(part.y, 224);
            break;
        }
    }
}

void CSecondBoss::SpawnPart()
{
    for (int i = 0; i < 5; ++i)
    {
        Part& part = m_parts[i];
        if (part.state)
        {
            continue;
        }
        part.state = 1;
        part.x = SetScreenPosition(part.x, ((ToScreenPosition(m_x)) + 4) & 255);
        part.y = SetScreenPosition(part.y, ((ToScreenPosition(m_y)) + 16) & 255);
        part.vy = 0;
        part.vx = (m_counter & 2) ? 384 : -384;
        part.targetX = ToScreenPosition(part.x);
        part.targetY = 100;
        part.phase = 0;
        part.pattern = 124;
        part.color = 15;
        m_counter = (m_counter + 1) & 255;
        break;
    }
}

void CSecondBoss::MakeBody()
{
    static const int BODY[7][4] = {
        {0, 0, 96, 15}, {-16, 0, 100, 4}, {0, -11, 104, 4}, {0, 12, 108, 4},
        {16, -11, 112, 4}, {16, 5, 116, 4}, {16, 21, 120, 4}
    };
    int x = ToScreenPosition(m_x), y = ToScreenPosition(m_y);
    for (int i = 0; i < 7; ++i)
    {
        m_sprites[i] = {(x + BODY[i][1]) & 255, (y + BODY[i][0]) & 255, BODY[i][2], BODY[i][3]};
    }
    if (m_damage < 10)
    {
        m_sprites[0].color = 15;
    }
    else if (m_damage < 20)
    {
        m_sprites[0].color = 10;
    }
    else
    {
        m_sprites[0].color = 7;
    }
    for (int i = 0; i < 3; ++i)
    {
        m_sprites[9 + i] = {(x - 6 + i * 6) & 255, m_state >= Fighting ? 72 : (y + 40) & 255, 248, 1};
    }
}

void CSecondBoss::MakeParts()
{
    for (int i = 0; i < 8; ++i)
    {
        const Part& part = m_parts[i];
        m_sprites[14 + i] = {ToScreenPosition(part.x), part.state ? ToScreenPosition(part.y) : 224, part.pattern, part.color};
    }
}

void CSecondBoss::MakePieces(int kind)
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

void CSecondBoss::StartDefeat()
{
    m_state = Flashing;
    m_timer = 64;
    m_y = WrapPosition(m_y - (ToFixedPosition(16)));
    if (m_damage >= 30)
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

bool CSecondBoss::TouchesPlayer(int x, int y) const
{
    if (m_state == Inactive || m_state >= Flashing)
    {
        return false;
    }
    int distanceX = (x + 13 - ((ToScreenPosition(m_x)) - 5)) & 255;
    int distanceY = (y + 13 - ((ToScreenPosition(m_y)) - 4)) & 255;
    return distanceX <= 36 && distanceY <= 42;
}

// 보스 -> 작은 구슬 공격
void CSecondBoss::Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], bool playerDead, int power, int shieldCharge)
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
        m_vx = 384;
        m_timer = 3600;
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
            return;
        }
        MoveBody();
        MoveParts(clock);
        MakeParts();
        for (int i = 0; i < 3; ++i)
        {
            CArrow& arrow = arrows[i];
            int width = arrow.GetBossWidth();
            if (!arrow.IsActive() || ((arrow.GetX() - (ToScreenPosition(m_x)) + width) & 255) >= 16 + width || ((arrow.GetY() - (ToScreenPosition(m_y))) & 255) >= 16)
            {
                continue;
            }
            arrow.Deactivate();
            m_damage += arrow.GetBossDamage();
            if (m_damage >= 30)
            {
                StartDefeat();
                return;
            }
        }
        HitParts(arrows, playerX, playerY, playerDead, power, shieldCharge);
        if ((clock & 15) == 0)
        {
            SpawnPart();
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
