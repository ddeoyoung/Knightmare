#pragma once

// 내부 위치는 화면 좌표의 256배입니다. 작은 이동량을 보존한 채 화면 좌표를 구합니다.
inline int ToScreenPosition(int position)
{
    int pixel = position / 256;
    if (position < 0 && position % 256 != 0)
    {
        --pixel;
    }
    return pixel;
}

inline int ToFixedPosition(int position)
{
    return position * 256;
}

// 화면 밖으로 넘어간 내부 위치를 다시 원래 범위에 넣습니다.
inline int WrapPosition(int position)
{
    int wrapped = position % 65536;
    if (wrapped < 0)
    {
        wrapped += 65536;
    }
    return wrapped;
}

inline int GetPositionFraction(int position)
{
    int fraction = position % 256;
    if (fraction < 0)
    {
        fraction += 256;
    }
    return fraction;
}

// 작은 이동량은 남겨 두고 화면에서 보이는 위치만 바꿉니다.
inline int SetScreenPosition(int position, int pixel)
{
    return ToFixedPosition(pixel) + GetPositionFraction(position);
}

inline int ClearPositionFraction(int position)
{
    return ToFixedPosition(ToScreenPosition(position));
}
