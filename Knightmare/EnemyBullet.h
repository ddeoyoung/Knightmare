#pragma once
#include "GameMath.h"

class CEnemyBullet
{
public:
    void Init(int x, int y, int playerX, int playerY, int kind = 2, unsigned int stage = 0, int angleOffset = 0);

    void Clear()
    {
        m_active = m_dying = m_hitThisTick = false;
        m_animation = 0;
        m_x = 0;
        m_y = 0;
    }

    void Move();

    void Park()
    {
        m_y = ClearPositionFraction(m_y) + 224;
    }

    void Kill()
    {
        m_active = false;
        m_y = (m_y & 255) | (ToFixedPosition(224));
    }

    // 발사 방향과 충돌 확인
    static void AimVelocity(int x, int y, int playerX, int playerY, int& vx, int& vy);
    bool Hits(int left, int top) const;
    bool HitsBox(int left, int top, int width, int height) const;

    void Hit()
    {
        m_dying = true;
        m_hitThisTick = true;
        m_animation = 7;
    }

    bool IsActive() const
    {
        return m_active;
    }

    bool IsDying() const
    {
        return m_dying;
    }

    int GetKind() const
    {
        return m_kind;
    }

    int GetDirection() const
    {
        return m_direction;
    }

    int GetX() const
    {
        return ToScreenPosition(m_x);
    }

    int GetY() const;

    int GetFixedX() const
    {
        return m_x;
    }

    int GetFixedY() const
    {
        return m_y;
    }

    int GetFrame() const
    {
        if (m_dying)
        {
            if (m_animation > 0)
            {
                return m_animation - 1;
            }
            else
            {
                return 0;
            }
        }
        else if (m_kind == 12)
        {
            return ((m_animation + 1) >> 1) & 3;
        }
        else
        {
            return m_animation & 3;
        }
    }

    int GetDrawY() const
    {
        return GetY() + 1 + (m_dying && (GetFrame() == 4 || GetFrame() == 6) ? 5 : 0);
    }

private:

    static int AimAngle(int x, int y, int playerX, int playerY);

    bool m_active = false, m_dying = false, m_hitThisTick = false;
    int m_kind = 2;
    int m_direction = 0;

    int m_animation = 0;

    int m_x = 0, m_y = 0;
    int m_vx = 0, m_vy = 0;
};
