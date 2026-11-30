#include "GameMath.h"
#include "Boss7.h"

void CSeventhBoss::Clear()
{
    *this = CSeventhBoss();
}

void CSeventhBoss::Begin(const CEnemy enemies[7])
{
    Clear();
    for (int i = 0; i < 5; ++i)
    {
        m_children[i].x = enemies[i].GetFixedX();
        m_children[i].y = enemies[i].GetFixedY();
    }
    m_state = Preparing;
}

void CSeventhBoss::Init()
{
    m_state = WaitingForRoom;
    m_body = {};
    m_timer = m_damage = m_score = m_background = 0;
    m_finished = m_playerHit = false;
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
}

void CSeventhBoss::Restart()
{
    m_body.state = 0;
    for (Part& part : m_children)
    {
        part = {};
    }
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
}

void CSeventhBoss::MovePart(Part& part, unsigned int clock)
{
    part.frame = 24 + ((clock & 8) != 0);
    part.y = WrapPosition(part.y + part.vy);
    int y = ToScreenPosition(part.y);
    if (y >= 168 && y < 232)
    {
        part.state = 0;
        part.y = SetScreenPosition(part.y, 224);
        return;
    }
    part.x = WrapPosition(part.x + part.vx);
    if ((ToScreenPosition(part.x)) < 8 || (ToScreenPosition(part.x)) >= 248)
    {
        part.state = 0;
        part.y = SetScreenPosition(part.y, 224);
    }
}

void CSeventhBoss::AimBody(int playerX, int playerY)
{
    CEnemyBullet::AimVelocity(ToScreenPosition(m_body.x), ToScreenPosition(m_body.y), playerX, playerY, m_body.vx, m_body.vy);
    if (m_damage >= 40)
    {
        m_body.vx *= 2;
        m_body.vy *= 2;
    }
    else if (m_damage >= 20)
    {
        m_body.vx += m_body.vx >> 1;
        m_body.vy += m_body.vy >> 1;
    }
    m_body.count = 48;
}

void CSeventhBoss::MakeBody(unsigned int clock)
{
    int x = ToScreenPosition(m_body.x), y = m_body.state ? ToScreenPosition(m_body.y) : 202;
    int dy = m_body.frame == 24 ? -8 : -7;
    int pattern = m_body.frame == 24 ? 192 : 208;
    int color;
    if ((clock & 4) || m_damage < 20)
    {
        color = 15;
    }
    else if (m_damage < 40)
    {
        color = 4;
    }
    else
    {
        color = 6;
    }
    m_sprites[10] = {(x - 8) & 255, (y + dy) & 255, pattern, color};
    m_sprites[11] = {(x - 8) & 255, (y + dy) & 255, pattern + 4, 1};
}

void CSeventhBoss::MakeChildPictures()
{
    static const int PICTURES[5][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {-3, -4, 68, 10, -8, -8, 72, 6},
        {0, -4, 76, 10, -8, -6, 80, 6},
        {-8, -4, 84, 6, 0, 0, 0, 0},
        {0, 0, 0, 0, -8, -8, 60, 15}
    };
    for (int i = 0; i < 5; ++i)
    {
        const Part& part = m_children[i];
        int x = ToScreenPosition(part.x), y = part.state ? ToScreenPosition(part.y) : 224;
        for (int layer = 0; layer < 2; ++layer)
        {
            if (part.frame >= 5)
            {
                int dy = part.frame == 24 ? -8 : -7;
                int pattern = part.frame == 24 ? 192 : 208;
                m_sprites[i * 2 + layer] = {(x - 8) & 255, (y + dy) & 255,
                    pattern + layer * 4, layer == 0 ? 5 : 1};
            }
            else
            {
                const int* picture = PICTURES[part.frame] + layer * 4;
                m_sprites[i * 2 + layer] = {(x + picture[1]) & 255, (y + picture[0]) & 255,
                    picture[2], picture[3]};
            }
        }
    }
}

