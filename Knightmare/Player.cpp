#include "GameMath.h"
#include "Player.h"

static const int SPEED[5][2] = { {14, 16}, {19, 21}, {23, 26}, {28, 30}, {32, 36} };

static int MoveAxis(int position, int speed, bool negative, bool positive, int low, int high)
{
    if (negative)
    {
        position -= speed * 16;
    }
    if (positive)
    {
        position += speed * 16;
    }
    position &= 65535;
    int whole = ToScreenPosition(position);
    if (whole < low)
    {
        whole = low;
    }
    if (whole > high)
    {
        whole = high;
    }
    return SetScreenPosition(position, whole);
}

void CPlayer::Init(int x, int y, int phase)
{
    m_exitStep = -1;
    m_exitAngle = m_exitVX = m_exitVY = 0;
    m_exitFinished = m_exitVisible = false;
    m_x = x;
    m_y = y;
    m_phase = phase;
    m_speedLevel = m_weapon = 0;
    m_powerMode = m_powerAmmo = m_powerTick = m_shieldCharge = 0;
    m_drawPower = m_drawAmmo = m_drawCharge = 0;
    m_deathTick = -1;
    m_fireTick = -1;
    m_bPrevFire = false;
    m_bFireReady = false;
    m_drawReady = true;
    CaptureDrawState();
}

void CPlayer::Update(const InputState& input, unsigned int clock)
{
    if (IsExiting())
    {
        UpdateExit(clock);
        return;
    }
    m_drawReady = !IsDead();
    if (IsDead())
    {
        ++m_deathTick;
        return;
    }

    bool firePressed = input.firePressed || (input.fire && !m_bPrevFire);
    m_bPrevFire = input.fire;
    m_bFireReady = false;

    int level = m_powerMode == PowerContact ? 4 : m_speedLevel;
    int vertical = SPEED[level][0];
    int horizontal = SPEED[level][1];
    bool moveY = input.up || input.down;
    bool moveX = input.left || input.right;

    if (!moveX && !moveY)
    {
        m_x = ClearPositionFraction(m_x);
        m_y = ClearPositionFraction(m_y);
        m_phase += vertical * 8;
    }
    if (moveY)
    {
        m_y = MoveAxis(m_y, vertical, input.up, input.down, 32, 159);
        if (!moveX)
        {
            m_phase += vertical * 16;
        }
    }
    if (moveX)
    {
        m_x = MoveAxis(m_x, horizontal, input.left, input.right, 3, 239);
        m_phase += horizontal * 16;
    }
    m_phase = WrapPosition(m_phase);

    if (m_powerMode >= 2 && --m_powerTick == 0)
    {
        m_powerTick = 20;
        m_powerAmmo = (m_powerAmmo + 99) % 100;
        if (m_powerAmmo == 0)
        {
            m_powerMode = m_shieldCharge > 0 ? 1 : 0;
        }
    }
    if (m_fireTick >= 0)
    {
        ++m_fireTick;
        m_bFireReady = m_fireTick == 4;
        if (m_fireTick >= 6)
        {
            m_fireTick = -1;

            m_drawReady = false;
        }
    }
    else if (firePressed && m_powerMode != PowerContact)
    {
        m_fireTick = 0;
    }
}

void CPlayer::BeginExit()
{
    m_exitStep = 0;
    m_exitVisible = true;
    CancelFire();
}

void CPlayer::UpdateExit(unsigned int clock)
{
    if (m_exitStep == 0)
    {
        static const unsigned int TANGENT[] = {
        10421, 5209, 3469, 2598, 2075, 1725, 1475, 1286,
        1139, 1021, 925, 843, 774, 715, 663, 618,
        577, 541, 508, 478, 451, 427, 404, 383,
        363, 345, 328, 311, 296, 282, 268, 255,
        243, 232, 220, 210, 199, 189, 180, 171,
        162, 153, 145, 136, 128, 121, 113, 106,
        98, 91, 84, 77, 70, 64, 57, 50,
        44, 37, 31, 25, 18, 12, 6, 0,
        };
        static const int COSINE[] = {
        255, 255, 255, 255, 254, 254, 253, 252,
        251, 249, 248, 246, 244, 243, 241, 238,
        236, 234, 231, 228, 225, 222, 220, 217,
        212, 209, 205, 201, 197, 193, 189, 185,
        181, 176, 171, 167, 162, 157, 152, 147,
        142, 136, 131, 126, 120, 115, 105, 103,
        97, 92, 86, 80, 74, 68, 62, 56,
        46, 43, 47, 31, 25, 18, 12, 6,
        1,
        };
        int dx = 120 - GetX();
        int distance = dx < 0 ? -dx : dx;
        unsigned int ratio = distance == 0 ? 65535 : ((GetY() - 32) & 255) * 256 / distance;
        int angle = 64;
        for (unsigned int tangent : TANGENT)
        {
            if (tangent < ratio)
            {
                break;
            }
            --angle;
        }
        m_exitAngle = dx < 0 ? 128 - angle : angle;
        m_exitVY = -COSINE[64 - angle];
        m_exitVX = COSINE[angle] * (dx < 0 ? -1 : 1);
        if (m_exitAngle < 5 || m_exitAngle >= 123)
        {
            m_exitAngle = 0;
            m_exitVY = 0;
        }
        m_exitStep = 1;
        m_exitVisible = false;
        return;
    }
    m_x = WrapPosition(m_x + m_exitVX);
    m_y = WrapPosition(m_y + m_exitVY);
    m_drawPower = m_powerMode;
    m_drawAmmo = m_powerAmmo;
    m_drawCharge = m_shieldCharge;
    m_drawX = GetX();
    m_drawY = GetY();
    m_drawFrame = (clock >> 4) & 1;
    m_drawOffset = GetYOffset();
    m_exitVisible = true;
    if (m_exitStep == 1)
    {
        if (GetY() < 32 || ((m_exitAngle & 127) == 0 && GetX() == 120))
        {
            m_exitStep = 2;
            m_exitVX = 0;
            m_exitVY = -176;
        }
    }
    else if (GetY() < 5)
    {
        m_exitFinished = true;
    }
}

