#include "GameMath.h"
#include "EnemyBullet.h"

static const unsigned char COSINE[] = {
    255, 255, 255, 255, 254, 254, 253, 252, 251, 249, 248, 246, 244, 243, 241, 238,
    236, 234, 231, 228, 225, 222, 220, 217, 212, 209, 205, 201, 197, 193, 189, 185,
    181, 176, 171, 167, 162, 157, 152, 147, 142, 136, 131, 126, 120, 115, 105, 103,
    97, 92, 86, 80, 74, 68, 62, 56, 46, 43, 47, 31, 25, 18, 12, 6,
    1,
};
static const unsigned char REMAINDER[] = {
    128, 127, 127, 127, 127, 127, 126, 126, 125, 124, 124, 123, 116, 121, 120, 119,
    117, 116, 115, 113, 112, 110, 109, 107, 105, 103, 102, 100, 98, 95, 93, 91,
    89, 87, 84, 82, 79, 77, 74, 72, 69, 66, 64, 61, 58, 55, 52, 49,
    46, 43, 40, 37, 34, 31, 28, 25, 22, 19, 15, 12, 9, 6, 3, 1,
    0,
};

int CEnemyBullet::AimAngle(int x, int y, int playerX, int playerY)
{
    int targetX = (playerX + 16) & 255;
    int targetY = (playerY + 16) & 255;
    int bulletY = y & 255;
    int dx = targetX - x;
    int dy = targetY - bulletY;
    int down = dy >= 0 ? 1 : 0;
    int left = dx < 0 ? 1 : 0;
    int quadrant = down + left;

    if (quadrant == 1 && down != 0)
    {
        quadrant = 3;
    }
    if (dy < 0)
    {
        dy = -dy;
    }
    if (dx < 0)
    {
        dx = -dx;
    }

    int ratio = dx == 0 ? 65535 : dy * 256 / dx;
    static const unsigned int TANGENT[] = {1270, 614, 381, 255, 170, 105, 50, 0};
    int angle = 64;

    for (unsigned int value : TANGENT)
    {
        if ((int)value < ratio)
        {
            break;
        }
        angle -= 8;
    }
    if (quadrant == 1)
    {
        angle = 128 - angle;
    }
    else if (quadrant == 2)
    {
        angle = 128 + angle;
    }
    else if (quadrant == 3)
    {
        angle = (-angle) & 255;
    }

    return angle;
}

void CEnemyBullet::AimVelocity(int x, int y, int playerX, int playerY, int& vx, int& vy)
{
    int angle = AimAngle(x, y, playerX, playerY);
    int q = 0;
    int k = angle;
    if (angle > 64)
    {
        q = 1;
        if (angle < 128)
        {
            k = 128 - angle;
        }
        else
        {
            q = 2;
            k = angle - 128;
            if (angle >= 192)
            {
                q = 3;
                k = (-angle) & 255;
            }
        }
    }
    vy = COSINE[64 - k] * (q < 2 ? -1 : 1);
    vx = COSINE[k] * (q == 1 || q == 2 ? -1 : 1);
}

void CEnemyBullet::Init(int x, int y, int playerX, int playerY, int kind, unsigned int stage, int angleOffset)
{
    int angle = (AimAngle(x, y, playerX, playerY) + angleOffset) & 255;
    m_direction = angle >> 4;
    int q = 0;
    int k = angle;
    if (angle > 64)
    {
        q = 1;
        if (angle < 128)
        {
            k = 128 - angle;
        }
        else
        {
            q = 2;
            k = angle - 128;
            if (angle >= 192)
            {
                q = 3;
                k = (-angle) & 255;
            }
        }
    }
    int speed;
    if (kind == 8 || kind == 10 || kind == 13 || kind == 14)
    {
        speed = 4;
    }
    else if (kind == 4 || kind == 5)
    {
        if (stage >= 4)
        {
            speed = 4;
        }
        else
        {
            speed = 3;
        }
    }
    else if (kind == 1)
    {
        if (stage >= 4)
        {
            speed = 4;
        }
        else
        {
            speed = 3;
        }
    }
    else if (kind == 2 && stage >= 4)
    {
        speed = 3;
    }
    else
    {
        speed = 2;
    }
    bool remainder;
    if (kind == 1 || kind == 4 || kind == 5 || kind == 8 || kind == 10 || kind == 13 || kind == 14)
    {
        remainder = false;
    }
    else if (kind == 2)
    {
        remainder = stage < 4;
    }
    else
    {
        remainder = stage >= 4;
    }
    m_vy = COSINE[64 - k] * (q < 2 ? -speed : speed);
    m_vx = COSINE[k] * (q == 1 || q == 2 ? -speed : speed);
    if (remainder)
    {
        m_vx += REMAINDER[64 - k];
    }
    if (kind == 7)
    {
        static const int VELOCITY[6][2] = {
            {-768, 0}, {-384, -448}, {384, -448},
            {768, 0}, {384, 448}, {-384, 448}
        };
        m_vy = VELOCITY[angleOffset][0];
        m_vx = VELOCITY[angleOffset][1];
    }
    if (kind == 12)
    {
        m_vx = 0;
        m_vy = 768;
    }
    m_y = SetScreenPosition(m_y, y & 255);
    m_x = SetScreenPosition(m_x, x);
    m_kind = kind;
    m_active = true;
    m_dying = m_hitThisTick = false;
}

int CEnemyBullet::GetY() const
{
    int y = ToScreenPosition(m_y);
    return y >= 232 ? y - 256 : y;
}

void CEnemyBullet::Move()
{
    if (m_dying && !m_hitThisTick)
    {
        m_animation = (m_animation + 255) & 255;
        if (m_animation == 255)
        {
            Kill();
        }
        return;
    }
    if ((m_kind == 6 || m_kind == 12) && !m_hitThisTick)
    {
        m_animation = (m_animation + 1) & 255;
    }
    m_hitThisTick = false;
    m_y = WrapPosition(m_y + m_vy);
    int y = ToScreenPosition(m_y);
    if (y >= 168 && y < 232)
    {
        Kill();
        return;
    }
    m_x = WrapPosition(m_x + m_vx);
    if (GetX() < 8 || GetX() >= 248)
    {
        Kill();
    }
}

bool CEnemyBullet::Hits(int left, int top) const
{
    return HitsBox(left, top, 10, 10);
}

bool CEnemyBullet::HitsBox(int left, int top, int width, int height) const
{
    int bulletWidth = 2;
    int bulletHeight = 3;
    if (m_kind == 13 || m_kind == 14)
    {
        bulletWidth = bulletHeight = 8;
    }
    else if (m_kind == 12)
    {
        bulletWidth = bulletHeight = 12;
    }
    else if (m_kind == 6)
    {
        bulletWidth = bulletHeight = 10;
    }
    else if (m_kind == 1 || m_kind == 4 || m_kind == 5 || m_kind == 8 || m_kind == 10)
    {
        bulletWidth = bulletHeight = 8;
    }
    else if (m_kind == 3 || m_kind == 7)
    {
        bulletWidth = bulletHeight = 4;
    }
    return m_active && !m_dying && GetX() <= left + width && GetX() + bulletWidth >= left && GetY() <= top + height && GetY() + bulletHeight >= top;
}
