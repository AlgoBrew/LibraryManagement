#include "Date.h"

// add days
Date Date::addDays(int days) const {
    std::time_t copy = t + static_cast<std::time_t>(days) * 24 * 60 * 60;
    return Date(copy);
}


// Convert time to string
std::string Date::toISO() const {
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    //oss << std::put_time(&tm, "%Y-%m-%d");
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}