#include <map>

class MyCalendar {
    std::map<int, int> bookings; // startTime -> endTime

public:
    MyCalendar() {}

    bool book(int startTime, int endTime) {
        auto nextIt = bookings.lower_bound(startTime);
        if (nextIt != bookings.end() && nextIt->first < endTime) {
            return false;
        }

        if (nextIt != bookings.begin()) {
            auto prevIt = std::prev(nextIt);
            if (prevIt->second > startTime) {
                return false;
            }
        }

        bookings[startTime] = endTime;
        return true;
    }
};