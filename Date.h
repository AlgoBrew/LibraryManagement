#include <ctime>
#include <sstream>
#include <iomanip>

class Date {
    // store as time_t for simplicity
    std::time_t t{};
public:
    Date() : t(std::time(nullptr)) {}
    explicit Date(std::time_t raw) : t(raw) {}

    static Date now() { return Date(std::time(nullptr)); }

    // Add days
    Date addDays(int days) const;

    // Convert time to string
    std::string toISO() const;
};