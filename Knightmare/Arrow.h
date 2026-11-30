#pragma once
#include "StageData.h"

class CArrow
{
public:
    void Init(int x, int y);
    void InitWeapon(int x, int y, int weapon);
    void InitSide(const CArrow& other, int slot);
    void Update(int playerX = 120, int playerY = 135);

    void Clear()
    {
        m_bActive = m_moved = false;
        m_drawActive = false;
    }

    void Deactivate()
    {
        m_bActive = false;
    }

    bool IsActive() const
    {
        return m_bActive;
    }

    int GetWeapon() const
    {
        return m_weapon;
    }

    int GetX() const
    {
        return m_x;
    }

    int GetY() const
    {
        return m_y;
    }

    bool Hits(int left, int top, int width, int height, bool afterMove = false) const;

    bool IsPiercing() const
    {
        return WEAPON_DATA[m_weapon].piercing;
    }

    int GetBossWidth() const;
    int GetBossDamage() const;

    bool IsVisible() const
    {
        return m_drawActive;
    }

    int GetPicture() const
    {
        return m_drawWeapon * 4 + m_drawFrame;
    }

    int GetDrawX() const
    {
        return m_drawX;
    }

    int GetDrawY() const
    {
        return m_drawY;
    }

private:
    int m_fixedX = 0, m_fixedY = 0, m_weapon = 0, m_slot = 0;
    bool m_returning = false;
    bool m_bActive = false, m_moved = false;
    int m_clock = 0;
    int m_route = 1;

    int m_frame = 0;
    int m_drawWeapon = 0, m_drawFrame = 0;
    bool m_drawActive = false;
    int m_drawX = 0, m_drawY = 0;

    int m_x = 0;
    int m_y = 0;
};
