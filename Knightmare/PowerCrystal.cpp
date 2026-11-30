#include "GameMath.h"
#include "PowerCrystal.h"

void CPowerCrystal::Clear()
{
    m_state = 0;
    m_x = 0;
    m_y = 224 * 256;
    m_vy = 159;
    m_center = 0;
    m_angle = 64;
    m_step = m_frame = 0;
}

void CPowerCrystal::Init()
{
    Clear();
    m_pickup = m_weaponPickup = -1;
    m_score = 0;
    for (Sprite& sprite : m_sprites)
    {
        sprite = {};
    }
}

bool CPowerCrystal::Hit(CArrow& arrow)
{
    if (m_state != 1 || !arrow.Hits(ToScreenPosition(m_x), ToScreenPosition(m_y), 16, 16, true))
    {
        return false;
    }
    arrow.Deactivate();
    m_state = 2;
    return true;
}

void CPowerCrystal::Update(unsigned int clock, unsigned int row, int playerX, int playerY, bool playerDead, bool boss, unsigned int stage, int weapon)
{
    m_pickup = m_weaponPickup = -1;
    m_score = 0;
    if (m_state == 0)
    {
        for (Sprite& sprite : m_sprites)
        {
            sprite.y = 224;
        }
        m_y = SetScreenPosition(m_y, 224);
        if (boss)
        {
            return;
        }
        const CrystalSpawnData* spawns = stage >= 5 ? LATE_CRYSTAL_SPAWNS : CRYSTAL_SPAWNS;
        int count = stage >= 5 ? 13 : 9;
        for (int i = 0; i < count; ++i)
        {
            if (row < spawns[i].row || row >= spawns[i].row + 2)
            {
                continue;
            }
            Clear();
            m_state = 1;
            m_kind = spawns[i].type;
            if (playerX < 40)
            {
                m_center = 40;
            }
            else if (playerX >= 208)
            {
                m_center = 208;
            }
            else
            {
                m_center = playerX;
            }
            break;
        }
        return;
    }
    static const int BACK[] = {1, 1, 1, 5, 7, 15, 6};
    static const int FRONT[] = {15, 1, 15, 4};

    int x = ToScreenPosition(m_x), y = ToScreenPosition(m_y);

    m_sprites[0] = {(x + 5) & 255, (y + 3) & 255, 56, FRONT[(clock >> 2) & 3]};
    m_sprites[1] = {x, y, 148, m_kind ? BACK[m_frame] : 1};

    static const int WEAPONS[] = {0, 0, 0, 2, 8, 6, 4, 10};
    if (!m_kind)
    {
        static const int ICONS[][3] = {
            {0, 0, 148}, {0, 0, 148}, {1, 2, 16}, {1, 2, 16},
            {0, 5, 24}, {1, 1, 64}, {3, 6, 28}, {3, 6, 28},
            {0, 0, 52}, {0, 0, 52}, {1, 4, 20}, {1, 4, 20},
        };
        int icon = WEAPONS[m_frame];
        if ((weapon & ~1) == icon)
        {
            ++icon;
        }
        m_sprites[0].x = (x + ICONS[icon][1]) & 255;
        m_sprites[0].y = (y + ICONS[icon][0]) & 255;
        m_sprites[0].pattern = ICONS[icon][2];
    }
    if (!playerDead && x <= playerX + 14 && x + 16 >= playerX && y <= playerY + 14 && y + 16 >= playerY)
    {
        int effect;
        if (m_kind)
        {
            if (m_frame < 3)
            {
                effect = 0;
            }
            else
            {
                effect = m_frame - 2;
            }
        }
        else
        {
            effect = WEAPONS[m_frame];
        }
        if (m_kind)
        {
            m_pickup = effect;
        }
        else
        {
            m_weaponPickup = effect;
        }
        m_score = effect == 0 ? 1000 : 200;
        Clear();
        return;
    }
    if (m_state == 2)
    {
        m_frame = (m_frame + 1) % (m_kind ? 7 : 8);
        if (m_step < (m_kind ? 1 : 3))
        {
            m_step = m_frame >> 2;
        }
    }
    m_state = 1;
    m_angle = (m_angle + m_step) & 255;

    static const int COSINE[] = {
        255, 255, 255, 255, 254, 254, 253, 252,
        251, 249, 248, 246, 244, 243, 241, 238,
        236, 234, 231, 228, 225, 222, 220, 217,
        212, 209, 205, 201, 197, 193, 189, 185,
        181, 176, 171, 167, 162, 157, 152, 147,
        142, 136, 131, 126, 120, 115, 105, 103,
        97, 92, 86, 80, 74, 68, 62, 56,
        46, 43, 47, 31, 25, 18, 12, 6,
        1,
    };

    int k;
    if (m_angle <= 64)
    {
        k = m_angle;
    }
    else if (m_angle < 128)
    {
        k = 128 - m_angle;
    }
    else if (m_angle < 192)
    {
        k = m_angle - 128;
    }
    else
    {
        k = 256 - m_angle;
    }
    int vx = COSINE[k] * (m_angle > 64 && m_angle < 192 ? -1 : 1);

    m_x = WrapPosition(m_center * 256 + vx * 32);
    m_y = WrapPosition(m_y + m_vy);

    y = ToScreenPosition(m_y);

    if (y >= 168 && y < 216)
    {
        Clear();
    }
}
