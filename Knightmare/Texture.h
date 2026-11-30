#pragma once
#include <d3d9.h>

class CTexture
{
public:
    CTexture();
    ~CTexture();
    bool Load(IDirect3DDevice9* pDevice, const wchar_t* szPath);

    //
    IDirect3DTexture9* GetTexture()
    {
        return m_pTexture;
    }

    int GetWidth()
    {
        return m_nWidth;
    }

    int GetHeight()
    {
        return m_nHeight;
    }

private:
    IDirect3DTexture9* m_pTexture;
    int m_nWidth;
    int m_nHeight;
};