void CSeventhBoss::UpdateChild(Part& part, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool& playerDead, int power, bool frozen)
{
    if (part.state == 1)
    {
        part.vx = 0;
        part.vy = 256;
        part.frame = 24;
        part.health = 3;
        part.fireCount = 0;
        part.count = 0;
        part.state = 2;
    }
    else if (part.state == 2 || part.state == 3)
    {
        if ((ToScreenPosition(part.y)) < 192)
        {
            part.fireCount = (part.fireCount + 1) & 255;
            int dx = ((playerX + 8) & 255) - (ToScreenPosition(part.x));
            int dy = ((playerY + 8) & 255) - (ToScreenPosition(part.y));
            if ((part.fireCount == 24 || part.fireCount == 96 || part.fireCount == 168) && (dx >= 24 || dx <= -24) && (dy >= 24 || dy <= -24))
            {
                for (int i = 0; i < 8; ++i)
                {
                    if (!bullets[i].IsActive())
                    {
                        bullets[i].Init(ToScreenPosition(part.x), ToScreenPosition(part.y), playerX, playerY, 1, 6);
                        break;
                    }
                }
            }
        }
        bool descend = part.state == 2;
        MovePart(part, clock);
        if (descend && (ToScreenPosition(part.y)) >= 56)
        {
            CEnemyBullet::AimVelocity(ToScreenPosition(part.x), ToScreenPosition(part.y), playerX, playerY, part.vx, part.vy);
            part.vx *= 2;
            part.vy *= 2;
            ++part.state;
        }
    }
    else if (part.state >= 4)
    {
        part.frame = part.state - 3 + ((clock & 2) != 0);
        if (part.frame == 4)
        {
            part.frame = 0;
        }
        if (--part.count == 0)
        {
            if (part.state == 6)
            {
                part.state = 0;
                part.y = SetScreenPosition(part.y, 224);
            }
            else
            {
                ++part.state;
                part.count = 6;
            }
        }
    }
    if (!part.state || part.state >= 4)
    {
        return;
    }
    int x = ToScreenPosition(part.x), y = ToScreenPosition(part.y);
    for (int i = 0; i < 3; ++i)
    {
        CArrow& arrow = arrows[i];
        if (!arrow.Hits(x - 6, y - 6, 12, 12))
        {
            continue;
        }
        if (!arrow.IsPiercing())
        {
            arrow.Deactivate();
        }
        if (arrow.IsPiercing() || frozen || --part.health == 0)
        {
            part.state = 4;
            part.count = 6;
            m_score += frozen ? 200 : 100;
        }
        break;
    }
    if (!part.state || part.state >= 4 || playerDead || power == 2)
    {
        return;
    }
    if (x - 6 <= playerX + 13 && x + 6 >= playerX + 3 && y - 6 <= playerY + 13 && y + 6 >= playerY + 3)
    {
        part.state = 4;
        part.count = 6;
        if (power == 3)
        {
            m_score += frozen ? 200 : 100;
        }
        else
        {
            m_playerHit = playerDead = true;
        }
    }
}

void CSeventhBoss::StartDefeat(CEnemyBullet bullets[8])
{
    m_state = Flashing;
    m_timer = 64;
    m_score += 10000;
    m_body.x = (((ToScreenPosition(m_body.x)) - 16) & 255) * 256 + (m_body.x & 255);
    m_body.y = (((ToScreenPosition(m_body.y)) - 16) & 255) * 256 + (m_body.y & 255);
    for (int i = 0; i < 8; ++i)
    {
        bullets[i].Kill();
    }
    for (int i = 14; i < 22; ++i)
    {
        m_sprites[i].y = 224;
    }
}

