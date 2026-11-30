#include "GameMath.h"
#include "Boss8.h"

static int SignedByte(int value)
{
    value &= 255;
    return value >= 128 ? value - 256 : value;
}

void CEighthBoss::Clear()
{
    *this = CEighthBoss();
}

void CEighthBoss::Begin(const CFirstBoss& firstBoss)
{
    Clear();
    for (int i = 0; i < 3; ++i)
    {
        m_satellites[i] = firstBoss.GetSatellites()[i];
        m_satellites[i].state = 0;
    }
    m_state = Preparing;
}

void CEighthBoss::Init()
{
    m_state = Entering;
    m_timer = m_vx = m_target = m_wait = m_frame = m_opened = m_satSide = m_score = m_background = 0;
    m_x = ToFixedPosition(104);
    m_y = 216;
    m_roomReady = m_drawRoomReady = m_bodyVisible = m_finished = m_playerHit = false;
    static const int PERIOD[] = {128, 48, 112, 160, 128, 224};
    for (int i = 0; i < 6; ++i)
    {
        m_doors[i] = {};
        m_doors[i].state = i == 0 ? 0 : 1;
        m_doors[i].period = PERIOD[i];
        m_doors[i].health = i == 0 ? 64 : 20;
    }
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
    MakeDoors();
}

void CEighthBoss::Restart()
{
    m_bodyVisible = false;
    m_satSide = 0;
    for (Satellite& satellite : m_satellites)
    {
        satellite.state = 0;
    }
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
}

bool CEighthBoss::TouchesPlayer(int x, int y) const
{
    return m_state > Inactive && m_state < Flashing && ((x + 13 - ((ToScreenPosition(m_x)) + 8)) & 255) <= 42 && ((y + 13 - (m_y + 8)) & 255) <= 42;
}

void CEighthBoss::MakeDoors()
{
    static const int OFFSET[6][2] = {{-4, 16}, {2, 3}, {2, 29}, {12, 16}, {18, 3}, {18, 29}};
    static const int PATTERN[] = {144, 140, 132, 140, 144, 140, 136, 140, 72, 80, 84, 148};
    for (int i = 0; i < 6; ++i)
    {
        Door& door = m_doors[i];
        door.x = (((ToScreenPosition(m_x)) & 248) + OFFSET[i][1]) & 255;
        door.y = (m_y + OFFSET[i][0]) & 255;
        m_sprites[i] = {door.x, door.y, PATTERN[door.flags], door.color};
    }
}

void CEighthBoss::StartDefeat(CEnemyBullet bullets[8])
{
    m_x = (((ToScreenPosition(m_x)) + 24) & 255) * 256 + (m_x & 255);
    m_state = Flashing;
    m_timer = 64;
    for (int i = 0; i < 8; ++i)
    {
        bullets[i].Kill();
    }
    for (int i = 14; i < 22; ++i)
    {
        m_sprites[i].y = 224;
    }
}

// 구멍이 열려 있을 때만 공격을 받고
void CEighthBoss::UpdateDoor(Door& door, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8])
{
    if (door.state == 0)
    {
        return;
    }
    if (door.state == 1)
    {
        if ((door.flags & 251) == 2)
        {
            for (int i = 0; i < 3; ++i)
            {
                CArrow& arrow = arrows[i];
                if (!arrow.Hits((door.x + 1) & 255, (door.y + 4) & 255, 14, 8))
                {
                    continue;
                }
                arrow.Deactivate();
                door.damage += arrow.GetBossDamage();
                if (door.damage >= door.health)
                {
                    door.state = 2;
                    return;
                }
            }
            int mask;
            if (m_opened < 2)
            {
                mask = 63;
            }
            else if (m_opened < 4)
            {
                mask = 31;
            }
            else
            {
                mask = 15;
            }
            if ((door.count & mask) == 0)
            {
                for (int i = 0; i < 8; ++i)
                {
                    if (!bullets[i].IsActive())
                    {
                        bullets[i].Init((door.x + 6) & 255, (door.y + 9) & 255, playerX, playerY, 14, 7);
                        break;
                    }
                }
            }
        }
        if (door.damage < 6)
        {
            door.color = 15;
        }
        else if (door.damage < 11)
        {
            door.color = 7;
        }
        else if (door.damage < 16)
        {
            door.color = 10;
        }
        else if (door.damage < 21)
        {
            door.color = 9;
        }
        else
        {
            door.color = 8;
        }
        if (door.count == 0)
        {
            door.count = door.period;
            door.flags ^= 1;
            return;
        }
        if (door.count == ((door.period - 8) & 255))
        {
            door.flags = (door.flags & 2) ^ 2;
            if ((door.flags & 2) == 0)
            {
                door.count = 32;
            }
        }
        door.count = (door.count - 1) & 255;
        if ((door.count & 15) == 0)
        {
            door.flags ^= 4;
        }
        return;
    }
    if (door.state == 2)
    {
        if (++m_opened == 6)
        {
            StartDefeat(bullets);
            return;
        }
        door.color = 9;
        door.count = 32;
        door.state = 3;
        return;
    }
    if (door.state == 3)
    {
        door.flags = (door.count & 2) ? 9 : 8;
        if (--door.count == 0)
        {
            door.count = 32;
            door.state = 4;
        }
        return;
    }
    door.flags = (door.count & 2) ? 10 : 9;
    if (--door.count == 0)
    {
        door.flags = 11;
        door.color = 6;
        door.state = 0;
        if (m_opened == 5)
        {
            m_doors[0].state = 1;
        }
    }
}

