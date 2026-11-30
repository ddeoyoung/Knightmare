#pragma once
#include "Arrow.h"
#include "EnemyBullet.h"

class CFirstBoss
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

    struct Sprite
    {
        int x = 0, y = 224, pattern = 0, color = 0;
    };

    struct Satellite
    {
        int state = 0, x = 0, y = 0, vx = 0, vy = 0;
        int targetY = 0, targetPart = 0, frame = 0, count = 0, clock = 0, health = 1;
    };

    void Clear(bool keepSatellites = false);

    void Begin()
    {
        Clear(true);
        m_state = 1;
    }

    void Init();
    void Restart();
    void Update(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8], bool playerDead = false, bool frozen = false, int power = 0);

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

    const Satellite* GetSatellites() const
    {
        return m_satellites;
    }

    void SetSatellites(const Satellite satellites[3]);

private:
    void ChooseTarget(int playerX);

    void UpdateSatellites(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], bool playerDead, bool frozen, int power);

    void MakePieces(int kind);
    void StartDefeat(CEnemyBullet bullets[8]);

    int m_state = 0, m_timer = 0, m_deathEntry = 0;
    int m_satSide = 0;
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

    // 보스 옆 보조 물체
    Satellite m_satellites[3];
};
