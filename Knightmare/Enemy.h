#pragma once
#include "GameMath.h"

class CEnemy
{
public:
    // 생성과 움직임
    void Init(int type, int x, unsigned int tick, int formation, bool canShoot = false, int playerX = 120, int member = 0, unsigned int clock = 0, int playerY = 135);

    void Clear()
    {
        m_bActive = false;
        m_x = 0;
        m_y = 0;
        m_hitTick = 0;
        m_bonusTick = 0;
    }

    void Update(unsigned int tick, unsigned int clockOffset = 30, int playerY = 135, int playerX = 120, bool playerShooting = false);

    bool IsActive() const
    {
        return m_bActive;
    }

    // 공격받거나 나뉘는 동작
    bool CanBeHit(bool frozen = false) const;
    bool Hit(unsigned int tick);
    void Kill(unsigned int tick);

    bool NeedsSplit() const
    {
        return m_split;
    }

    void Split(CEnemy& other);

    bool IsDead() const
    {
        return m_hitTick != 0;
    }

    unsigned int GetHitTick() const
    {
        return m_hitTick;
    }

    int GetDeathStep() const
    {
        return m_deathStep;
    }

    // 공격과 적 무리
    bool ShouldShoot(unsigned int tick, int playerX, int playerY, unsigned int stage = 0, bool hard = false);
    int GetBulletKind() const;

    int GetFormation() const
    {
        return m_formation;
    }

    void StartBonus(unsigned int tick);

    bool IsBonus() const
    {
        return m_bonusTick != 0;
    }

    int TakeScore()
    {
        int score = m_hitScore;
        m_hitScore = 0;
        return score;
    }

    int GetScore(bool special = false) const;

    // 위치와 충돌 확인
    // 256배로 저장한 내부 위치를 화면에 그릴 좌표로 바꿉니다.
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

    int GetBoxLeft() const;
    int GetBoxTop() const;
    int GetBoxWidth() const;
    int GetBoxHeight() const;

    // 화면에 그릴 값
    int GetFrame() const
    {
        return m_frame;
    }

    int GetType() const
    {
        return m_type;
    }

    unsigned int GetDrawTick() const
    {
        return m_drawTick;
    }

    unsigned int GetDrawAge() const
    {
        return m_drawTick >= m_hitTick ? m_drawTick - m_hitTick : 0;
    }

private:
    // 공격과 진행에 쓰는 값
    bool m_bActive = false;
    bool m_split = false;
    int m_type = 14;
    unsigned int m_wait = 0;
    int m_health = 1;
    int m_member = 0;
    bool m_canShoot = false;
    unsigned int m_fireCount = 0;
    int m_deathStep = 0, m_bonusStep = 0;
    int m_formation = -1;
    unsigned int m_spawnTick = 0;
    unsigned int m_hitTick = 0;
    unsigned int m_bonusTick = 0;
    int m_lap = 0;
    int m_side = 0;
    int m_flashPart = 0;
    int m_hitScore = 0;

    // 위치와 이동
    int m_x = 0;
    int m_y = 0;
    int m_vx = 0;
    int m_targetX = 128;
    int m_targetY = 80;
    int m_movePhase = 0;
    int m_targetPart = 0;
    int m_vy = 0;

    // 화면에 그릴 값
    int m_frame = 5;
    unsigned int m_drawTick = 0;
};
