#pragma once
#include "Boss1.h"

class CFourthBoss
{
public:
    enum Phase
    {
        Inactive,
        Preparing,
        Entering,
        StartingFight,
        Fighting,
        Flashing,
        Breaking,
        Fading,
        Finishing,
    };

    using Sprite = CFirstBoss::Sprite;

    void Clear()
    {
        *this = CFourthBoss();
    }

    void Begin(const CEnemyBullet bullets[8]);
    void Init();
    void Restart();
    void Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], bool playerDead = false, int power = 0, int shieldCharge = 30);

    // 전투 상태
    bool IsActive() const
    {
        return m_state != 0;
    }

    bool IsFinished() const
    {
        return m_finished;
    }

    int GetState() const
    {
        return m_state;
    }

    int GetScore() const
    {
        return m_score;
    }

    bool TouchesPlayer(int x, int y) const;

    bool HitPlayer() const
    {
        return m_playerHit;
    }

    int GetBackground() const
    {
        return m_background;
    }

    const Sprite* GetSprites() const
    {
        return m_sprites;
    }

    int GetShieldHits() const
    {
        return m_shieldHits;
    }

private:
    struct Part
    {
        int state = 0, kind = 11, x = 0, y = 0, vx = 0, vy = 0;
        int count = 0, pattern = 132;
    };

    void MoveBody();

    void SpawnPart(int playerX, int playerY);
    void UpdateParts(unsigned int clock, int playerX, int playerY, bool playerDead, int power, int shieldCharge);

    void MakeBody();
    void MakeParts();
    void MakePieces(int kind);
    void StartDefeat();

    int m_state = 0, m_timer = 0, m_damage = 0;
    Part m_parts[8];
    unsigned int m_random = 1;
    int m_shieldHits = 0;
    bool m_playerHit = false;
    bool m_finished = false;
    int m_score = 0;

    int m_x = 0, m_y = 0, m_vx = 0, m_vy = 0;

    int m_background = 0;
    Sprite m_sprites[22];
};
