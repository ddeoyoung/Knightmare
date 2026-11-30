#pragma once
#include "Boss1.h"

class CThirdBoss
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
        *this = CThirdBoss();
    }

    void Begin()
    {
        Clear();
        m_state = 1;
    }

    void Init();
    void Restart();
    void Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8]);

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

    int GetBackground() const
    {
        return m_background;
    }

    const Sprite* GetSprites() const
    {
        return m_sprites;
    }

private:
    void MoveBody();

    void MakeBody();
    void MakePieces(int kind);
    void StartDefeat(CEnemyBullet bullets[8]);

    int m_state = 0, m_timer = 0, m_damage = 0;
    bool m_finished = false;
    int m_closed = 0;
    int m_score = 0;

    int m_x = 0, m_y = 0, m_vx = 0, m_vy = 0;

    int m_animation = 0;
    int m_background = 0;
    Sprite m_sprites[22];
};