void CPlayer::ApplyPower(int effect)
{
    if (effect == 1)
    {
        if (m_speedLevel < 4)
        {
            ++m_speedLevel;
        }
    }
    else if (effect >= 2)
    {
        m_powerMode = effect - 1;
        if (m_powerMode == PowerShield)
        {
            m_shieldCharge = 30;
        }
        else
        {
            m_powerTick = 20;
            m_powerAmmo = 45;
        }
    }
}

void CPlayer::ApplyWeapon(int weapon)
{
    if (weapon != WeaponArrow)
    {
        int currentBaseWeapon = m_weapon - m_weapon % 2;
        if (currentBaseWeapon == weapon)
        {
            m_weapon = weapon + 1;
        }
        else
        {
            m_weapon = weapon;
        }
    }
}

void CPlayer::CopyPower(const CPlayer& other)
{
    m_speedLevel = other.m_speedLevel;
    m_weapon = other.m_weapon;
    m_powerMode = other.m_powerMode;
    m_powerTick = other.m_powerTick;
    m_powerAmmo = other.m_powerAmmo;
    m_shieldCharge = other.m_shieldCharge;
}

void CPlayer::BlockBullet(int kind)
{
    DamageShield(kind < 7 ? 1 : 4);
}

void CPlayer::DamageShield(int damage)
{
    m_shieldCharge -= damage;
    if (m_shieldCharge < 0)
    {
        m_shieldCharge = 0;
        m_powerMode = 0;
    }
}

int CPlayer::GetPowerPicture(unsigned int clock) const
{
    if (m_drawPower == PowerNone)
    {
        return -1;
    }
    int shield;
    if (m_drawCharge >= 10)
    {
        shield = 0;
    }
    else if (m_drawCharge >= 5)
    {
        shield = 1;
    }
    else
    {
        shield = 2;
    }
    if (IsDead() && m_deathTick > 0 && m_deathTick < 64)
    {
        int base;
        if (m_drawPower == PowerShield)
        {
            base = 6 + shield * 2;
        }
        else if (m_drawPower == PowerInvisible)
        {
            base = 12;
        }
        else
        {
            base = 14;
        }
        return base + (((144 - m_deathTick) & 4) != 0);
    }
    if (m_drawPower == PowerShield)
    {
        return shield;
    }
    if (m_drawPower == PowerInvisible)
    {
        return m_drawAmmo < 12 && (clock & 8) != 0 ? -1 : 3;
    }
    return m_drawAmmo < 12 && (clock & 4) != 0 ? 5 : 4;
}

void CPlayer::Kill()
{
    if (m_invincible)
    {
        return;
    }
    if (IsDead())
    {
        return;
    }
    m_deathTick = 0;
    CancelFire();
}

int CPlayer::GetDeathFrame() const
{
    if (m_deathTick < 1)
    {
        return 0;
    }
    if (m_deathTick <= 63)
    {
        return ((m_deathTick - 1) / 4) & 1;
    }
    if (m_deathTick <= 103)
    {
        return 2 + (m_deathTick - 64) / 8;
    }
    return 7;
}

void CPlayer::CaptureDrawState()
{
    if (!m_drawReady)
    {
        return;
    }
    m_drawPower = m_powerMode;
    m_drawAmmo = m_powerAmmo;
    m_drawCharge = m_shieldCharge;
    m_drawX = GetX();
    m_drawY = GetY();
    m_drawFrame = GetFrame();
    m_drawOffset = GetYOffset();
}
