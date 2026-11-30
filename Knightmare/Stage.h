#pragma once

class CStageMap
{
public:
    bool Load(const wchar_t* directory);
    bool IsWall(unsigned int scrollRow, int x, int y, unsigned int stage) const;

private:
    bool m_walls[8][244][32] = {};
};
