#include "GameMath.h"
#include "Ending.h"

void CEnding::Begin(int x, int y, int phase, int frame, bool pushDown)
{
    m_step = m_wait = m_wipe = 0;
    m_heroX = x;
    m_heroY = y;
    m_phase = phase;
    m_frame = frame;
    m_pushDown = pushDown;
    m_spritesVisible = m_finished = false;
}

void CEnding::Update(unsigned int clock, unsigned int delay)
{
    if (m_step == 0)
    {
        if (delay == 0)
        {
            m_step = 1;
            m_wait = 180;
        }
    }
    else if (m_step == 1)
    {
        if (--m_wait == 0)
        {
            m_heroX = SetScreenPosition(m_heroX, 120);
            m_heroY = SetScreenPosition(m_heroY, m_pushDown ? 159 : 151);
            m_princessY &= 255;
            m_step = 2;
        }
    }
    else if (m_step == 2)
    {
        m_spritesVisible = true;
        m_princessY = WrapPosition(m_princessY + 112);
        if ((ToScreenPosition(m_princessY)) >= 72)
        {
            m_step = 3;
        }
    }
    else if (m_step == 3)
    {
        m_heroY = WrapPosition(m_heroY - 160);
        m_frame = (clock >> 4) & 1;
        if ((ToScreenPosition(m_heroY)) < 91)
        {
            m_step = 4;
            m_wait = 120;
        }
    }
    else if (m_step == 4)
    {
        if (--m_wait == 0)
        {
            m_step = 5;
        }
    }
    else if (m_step == 5)
    {
        if ((clock & 1) == 0)
        {
            if (m_wipe < 13)
            {
                ++m_wipe;
            }
            else
            {
                m_step = 6;
                m_wait = 256;
            }
        }
    }
    else if (m_step == 6)
    {
        if (--m_wait == 0)
        {
            m_step = 7;
        }
    }
    else
    {
        m_finished = true;
    }
}
