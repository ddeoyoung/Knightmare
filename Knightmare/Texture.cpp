#include "Texture.h"
#include <d3dx9.h>

CTexture::CTexture() : m_pTexture(nullptr), m_nWidth(0), m_nHeight(0)
{
}

CTexture::~CTexture()
{
    if (m_pTexture)
    {
        m_pTexture->Release();
    }
}

bool CTexture::Load(IDirect3DDevice9* pDevice, const wchar_t* szPath)
{
    if (m_pTexture)
    {
        m_pTexture->Release();
        m_pTexture = nullptr;
    }

    D3DXIMAGE_INFO info = {};

    HRESULT hr = D3DXCreateTextureFromFileExW(pDevice, szPath, D3DX_DEFAULT_NONPOW2, D3DX_DEFAULT_NONPOW2, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, D3DX_FILTER_NONE, D3DX_FILTER_NONE, 0, &info, nullptr, &m_pTexture);

    if (FAILED(hr))
    {
        return false;
    }

    D3DSURFACE_DESC desc = {};
    m_pTexture->GetLevelDesc(0, &desc);
    m_nWidth = (int)desc.Width;
    m_nHeight = (int)desc.Height;

    // 그림자의 투명한 부분
    return true;
}