void CEighthBoss::UpdateSatellites(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], bool playerDead, bool frozen, int power)
{
    if ((tick & 1) != 0)
    {
        return;
    }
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

void CEighthBoss::MakePieces(int kind)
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

void CEighthBoss::Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool playerDead, bool frozen, int power)
{
    m_score = 0;
    m_playerHit = false;
    if (m_state == Inactive)
    {
        return;
    }
    m_drawRoomReady = m_roomReady;
    if (m_state >= ChoosingTarget && m_state != Flashing)
    {
        m_bodyVisible = m_state < Flashing;
    }
    if (m_state >= ChoosingTarget && m_state < Flashing)
    {
        m_drawX = (ToScreenPosition(m_x)) & 248;
        m_drawY = m_y;
        m_drawFrame = m_frame;
        UpdateSatellites(tick, clock, playerX, playerY, arrows, playerDead, frozen, power);
    }
    int previous = m_state;
    if (m_state == Preparing)
    {
        Init();
    }
    else if (m_state == Entering)
    {
        if ((tick & 63) == 1)
        {
            m_y = (m_y + 8) & 255;
            if (m_y >= 32 && m_y < 128)
            {
                m_state = ChoosingTarget;
            }
        }
    }
    else if (m_state == ChoosingTarget)
    {
        m_roomReady = true;
        m_target = playerX & 248;
        int center = ((ToScreenPosition(m_x)) & 248) + 16;
        if (m_target == center)
        {
            m_vx = 0;
        }
        else if (m_target > center)
        {
            m_vx = 256;
        }
        else
        {
            m_vx = -256;
        }
        m_state = Moving;
    }
    else if (m_state == Moving)
    {
        m_frame = (clock & 4) ? 0 : 1;
        bool arrived = (((ToScreenPosition(m_x)) & 248) + 16) == m_target;
        if (!arrived)
        {
            m_x = WrapPosition(m_x + m_vx);
            int x = ToScreenPosition(m_x);
            arrived = x < 32 || x >= 176;
            if (arrived)
            {
                m_x = SetScreenPosition(m_x, x < 32 ? 32 : 176);
            }
        }
        if (arrived)
        {
            m_wait = 80;
            m_state = Waiting;
        }
    }
    else if (m_state == Waiting)
    {
        if (--m_wait == 0)
        {
            m_state = ChoosingTarget;
        }
    }
    else
    {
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
        if (--m_timer == 0)
        {
            if (m_state == Finishing)
            {
                Satellite satellites[3];
                for (int i = 0; i < 3; ++i)
                {
                    satellites[i] = m_satellites[i];
                }
                Clear();
                for (int i = 0; i < 3; ++i)
                {
                    m_satellites[i] = satellites[i];
                }
                m_roomReady = m_drawRoomReady = m_finished = true;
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
    }
    if (previous < 6)
    {
        if (m_state >= ChoosingTarget)
        {
            for (Door& door : m_doors)
            {
                UpdateDoor(door, playerX, playerY, arrows, bullets);
            }
        }
        if (m_state < Flashing)
        {
            MakeDoors();
        }
    }
}
