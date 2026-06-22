#pragma once

template <typename T>
void swap(T &i, T &u)
{
    T temp;

    temp = i;
    i = u;
    u = temp;
}

template <typename T>
T min(T &i, T &u)
{
    if (i >= u)
        return (u);
    return (i);
}

template <typename T>
T max(T &i, T &u)
{
    if (i <= u)
        return (u);
    return (i);
}
