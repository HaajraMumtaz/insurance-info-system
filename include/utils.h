#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <iostream>

using namespace std;

namespace Utils {
    // Returns today's date as "YYYY-MM-DD"
    inline string today() {
        time_t t = time(nullptr);
        tm now;
        localtime_s(&now, &t);
        char buf[16];
        strftime(buf, sizeof(buf), "%Y-%m-%d", &now);
        return string(buf);
    }

    // Returns current year as integer (e.g. 2025)
    inline int currentYear() {
        time_t t = time(nullptr);
        tm now;
        localtime_s(&now, &t);
        return now.tm_year + 1900;
    }

    // Returns "YYYY-MM" portion of a date string
    inline string yearMonth(const string& date) {
        if (date.size() >= 7)
            return date.substr(0, 7);
        return "";
    }

    // Simple ID generator: prefix + padded number  e.g. "C001"
    inline string makeId(const string& prefix, int number) {
        ostringstream ss;
        ss << prefix << setw(3) << setfill('0') << number;
        return ss.str();
    }

    // Converts int to string
    inline string intToStr(int n) {
        ostringstream ss;
        ss << n;
        return ss.str();
    }

    // Converts double to string with 2 decimal places
    inline string dblToStr(double d) {
        ostringstream ss;
        ss << fixed << setprecision(2) << d;
        return ss.str();
    }

    // Replaces all commas in a string with semicolons
    inline string sanitize(const string& s) {
        string out = s;
        for (char& c : out)
            if (c == ',') c = ';';
        return out;
    }

    // Print a horizontal divider line
    inline void line(int len = 50) {
        for (int i = 0; i < len; i++) cout << '-';
        cout << '\n';
    }
}

#endif // UTILS_H