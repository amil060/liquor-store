#include <ctype.h>
#include <time.h>
#include "liquor.h"

const char category_names[CATEGORY_COUNT][CATEGORY_NAME_SIZE] = {
    "BEER", "WINE", "CHAMPAGNE", "VODKA", "WHISKEY",
    "COGNAC", "RUM", "GIN", "TEQUILA", "LIQUEUR"
};

const double min_abv[CATEGORY_COUNT] = {
    0, 5, 5, 35, 40, 40, 35, 35, 35, 15
};

const double max_abv[CATEGORY_COUNT] = {
    15, 22, 15, 60, 70, 70, 80, 60, 60, 55
};

// returns -1 if not found
int category_from_text(const char text[])
{
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        int j = 0;
        while (text[j] != '\0' &&
               toupper((unsigned char)text[j]) == category_names[i][j]) {
            j++;
        }
        if (text[j] == '\0' && category_names[i][j] == '\0') {
            return i;
        }
    }
    return -1;
}

int has_expiry(Category c)
{
    switch (c) {
    case BEER:
    case WINE:
    case CHAMPAGNE:
    case LIQUEUR:
        return 1;
    case VODKA:
    case WHISKEY:
    case COGNAC:
    case RUM:
    case GIN:
    case TEQUILA:
        return 0;
    case CATEGORY_COUNT:
        break;
    }
    return 0;
}

Date get_today(void)
{
    Date today;
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    today.day = t->tm_mday;
    today.month = t->tm_mon + 1;
    today.year = t->tm_year + 1900;
    return today;
}

int is_leap_year(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int days_in_month(int month, int year)
{
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && is_leap_year(year)) {
        return 29;
    }
    return days[month - 1];
}

int is_valid_date(Date d)
{
    if (d.year < MIN_YEAR || d.year > MAX_EXPIRY_YEAR) {
        return 0;
    }
    if (d.month < 1 || d.month > 12) {
        return 0;
    }
    if (d.day < 1 || d.day > days_in_month(d.month, d.year)) {
        return 0;
    }
    return 1;
}

// <0 if a is earlier, 0 if equal, >0 if later
int compare_dates(Date a, Date b)
{
    if (a.year != b.year) {
        return a.year - b.year;
    }
    if (a.month != b.month) {
        return a.month - b.month;
    }
    return a.day - b.day;
}
