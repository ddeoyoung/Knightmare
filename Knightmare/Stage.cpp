#include "Stage.h"
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <string>

#pragma comment(lib, "gdiplus.lib")

// 한 픽셀이 맵 한 칸입니다. 검정은 벽이고 흰색은 지나갈 수 있는 길입니다.
bool CStageMap::Load(const wchar_t* directory)
{
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    if (Gdiplus::GdiplusStartup(&token, &input, nullptr) != Gdiplus::Ok)
    {
        return false;
    }

    bool loaded = true;
    for (int stage = 0; stage < 8 && loaded; ++stage)
    {
        std::wstring path = std::wstring(directory) + L"Assets\\Stages\\walls_0" + std::to_wstring(stage + 1) + L".png";
        Gdiplus::Bitmap image(path.c_str());
        if (image.GetLastStatus() != Gdiplus::Ok || image.GetWidth() != 32 || image.GetHeight() != 244)
        {
            loaded = false;
            break;
        }
        for (int row = 0; row < 244 && loaded; ++row)
        {
            for (int column = 0; column < 32; ++column)
            {
                Gdiplus::Color color;
                if (image.GetPixel(column, row, &color) != Gdiplus::Ok)
                {
                    loaded = false;
                    break;
                }
                m_walls[stage][row][column] = color.GetR() < 128;
            }
        }
    }
    Gdiplus::GdiplusShutdown(token);
    return loaded;
}

// 화면 위치를 전체 맵의 칸 위치로 바꾼 뒤 벽 지도에서 확인합니다.
bool CStageMap::IsWall(unsigned int scrollRow, int x, int y, unsigned int stage) const
{
    int row = 220 - (int)scrollRow + y / 8;
    if (stage >= 8 || row < 0 || row >= 244 || x < 0 || x >= 256 || y < 0 || y >= 176)
    {
        return false;
    }
    return m_walls[stage][row][x / 8];
}
