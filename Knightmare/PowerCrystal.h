#pragma once
#include "Arrow.h"

class CPowerCrystal
{
public:
    struct Sprite
    {
        int x = 0, y = 224, pattern = 0, color = 0;
    };

    void Init();
    void Update(unsigned int clock, unsigned int row, int playerX, int playerY, bool playerDead, bool boss, unsigned int stage = 0, int weapon = 0);
    bool Hit(CArrow& arrow);

    int GetPickup() const
    {
        return m_pickup;
    }

    int GetWeaponPickup() const
    {
        return m_weaponPickup;
    }

    int GetScore() const
    {
        return m_score;
    }

    const Sprite* GetSprites() const
    {
        return m_sprites;
    }

private:
    void Clear();

    int m_state = 0;
    int m_pickup = -1, m_weaponPickup = -1, m_score = 0, m_kind = 1;
    int m_center = 0;
    int m_angle = 64;
    int m_step = 0;
    int m_x = 0;
    int m_y = 224 * 256;
    int m_vy = 159;

    int m_frame = 0;
    Sprite m_sprites[2];
};
