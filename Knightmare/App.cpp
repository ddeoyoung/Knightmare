#include "App.h"

float FIXED_DT = 1.0f / 60.0f;
float SCROLL_SPEED = 16.0f;

bool CApp::Initialize(HWND hWnd)
{
	m_hWnd = hWnd;
	if (!m_renderer.Initialize(hWnd))
		return false;

	return true;
}

void CApp::Update(float dt)
{
	// 창 드래그 등으로 멈췄다 돌아올 때 한꺼번에 몰아서 돌지 않도록 제한
	if (dt > 0.25f)
		dt = 0.25f;

	m_accumulator += dt;
	while (m_accumulator >= FIXED_DT) {
		ProcessTick();
		m_accumulator -= FIXED_DT;
	}
}

void CApp::ProcessTick()
{
	if (m_state != STATE_PLAY)
		return;

	m_scrollY += SCROLL_SPEED * FIXED_DT;
	if (m_scrollY >= TILE_SIZE * 2)
		m_scrollY -= TILE_SIZE * 2;
}

void CApp::Render()
{
	m_renderer.BeginDraw(D3DCOLOR_XRGB(16, 16, 48));

	// 스크롤 확인용 줄무늬
	for (int y = -TILE_SIZE * 2; y < SCREEN_HEIGHT; y += TILE_SIZE * 2)
		m_renderer.DrawQuad(0, y + m_scrollY, SCREEN_WIDTH, TILE_SIZE, D3DCOLOR_XRGB(32, 32, 80));

	m_renderer.EndDraw();
}

void CApp::OnKeyDown(WPARAM key)
{

}

void CApp::OnKeyUp(WPARAM key)
{

}

void CApp::ClearInput()
{

}
