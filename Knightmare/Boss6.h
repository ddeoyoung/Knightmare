#pragma once
#include "Boss1.h"
#include "EnemyBullet.h"

class CSixthBoss
{
public:
    enum Phase
    {
        Inactive,
        Preparing,
        Entering,
        Fighting,
        Flashing,
        Breaking,
        Fading,
        Finishing,
    };

    using Sprite = CFirstBoss::Sprite;

    void Clear();

    void Begin()
    {
        Clear();
        m_state = 1;
    }

    void Init();
    void Restart();
    void Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool playerDead = false, bool frozen = false, int power = 0, bool tongueContact = false);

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

    bool WasDefeated() const
    {
        return m_defeated;
    }

    bool TouchesPlayer(int x, int y) const;

    bool HitPlayer() const
    {
        return m_playerHit;
    }

    bool TouchesTongue(int x, int y) const;

    int GetBackground() const
    {
        return m_background;
    }

    bool IsRoomReady() const
    {
        return m_roomReady;
    }

    bool HasBody() const
    {
        return m_bodyVisible;
    }

    int GetDrawX() const
    {
        return m_drawX;
    }

    int GetDrawY() const
    {
        return m_drawY;
    }

    int GetDrawFrame() const
    {
        return m_drawFrame;
    }

    const Sprite* GetSprites() const
    {
        return m_sprites;
    }

    int GetTongueTile(int x, int y) const;

    int GetTongueRows() const
    {
        return m_tongueDrawRows;
    }

    int GetTongueX() const
    {
        return m_tongueX & 248;
    }

private:
    void ChooseTarget(int playerX);
    void UpdateTongue(unsigned int clock, int playerX, bool playerDead, bool contact);
    void GrowTongue();

    void MakePieces(int kind);
    void StartDefeat(CEnemyBullet bullets[8]);

    int m_state = 0, m_timer = 0, m_deathEntry = 0;
    int m_tongueFlags = 128, m_tongueLength = 0, m_tongueRows = 0, m_tongueX = 0;
    int m_tongueDrawRows = 0;
    bool m_roomReady = false;
    bool m_finished = false;
    bool m_defeated = false;
    bool m_playerHit = false;
    int m_wait = 0;
    int m_damage = 0;
    int m_score = 0;

    bool m_bodyVisible = false;
    int m_frame = 0;
    int m_background = 0;
    int m_drawX = 0, m_drawY = 0, m_drawFrame = 0;
    Sprite m_sprites[22];

    int m_x = 0;
    int m_y = 0;
    int m_vx = 0;
    int m_target = 0;
};
