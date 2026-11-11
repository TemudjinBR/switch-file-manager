#pragma once
// Metadado RFC3339 do Drive para ordenação; não altera relógio nem timezone do console.
#include <cstdint>
#include <string>
namespace sfm::metadata {
inline int64_t fileTime(const std::string &text) {
    auto number = [&](size_t at, size_t count) -> int {
        if (at + count > text.size())
            return -1;
        int value = 0;
        for (size_t i = at; i < at + count; ++i) {
            if (text[i] < '0' || text[i] > '9')
                return -1;
            value = value * 10 + text[i] - '0';
        }
        return value;
    };
    if (text.size() < 20 || text[4] != '-' || text[7] != '-' || text[10] != 'T' || text[13] != ':' ||
        text[16] != ':')
        return 0;
    int year = number(0, 4), month = number(5, 2), day = number(8, 2), hour = number(11, 2),
        minute = number(14, 2), second = number(17, 2);
    if (year < 1 || month < 1 || month > 12 || day < 1 || hour < 0 || hour > 23 || minute < 0 ||
        minute > 59 || second < 0 || second > 59)
        return 0;
    const int lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maximum = lengths[month - 1] + (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    if (day > maximum)
        return 0;
    size_t cursor = 19;
    if (text[cursor] == '.') {
        size_t first = ++cursor;
        while (cursor < text.size() && text[cursor] >= '0' && text[cursor] <= '9')
            ++cursor;
        if (cursor == first)
            return 0;
    }
    int offset = 0;
    if (cursor + 1 == text.size() && text[cursor] == 'Z') {
    } else if (cursor + 6 == text.size() && (text[cursor] == '+' || text[cursor] == '-') &&
               text[cursor + 3] == ':') {
        int hours = number(cursor + 1, 2), minutes = number(cursor + 4, 2);
        if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59)
            return 0;
        offset = (hours * 60 + minutes) * 60 * (text[cursor] == '+' ? 1 : -1);
    } else
        return 0;
    // Número de dia gregoriano (inteiros), sem depender do fuso de mktime/timegm.
    int a = (14 - month) / 12, y = year + 4800 - a, m = month + 12 * a - 3;
    int64_t days = day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045 - 2440588;
    return days * 86400 + hour * 3600 + minute * 60 + second - offset;
}
} // namespace sfm::metadata