bool CSeventhBoss::TouchesPlayer(int x, int y) const
{
    int bx = ToScreenPosition(m_body.x), by = ToScreenPosition(m_body.y);
    return m_state == Fighting && m_body.state != 0 && x + 3 <= bx + 6 && x + 13 >= bx - 6 && y + 3 <= by + 6 && y + 13 >= by - 6;
}

void CSeventhBoss::MakePieces(int kind)
{
    static const int OFFSET[5][2] = {{0, 0}, {8, -16}, {18, 16}, {26, 20}, {31, -6}};
    for (int i = 0; i < 10; ++i)
    {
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
        m_sprites[i] = {((ToScreenPosition(m_body.x)) + OFFSET[i / 2][1] + dx) & 255,
            ((ToScreenPosition(m_body.y)) + OFFSET[i / 2][0] + dy) & 255, pattern, color};
    }
}

void CSeventhBoss::Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool playerDead, int power, bool frozen, unsigned int scrollRow)
{
    m_score = 0;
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
    if (m_state == WaitingForRoom)
    {
        if (scrollRow == 216)
        {
            m_state = Fighting;
        }
        return;
    }
    if (m_state == Fighting)
    {
        if ((tick & 1) == 0)
        {
            MakeChildPictures();
            if ((tick & 255) == 14 && !m_body.state)
            {
                m_body.state = 1;
                m_body.x = SetScreenPosition(m_body.x, 126);
                m_body.y = SetScreenPosition(m_body.y, 32);
            }
            if (m_body.state == 1)
            {
                m_body.vy = (m_body.vy & 255) | 256;
                m_body.frame = 24;
                m_body.health = 3;
                m_body.state = 2;
            }
            else if (m_body.state == 2 || m_body.state == 3)
            {
                bool descend = m_body.state == 2;
                MovePart(m_body, clock);
                if (descend && (ToScreenPosition(m_body.y)) >= 56)
                {
                    AimBody(playerX, playerY);
                    ++m_body.state;
                }
                else if (!descend && --m_body.count == 0)
                {
                    AimBody(playerX, playerY);
                }
            }
            MakeBody(clock);
            static const int SPAWN[] = {255, 204, 153, 102, 51};
            for (int i = 0; i < 5; ++i)
            {
                Part& part = m_children[i];
                part.clock = (part.clock + 1) & 255;
                if (part.clock == SPAWN[i] && !part.state)
                {
                    part.state = 1;
                    part.x = SetScreenPosition(part.x, 126);
                    part.y = SetScreenPosition(part.y, 32);
                }
                UpdateChild(part, clock, playerX, playerY, arrows, bullets, playerDead, power, frozen);
            }
        }
        for (int i = 0; i < 3; ++i)
        {
            CArrow& arrow = arrows[i];
            int edge = arrow.GetBossWidth() + 6;
            if (!arrow.IsActive() || ((arrow.GetX() - (ToScreenPosition(m_body.x)) + edge) & 255) >= edge + 6 || ((arrow.GetY() - (ToScreenPosition(m_body.y)) + 6) & 255) >= 12)
            {
                continue;
            }
            arrow.Deactivate();
            m_damage += arrow.GetBossDamage();
            if (m_damage >= 60)
            {
                StartDefeat(bullets);
                return;
            }
        }
        if ((tick & 31) == 0)
        {
            for (int i = 0; i < 8; ++i)
            {
                if (!bullets[i].IsActive())
                {
                    bullets[i].Init(ToScreenPosition(m_body.x), ToScreenPosition(m_body.y), playerX, playerY, 1, 6);
                    break;
                }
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
    else if ((clock & 8) == 0)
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
    if (--m_timer != 0)
    {
        return;
    }
    if (m_state == Finishing)
    {
        Part children[5];
        for (int i = 0; i < 5; ++i)
        {
            children[i] = m_children[i];
        }
        Clear();
        for (int i = 0; i < 5; ++i)
        {
            m_children[i] = children[i];
        }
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
    ++m_state;
    m_timer = 48;
}
