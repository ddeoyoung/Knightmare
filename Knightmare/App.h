#pragma once
#include "CommonDefs.h"
#include "Renderer.h"

class CApp
{
public:
    bool Initialize(HWND hWnd);
    void Update(float dt);
    void Render();
    void OnKeyDown(WPARAM key);
    void OnKeyUp(WPARAM key);
    void ClearInput();

private:
    void ProcessTick();

    HWND m_hWnd = nullptr;

    CRenderer m_renderer;
    eGameState m_state = STATE_PLAY;

    float m_accumulator = 0;
    float m_scrollY = 0;
};
