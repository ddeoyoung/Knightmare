#include "GameMath.h"
#include "Boss6.h"

void CSixthBoss::Clear()
{
    *this = CSixthBoss();
}

void CSixthBoss::Init()
{
    Clear();
    m_state = Entering;
    m_timer = 7200;
    m_y = 216;
    m_x = 112 * 256;
}

void CSixthBoss::Restart()
{
    m_tongueFlags = 128;
    m_bodyVisible = false;
    m_tongueDrawRows = 0;
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
}

void CSixthBoss::ChooseTarget(int playerX)
{
    int player = playerX & 252;
    int center = ((ToScreenPosition(m_x)) & 252) + 12;
    m_vx = player >= center ? 256 : -256;
    m_target = (player + (m_vx < 0 ? -48 : 48)) & 255;
}

void CSixthBoss::StartDefeat(CEnemyBullet bullets[8])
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

void CSixthBoss::MakePieces(int kind)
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

// 보스 + 혀
void CSixthBoss::Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool playerDead, bool frozen, int power, bool tongueContact)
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
        UpdateTongue(clock, playerX, playerDead, tongueContact);
        for (int a = 0; a < 3; ++a)
        {
            CArrow& arrow = arrows[a];
            if (!arrow.IsActive())
            {
                continue;
            }
            int width = arrow.GetBossWidth();
            int x = (arrow.GetX() - (ToScreenPosition(m_x)) + width - 11) & 255;
            int y = (arrow.GetY() - m_y - 8) & 255;
            if (x < width + 18 && y < 18)
            {
                arrow.Deactivate();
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
            for (int i = 0; i < 8; ++i)
            {
                if (!bullets[i].IsActive())
                {
                    bullets[i].Init((ToScreenPosition(m_x)) + 10, m_y + 12, playerX, playerY, 13, 5);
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
                m_vx = -m_vx;
                m_target = x < 32 ? 80 : 136;
            }
        }
        return;
    }
    if (m_state == Flashing)
    {
        if ((m_tongueFlags & 128) == 0)
        {
            GrowTongue();
            if (m_tongueRows < 21 && !playerDead && tongueContact)
            {
                m_playerHit = true;
            }
        }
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
        int tongueRows = m_tongueDrawRows, tongueX = m_tongueX;
        Clear();
        m_tongueDrawRows = tongueRows;
        m_tongueX = tongueX;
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

bool CSixthBoss::TouchesPlayer(int x, int y) const
{
    if (m_state == Inactive || m_state >= Flashing)
    {
        return false;
    }
    int distanceX = (x + 13 - ((ToScreenPosition(m_x)) + 2)) & 255;
    int distanceY = (y + 13 - (m_y + 8)) & 255;
    return distanceX <= 46 && distanceY <= 47;
}

// 혀를 내밀 때
void CSixthBoss::UpdateTongue(unsigned int clock, int playerX, bool playerDead, bool contact)
{
    if ((m_tongueFlags & 128) == 0)
    {
        GrowTongue();
        if (m_tongueRows < 21 && !playerDead && contact)
        {
            m_playerHit = true;
        }
        return;
    }
    if (((((ToScreenPosition(m_x)) + 26) - playerX) & 255) < 5 || (clock & 127) == 0)
    {
        m_tongueFlags = 0;
        m_tongueRows = 1;
        m_tongueX = ((ToScreenPosition(m_x)) + 24) & 255;
    }
}

void CSixthBoss::GrowTongue()
{
    m_tongueLength = (m_tongueLength + 1) & 255;
    if ((m_tongueLength & 3) == 0)
    {
        m_tongueRows = (m_tongueRows + 1) & 255;
    }
    if (m_tongueRows < 17)
    {
        m_tongueDrawRows = m_tongueRows;
    }
    else if (m_tongueRows >= 21)
    {
        m_tongueFlags |= 128;
        m_tongueDrawRows = 0;
    }
}

int CSixthBoss::GetTongueTile(int x, int y) const
{
    static const int TILES[16][2] = {
        {108, 203}, {107, 204}, {115, 203}, {107, 211},
        {116, 203}, {108, 204}, {108, 203}, {107, 204},
        {115, 203}, {107, 211}, {116, 203}, {108, 204},
        {117, 213}, {145, 241}, {146, 242}, {147, 148}
    };
    int col = x - GetTongueX(), row = (y - 80) / 8;
    if (col < 0 || col >= 16 || y < 80 || y >= 176 || row >= m_tongueDrawRows)
    {
        return -1;
    }
    return TILES[16 - m_tongueDrawRows + row][col / 8];
}

bool CSixthBoss::TouchesTongue(int x, int y) const
{
    static const int POINTS[6][2] = {{4, 1}, {11, 1}, {2, 8}, {13, 8}, {4, 14}, {11, 14}};
    for (const auto& point : POINTS)
    {
        int tile = GetTongueTile(x + point[0], y + point[1]);
        if ((tile >= 107 && tile <= 116) || (tile >= 203 && tile <= 212))
        {
            return true;
        }
    }
    return false;
}
