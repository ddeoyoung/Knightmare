#pragma once
#include <windows.h>
#include <d3d9.h>

struct Vertex
{
    float x, y, z, rhw;
    DWORD color;
};

struct TextureVertex
{
    float x, y, z, rhw;
    DWORD color;
    float u, v;
};

class CRenderer
{
public:
    CRenderer();
    ~CRenderer();
    bool Initialize(HWND hWnd);

    IDirect3DDevice9* GetDevice()
    {
        return m_pDevice;
    }

    void BeginDraw(D3DCOLOR clearColor = D3DCOLOR_XRGB(0, 0, 0));
    void EndDraw();

    //
    void DrawQuad(float x, float y, float w, float h, D3DCOLOR color);
    void DrawTexture(IDirect3DTexture9* pTexture, float x, float y, float w, float h, float u1, float v1, float u2, float v2, D3DCOLOR color = D3DCOLOR_XRGB(255, 255, 255));

private:
    IDirect3D9* m_pD3D;
    IDirect3DDevice9* m_pDevice;
};
