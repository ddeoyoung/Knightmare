#include "Renderer.h"
#include "CommonDefs.h"

#define FVF_COLOR (D3DFVF_XYZRHW | D3DFVF_DIFFUSE)
#define FVF_TEXTURE (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)

CRenderer::CRenderer() : m_pD3D(nullptr), m_pDevice(nullptr)
{
}

CRenderer::~CRenderer()
{
    if (m_pDevice)
    {
        m_pDevice->Release();
    }

    if (m_pD3D)
    {
        m_pD3D->Release();
    }
}

bool CRenderer::Initialize(HWND hWnd)
{
    m_pD3D = Direct3DCreate9(D3D_SDK_VERSION);

    if (!m_pD3D)
    {
        return false;
    }

    D3DPRESENT_PARAMETERS pp = {};

    pp.Windowed = TRUE;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.BackBufferFormat = D3DFMT_UNKNOWN;
    pp.BackBufferWidth = SCREEN_WIDTH;
    pp.BackBufferHeight = SCREEN_HEIGHT;
    pp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;

    if (FAILED(m_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &m_pDevice)))
    {
        return false;
    }

    m_pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    m_pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    m_pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    m_pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    m_pDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
    m_pDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
    m_pDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    m_pDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

    m_pDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    m_pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    m_pDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

    return true;
}

void CRenderer::BeginDraw(D3DCOLOR clearColor)
{
    m_pDevice->Clear(0, nullptr, D3DCLEAR_TARGET, clearColor, 1.0f, 0);
    m_pDevice->BeginScene();
}

void CRenderer::EndDraw()
{
    m_pDevice->EndScene();
    m_pDevice->Present(nullptr, nullptr, nullptr, nullptr);
}

void CRenderer::DrawQuad(float x, float y, float w, float h, D3DCOLOR color)
{
    x -= 0.5f;
    y -= 0.5f;

    Vertex v[4] = {
        {x, y, 0, 1, color},
        {x + w, y, 0, 1, color},
        {x, y + h, 0, 1, color},
        {x + w, y + h, 0, 1, color}
    };

    m_pDevice->SetTexture(0, nullptr);

    m_pDevice->SetFVF(FVF_COLOR);
    m_pDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, v, sizeof(Vertex));
}

void CRenderer::DrawTexture(IDirect3DTexture9* pTexture, float x, float y, float w, float h, float u1, float v1, float u2, float v2, D3DCOLOR color)
{
    if (!pTexture)
    {
        return;
    }

    x -= 0.5f;
    y -= 0.5f;
    TextureVertex v[4] = {
        {x, y, 0, 1, color, u1, v1},
        {x + w, y, 0, 1, color, u2, v1},
        {x, y + h, 0, 1, color, u1, v2},
        {x + w, y + h, 0, 1, color, u2, v2}
    };
    m_pDevice->SetTexture(0, pTexture);
    m_pDevice->SetFVF(FVF_TEXTURE);
    m_pDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, v, sizeof(TextureVertex));
}
