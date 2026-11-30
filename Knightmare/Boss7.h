#pragma once
#include "Boss1.h"
#include "Enemy.h"

class CSeventhBoss
{
public:
    enum Phase
    {
        Inactive,
        Preparing,
        WaitingForRoom,
        Fighting,
        Flashing,
        Breaking,
        Fading,
        Finishing,
    };

    using Sprite = CFirstBoss::Sprite;

    void Clear();
    void Begin(const CEnemy enemies[7]);
    void Init();
    void Restart();
    void Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool playerDead = false, int power = 0, bool frozen = false, unsigned int scrollRow = 216);

    // 전투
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

    // 화면
    int GetBackground() const
    {
        return m_background;
    }

    const Sprite* GetSprites() const
    {
        return m_sprites;
    }

private:
    struct Part
    {
        int state = 0, x = 0, y = 0, vx = 0, vy = 0;
        int frame = 0, count = 0, clock = 0, health = 0, fireCount = 0;
    };

    void AimBody(int playerX, int playerY);

    void UpdateChild(Part& part, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool& playerDead, int power, bool frozen);
    void MovePart(Part& part, unsigned int clock);

    void MakeBody(unsigned int clock);
    void MakeChildPictures();
    void MakePieces(int kind);
    void StartDefeat(CEnemyBullet bullets[8]);

    Part m_body, m_children[5];

    Sprite m_sprites[22];
    int m_background = 0;

    int m_state = Inactive;
    int m_timer = 0;
    int m_damage = 0;
    int m_score = 0;
    bool m_finished = false, m_playerHit = false;
};
