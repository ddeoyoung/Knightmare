#pragma once
#include "Boss1.h"

class CSecondBoss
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
        *this = CSecondBoss();
    }

    void Begin(const CEnemyBullet bullets[8]);
    void Init();
    void Restart();
    void Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], bool playerDead = false, int power = 0, int shieldCharge = 30);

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
        int state = 0, x = 0, y = 0, vx = 0, vy = 0;
        int targetX = 0, targetY = 0, phase = 0, pattern = 124, color = 15;
    };

    void MoveBody();

    void MoveParts(unsigned int clock);
    void SpawnPart();
    void HitParts(CArrow arrows[3], int playerX, int playerY, bool playerDead, int power, int shieldCharge);

    void MakeBody();
    void MakeParts();
    void MakePieces(int kind);
    void StartDefeat();

    int m_state = 0, m_timer = 0, m_damage = 0, m_counter = 0;
    bool m_finished = false, m_playerHit = false;
    Part m_parts[8];
    int m_score = 0;
    int m_shieldHits = 0;

    int m_x = 0, m_y = 0, m_vx = 0, m_vy = 0;

    int m_background = 0;
    Sprite m_sprites[22];
};
