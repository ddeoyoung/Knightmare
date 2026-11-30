#include "App.h"
#include <string>

void CApp::OnKeyDown(WPARAM key)
{
    if (key == 'Q')
    {
        m_guideVisible = !m_guideVisible;
        ClearInput();
        return;
    }
    if (key == VK_F6)
    {
        m_player.SetInvincible(!m_player.IsInvincible());
        SetWindowTextW(m_hWnd, m_player.IsInvincible() ? L"Knightmare [무적]" : L"Knightmare");
        return;
    }
    if (key >= '1' && key <= '8')
    {
        StartStageForTest((unsigned int)(key - '1'), GetKeyState(VK_SHIFT) < 0);
        return;
    }
    if (key == VK_F5)
    {
        StartStageForTest(m_stage, m_bossStarted);
        return;
    }
    if (m_guideVisible)
    {
        return;
    }
    bool wasDown;
    if (key == VK_SPACE)
    {
        wasDown = m_input.fire;
    }
    else if (key == VK_LEFT)
    {
        wasDown = m_input.left;
    }
    else if (key == VK_RIGHT)
    {
        wasDown = m_input.right;
    }
    else if (key == VK_UP)
    {
        wasDown = m_input.up;
    }
    else if (key == VK_DOWN)
    {
        wasDown = m_input.down;
    }
    else
    {
        wasDown = true;
    }
    if (m_state == STATE_GAME_OVER)
    {
        return;
    }
    if (key == VK_LEFT)
    {
        m_input.left = true;
    }
    if (key == VK_RIGHT)
    {
        m_input.right = true;
    }
    if (key == VK_UP)
    {
        m_input.up = true;
    }
    if (key == VK_DOWN)
    {
        m_input.down = true;
    }
    if (key == VK_SPACE)
    {
        // 키를 짧게 눌렀어도 다음 처리에서 사격할 수 있도록 기억합니다.
        if (!m_input.fire)
        {
            m_input.firePressed = true;
        }
        m_input.fire = true;
    }
    if (!wasDown && m_state == STATE_DEMO)
    {
        EnterTitle();
    }
    else if (!wasDown && m_state == STATE_INTRO)
    {
        EnterTitle();
    }
    else if (!wasDown && m_state == STATE_TITLE)
    {
        m_screenTick = 0;
        if (key == VK_SPACE)
        {
            m_state = STATE_START;
            m_input.firePressed = false;
        }
    }
}

void CApp::OnKeyUp(WPARAM key)
{
    if (key == VK_LEFT)
    {
        m_input.left = false;
    }
    if (key == VK_RIGHT)
    {
        m_input.right = false;
    }
    if (key == VK_UP)
    {
        m_input.up = false;
    }
    if (key == VK_DOWN)
    {
        m_input.down = false;
    }
    if (key == VK_SPACE)
    {
        m_input.fire = false;
    }
}

void CApp::ClearInput()
{
    m_input = {};
}

void CApp::StartStageForTest(unsigned int stage, bool bossRoom)
{
    m_guideVisible = false;
    m_stage = stage;
    m_round = 0;
    m_score = 0;
    m_nextExtraLife = 100000;
    m_lives = 3;
    m_transitionTicks = 0;
    m_accumulator = 0;
    m_returningFromGameOver = m_returningFromDemo = false;
    m_demoStarted = false;
    m_ending.Clear();
    m_firstBoss.Clear();
    m_secondBoss.Clear();
    m_thirdBoss.Clear();
    m_fourthBoss.Clear();
    m_fifthBoss.Clear();
    m_sixthBoss.Clear();
    m_seventhBoss.Clear();
    m_eighthBoss.Clear();
    RestartStage(bossRoom ? 216 : 0);
    m_restartDelay = 0;
    m_state = STATE_PLAY;
    m_clockOffset = m_clockTick - m_tick;
}
