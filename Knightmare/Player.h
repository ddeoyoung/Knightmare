#pragma once
#include "StageData.h"
#include "GameMath.h"

struct InputState
{
    bool left = false, right = false, up = false, down = false, fire = false;
    bool firePressed = false;
};

class CPlayer
{
public:
    void Init(int x = 120 * 256, int y = 135 * 256, int phase = 0);
    void Update(const InputState& input, unsigned int clock = 0);

    void SetPosition(int x, int y)
    {
        m_x = x;
        m_y = y;
    }

    void SetSpeedLevel(int level)
    {
        m_speedLevel = level;
    }

    int GetX() const
    {
        return ToScreenPosition(m_x);
    }

    int GetY() const
    {
        return ToScreenPosition(m_y);
    }

    int GetFixedX() const
    {
        return m_x;
    }

    int GetFixedY() const
    {
        return m_y;
    }

    int GetPhase() const
    {
        return m_phase;
    }

    int GetFrame() const
    {
        return (m_phase >> 11) & 1;
    }

    int GetYOffset() const
    {
        return ((m_phase >> 8) & 12) == 12 ? -1 : 0;
    }

    // 공격
    void ApplyWeapon(int weapon);

    int GetWeapon() const
    {
        return m_weapon;
    }

    void ApplyPower(int effect);
    void CopyPower(const CPlayer& other);
    void BlockBullet(int kind);
    void DamageShield(int damage);

    int GetShieldCharge() const
    {
        return m_shieldCharge;
    }

    int GetPowerAmmo() const
    {
        return m_powerAmmo;
    }

    int GetPowerMode() const
    {
        return m_powerMode;
    }

    void CancelFire()
    {
        m_fireTick = -1;
        m_bFireReady = false;
        m_drawReady = false;
    }

    bool ShouldFire() const
    {
        return m_bFireReady;
    }

    void Kill();

    bool IsDead() const
    {
        return m_deathTick >= 0;
    }

    bool IsDeathFinished() const
    {
        return m_deathTick >= 144;
    }

    int GetDeathTick() const
    {
        return m_deathTick;
    }

    int GetDeathFrame() const;
    void BeginExit();

    bool IsExiting() const
    {
        return m_exitStep >= 0;
    }

    bool IsExitFinished() const
    {
        return m_exitFinished;
    }

    bool IsExitVisible() const
    {
        return m_exitVisible;
    }

    int GetExitStep() const
    {
        return m_exitStep;
    }

    void CaptureDrawState();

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

    int GetDrawOffset() const
    {
        return m_drawOffset;
    }

    int GetPowerPicture(unsigned int clock) const;

    int GetDrawPowerMode() const
    {
        return m_drawPower;
    }

    void SetInvincible(bool enabled)
    {
        m_invincible = enabled;
    }

    bool IsInvincible() const
    {
        return m_invincible;
    }

private:
    void UpdateExit(unsigned int clock);

    int m_exitStep = -1;
    int m_exitAngle = 0, m_exitVX = 0, m_exitVY = 0;
    bool m_exitFinished = false, m_exitVisible = false;
    int m_x = 120 * 256;
    int m_y = 135 * 256;
    int m_phase = 0;
    int m_speedLevel = 0;

    int m_weapon = 0;
    int m_powerMode = 0, m_powerAmmo = 0, m_powerTick = 0, m_shieldCharge = 0;
    int m_fireTick = -1;
    int m_deathTick = -1;
    bool m_bPrevFire = false;
    bool m_bFireReady = false;

    int m_drawPower = 0, m_drawAmmo = 0, m_drawCharge = 0;
    bool m_drawReady = true;
    int m_drawX = 120, m_drawY = 135;
    int m_drawFrame = 0, m_drawOffset = 0;

    bool m_invincible = false;
};
