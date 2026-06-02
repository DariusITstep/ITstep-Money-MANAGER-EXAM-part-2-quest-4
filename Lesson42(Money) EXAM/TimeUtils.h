#pragma once
#include <ctime>

class TimeUtils
{
public:
    static std::time_t now()
    {
        return std::time(nullptr);
    }

    static std::time_t daysAgo(int days)
    {
        return std::time(nullptr) - days * 24 * 60 * 60;
    }

    static std::time_t weekAgo()
    {
        return daysAgo(7);
    }

    static std::time_t monthAgo()
    {
        return daysAgo(30);
    }
};