#include "GameMath.h"
#include "Arrow.h"
#include "StageData.h"

void CArrow::Init(int x, int y)
{
    m_x = x;
    m_y = y;
    m_fixedX = WrapPosition(x * 256);
    m_fixedY = WrapPosition(y * 256);
    m_weapon = m_slot = m_frame = m_clock = 0;
    m_route = 1;
    m_returning = false;
    m_bActive = true;
    m_moved = false;
}

void CArrow::InitWeapon(int x, int y, int weapon)
{

    int fractionX = m_fixedX & 255, fractionY = m_fixedY & 255;
    Init(x + WEAPON_DATA[weapon].spawnOffset, y - 8);
    m_fixedX |= fractionX;
    m_fixedY |= fractionY;
    m_weapon = weapon;
    m_slot = 0;
}

void CArrow::InitSide(const CArrow& other, int slot)
{
    CArrow picture = *this;
    *this = other;
    m_drawActive = picture.m_drawActive;
    m_drawX = picture.m_drawX;
    m_drawY = picture.m_drawY;
    m_drawWeapon = picture.m_drawWeapon;
    m_drawFrame = picture.m_drawFrame;
    m_slot = slot;
    if (m_weapon == WeaponFireUpgraded)
    {
        m_fixedY = WrapPosition(m_fixedY + 16 * 256);
        m_fixedX = WrapPosition(m_fixedX + (slot == 1 ? -16 : 16) * 256);
        m_x = ToScreenPosition(m_fixedX);
        m_y = ToScreenPosition(m_fixedY);
    }
}

void CArrow::Update(int playerX, int playerY)
{
    m_moved = m_bActive;
    if (m_bActive)
    {
        int step;
        if (m_weapon == WeaponTwin)
        {
            step = -2432;
        }
        else if (m_weapon == WeaponSword)
        {
            step = -2304;
        }
        else
        {
            step = -2048;
        }
        if (m_weapon == WeaponFire && m_slot != 0)
        {
            m_fixedX = WrapPosition(m_fixedX + (m_slot == 1 ? -768 : 768));
            if ((((ToScreenPosition(m_fixedX)) + 9) & 255) < 9)
            {
                m_bActive = false;
            }
            step = -1881;
        }
        else if ((m_weapon >> 1) == 3)
        {
            static const int ROUTE[] = {254, 12, 12, 11, 11, 10, 10, 9, 9, 9, 9, 8,
                8, 8, 7, 7, 6, 6, 5, 4, 3, 2, 1, 255};
            m_clock = (m_clock + 1) & 255;
            m_frame = (m_clock >> 2) & 3;
            m_fixedX = (playerX * 256) | (m_fixedX & 255);
            step = ROUTE[m_route] * (m_returning ? 128 : -128);
            m_route += m_returning ? -1 : 1;
            if (ROUTE[m_route] == 255)
            {
                m_route -= 2;
                m_returning = true;
            }
            else if (ROUTE[m_route] == 254)
            {
                ++m_route;
            }
        }
        m_fixedY = WrapPosition(m_fixedY + step);
        int y = ToScreenPosition(m_fixedY);
        if ((m_weapon >> 1) == 3)
        {
            if (((playerY + 8 - y) & 255) < 10)
            {
                m_bActive = false;
            }
        }
        else if (((y - 229) & 255) < 10)
        {
            m_bActive = false;
        }
        m_x = ToScreenPosition(m_fixedX);
        m_y = y > 224 ? y - 256 : y;
    }
    m_drawActive = m_bActive && (ToScreenPosition(m_fixedY)) != 208;
    m_drawX = m_x;
    m_drawY = m_y;
    m_drawWeapon = m_weapon;
    m_drawFrame = m_frame;
}

bool CArrow::Hits(int left, int top, int width, int height, bool afterMove) const
{


    return (m_bActive || (afterMove && m_moved)) && ((m_x + WEAPON_DATA[m_weapon].hitWidth - left) & 255) <= width + WEAPON_DATA[m_weapon].hitWidth && ((m_y + WEAPON_DATA[m_weapon].hitHeight - top) & 255) <= height + WEAPON_DATA[m_weapon].hitHeight;
}

int CArrow::GetBossWidth() const
{

    return WEAPON_DATA[m_weapon].bossWidth;
}

int CArrow::GetBossDamage() const
{
    return WEAPON_DATA[m_weapon].bossDamage;
}
