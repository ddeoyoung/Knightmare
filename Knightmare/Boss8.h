#pragma once
#include "Boss1.h"

class CEighthBoss
{
public:
    enum Phase
    {
        Inactive,
        Preparing,
        Entering,
        ChoosingTarget,
        Moving,
        Waiting,
        Flashing,
        Breaking,
        Fading,
        Finishing,
    };

    using Sprite = CFirstBoss::Sprite;

    using Satellite = CFirstBoss::Satellite;

    // 전투
    void Clear();
    void Begin(const CFirstBoss& firstBoss);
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
        return m_drawRoomReady;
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

private:
    struct Door
    {
        int state = 0, damage = 0, flags = 0, color = 15, period = 0, count = 0;
        int x = 0, y = 0, health = 20;
    };

    void UpdateSatellites(unsigned int tick, unsigned int clock, int playerX, int playerY, CArrow arrows[3], bool playerDead, bool frozen, int power);
    void UpdateDoor(Door& door, int playerX, int playerY, CArrow arrows[3], CEnemyBullet bullets[8]);

    void MakeDoors();
    void MakePieces(int kind);
    void StartDefeat(CEnemyBullet bullets[8]);

    Door m_doors[6];
    Satellite m_satellites[3];

    Sprite m_sprites[22];
    int m_frame = 0;
    int m_background = 0;
    int m_drawX = 0, m_drawY = 0, m_drawFrame = 0;
    bool m_drawRoomReady = false;
    bool m_bodyVisible = false;

    int m_opened = 0;
    int m_satSide = 0;
    int m_score = 0;
    int m_state = Inactive;
    int m_timer = 0;
    int m_wait = 0;
    bool m_roomReady = false;
    bool m_finished = false, m_playerHit = false;

    int m_x = 0;
    int m_y = 0;
    int m_vx = 0;
    int m_target = 0;
};
