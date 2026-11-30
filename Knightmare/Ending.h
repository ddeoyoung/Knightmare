#pragma once
#include "GameMath.h"

class CEnding
{
public:
    void Clear()
    {
        *this = CEnding();
    }

    void Begin(int x, int y, int phase, int frame, bool pushDown);
    void Update(unsigned int clock, unsigned int delay);

    bool IsFinished() const
    {
        return m_finished;
    }

    int GetStep() const
    {
        return m_step;
    }

    int GetHeroX() const
    {
        return ToScreenPosition(m_heroX);
    }

    int GetHeroY() const
    {
        return ToScreenPosition(m_heroY);
    }

    int GetHeroFrame() const
    {
        return m_frame;
    }

    int GetHeroOffset() const
    {
        return ((m_phase >> 8) & 12) == 12 ? -1 : 0;
    }

    int GetPrincessY() const
    {
        return ToScreenPosition(m_princessY);
    }

    int GetWipe() const
    {
        return m_wipe;
    }

    bool HasSprites() const
    {
        return m_spritesVisible;
    }

private:
    int m_step = 0;
    bool m_pushDown = false;

    int m_wait = 0;
    int m_wipe = 0;
    bool m_spritesVisible = false;
    bool m_finished = false;
    int m_heroX = 0, m_heroY = 0, m_princessY = 0;
    int m_phase = 0, m_frame = 0;
};
