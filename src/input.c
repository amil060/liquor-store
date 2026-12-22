#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "input.h"

#define MAX_INT_DIGITS 9
#define MAX_DOUBLE_LEN 15
#define RAW_PHONE_LEN 13
#define OPERATOR_COUNT 8

void print_error(const char message[])
{
    printf(COLOR_RED "Error: %s" COLOR_RESET "\n", message);
}

void read_line(const char prompt[], char line[], int size)
{
    while (1) {
        printf("%s", prompt);
        fflush(stdout);

        if (fgets(line, size, stdin) == NULL) {
            printf("\nInput closed. Goodbye!\n");
            exit(0);
        }

        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
            trim(line);
            return;
        }

        int ch = getchar();
        if (ch == '\n' || ch == EOF) {
            trim(line);
            return;
        }

        // clear leftover characters from stdin
        while (ch != '\n' && ch != EOF) {
            ch = getchar();
        }
        print_error("Input too long.");
    }
}

void trim(char text[])
{
    int start = 0;
    int end = strlen(text);

    while (isspace((unsigned char)text[start])) {
        start++;
    }
    while (end > start && isspace((unsigned char)text[end - 1])) {
        end--;
    }

    int len = end - start;
    for (int i = 0; i < len; i++) {
        text[i] = text[start + i];
    }
    text[len] = '\0';
}

int visible_length(const char text[])
{
    int count = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char ch = text[i];
        // don't count utf-8 continuation bytes (for letters like ə, ö, ü)
        if (ch < 0x80 || ch > 0xBF) {
            count++;
        }
    }
    return count;
}

int is_valid_int_text(const char text[])
{
    int i = 0;
    int digits = 0;

    if (text[0] == '-') {
        i = 1;
    }
    if (text[i] == '\0') {
        return 0;
    }

    for (; text[i] != '\0'; i++) {
        if (!isdigit((unsigned char)text[i])) {
            return 0;
        }
        digits++;
    }

    if (digits > MAX_INT_DIGITS) {
        return 0;
    }
    return 1;
}

int is_valid_double_text(const char text[])
{
    int i = 0;
    int digits = 0;
    int dots = 0;

    if (text[0] == '-') {
        i = 1;
    }

    for (; text[i] != '\0'; i++) {
        if (text[i] == '.') {
            dots++;
            if (dots > 1) {
                return 0;
            }
        } else if (isdigit((unsigned char)text[i])) {
            digits++;
        } else {
            return 0;
        }
    }

    if (digits == 0 || i > MAX_DOUBLE_LEN) {
        return 0;
    }
    return 1;
}

int is_valid_text(const char text[], int size, int min, int max)
{
    if (strchr(text, ';') != NULL) {
        return 0;
    }
    if ((int)strlen(text) >= size) {
        return 0;
    }

    int len = visible_length(text);
    if (len < min || len > max) {
        return 0;
    }
    return 1;
}

int is_valid_country(const char text[])
{
    if (!is_valid_text(text, COUNTRY_SIZE, MIN_COUNTRY_LEN, MAX_COUNTRY_LEN)) {
        return 0;
    }

    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char ch = text[i];
        // allow letters, spaces, hyphen, and non-ascii utf-8 characters
        if (!isalpha(ch) && ch != ' ' && ch != '-' && ch < 128) {
            return 0;
        }
    }
    return 1;
}

int is_valid_phone(const char text[])
{
    const char operators[OPERATOR_COUNT][3] = {
        "50", "51", "55", "70", "77", "99", "10", "12"
    };

    if (strlen(text) != RAW_PHONE_LEN) {
        return 0;
    }
    if (strncmp(text, "+994", 4) != 0) {
        return 0;
    }

    for (int i = 4; i < RAW_PHONE_LEN; i++) {
        if (!isdigit((unsigned char)text[i])) {
            return 0;
        }
    }

    for (int i = 0; i < OPERATOR_COUNT; i++) {
        if (strncmp(text + 4, operators[i], 2) == 0) {
            return 1;
        }
    }
    return 0;
}

// formats +994501234567 as +994 50 123 45 67
void format_phone(const char raw[], char phone[])
{
    int pos = 0;

    for (int i = 0; i < RAW_PHONE_LEN; i++) {
        if (i == 4 || i == 6 || i == 9 || i == 11) {
            phone[pos++] = ' ';
        }
        phone[pos++] = raw[i];
    }
    phone[pos] = '\0';
}

int parse_date(const char text[], Date *date)
{
    int s1 = -1;
    int s2 = -1;
    int len = strlen(text);

    for (int i = 0; i < len; i++) {
        if (text[i] == '/') {
            if (s1 == -1) {
                s1 = i;
            } else if (s2 == -1) {
                s2 = i;
            } else {
                return 0;
            }
        } else if (!isdigit((unsigned char)text[i])) {
            return 0;
        }
    }

    if (s1 == -1 || s2 == -1) {
        return 0;
    }

    int day_len = s1;
    int month_len = s2 - s1 - 1;
    int year_len = len - s2 - 1;

    if (day_len < 1 || day_len > 2 || month_len < 1 || month_len > 2 || year_len != 4) {
        return 0;
    }

    Date d;
    if (sscanf(text, "%d/%d/%d", &d.day, &d.month, &d.year) != 3) {
        return 0;
    }
    if (!is_valid_date(d)) {
        return 0;
    }

    *date = d;
    return 1;
}

void read_int(const char prompt[], int min, int max, int *value, int allow_empty)
{
    char buf[LINE_SIZE];

    while (1) {
        read_line(prompt, buf, LINE_SIZE);

        if (allow_empty && buf[0] == '\0') {
            return;
        }
        if (!is_valid_int_text(buf)) {
            print_error("Enter a whole number.");
            continue;
        }

        int num = atoi(buf);
        if (num < min || num > max) {
            printf(COLOR_RED "Error: Enter a number from %d to %d." COLOR_RESET "\n", min, max);
            continue;
        }

        *value = num;
        return;
    }
}

void read_double(const char prompt[], double min, double max, double *value, int allow_empty)
{
    char buf[LINE_SIZE];

    while (1) {
        read_line(prompt, buf, LINE_SIZE);

        if (allow_empty && buf[0] == '\0') {
            return;
        }
        if (!is_valid_double_text(buf)) {
            print_error("Enter a number like 12.50.");
            continue;
        }

        double num = atof(buf);
        if (num < min || num > max) {
            printf(COLOR_RED "Error: Enter a number from %.2f to %.2f." COLOR_RESET "\n", min, max);
            continue;
        }

        *value = num;
        return;
    }
}

void read_text(const char prompt[], char text[], int size, int min, int max, int allow_empty)
{
    char buf[LINE_SIZE];

    while (1) {
        read_line(prompt, buf, LINE_SIZE);

        if (allow_empty && strlen(buf) == 0) {
            return;
        }
        if (is_valid_text(buf, size, min, max)) {
            strcpy(text, buf);
            return;
        }
        printf(COLOR_RED "Error: Enter %d-%d letters without ';'." COLOR_RESET "\n", min, max);
    }
}

void read_country(const char prompt[], char country[], int allow_empty)
{
    char buf[LINE_SIZE];

    while (1) {
        read_line(prompt, buf, LINE_SIZE);

        if (allow_empty && buf[0] == '\0') {
            return;
        }
        if (is_valid_country(buf)) {
            strcpy(country, buf);
            return;
        }
        print_error("Use 2-29 letters, spaces or '-'.");
    }
}

void read_phone(const char prompt[], char phone[], int allow_empty)
{
    char buf[LINE_SIZE];

    while (1) {
        read_line(prompt, buf, LINE_SIZE);

        if (allow_empty && buf[0] == '\0') {
            return;
        }
        if (is_valid_phone(buf)) {
            format_phone(buf, phone);
            return;
        }
        print_error("Enter a phone like +994501234567.");
    }
}

void read_date(const char prompt[], Date *date, int allow_empty)
{
    char buf[LINE_SIZE];

    while (1) {
        read_line(prompt, buf, LINE_SIZE);

        if (allow_empty && buf[0] == '\0') {
            return;
        }
        if (parse_date(buf, date)) {
            return;
        }
        print_error("Enter a real date like 15/3/2020.");
    }
}

void read_bottled_date(Date *bottled, int allow_empty)
{
    Date temp = *bottled;

    while (1) {
        read_date("Bottled date (D/M/YYYY): ", &temp, allow_empty);
        if (compare_dates(temp, get_today()) <= 0) {
            *bottled = temp;
            return;
        }
        print_error("Bottled date cannot be in the future.");
        temp = *bottled;
    }
}

void read_expiry_date(Date bottled, Date *expiry, int allow_empty)
{
    Date temp = *expiry;

    while (1) {
        read_date("Expiry date (D/M/YYYY): ", &temp, allow_empty);
        if (compare_dates(temp, bottled) > 0) {
            *expiry = temp;
            return;
        }
        print_error("Expiry date must be after the bottled date.");
        temp = *expiry;
    }
}

void read_category(Category *category, int allow_empty)
{
    int choice = *category + 1;

    for (int i = 0; i < CATEGORY_COUNT; i++) {
        printf("%2d. %s\n", i + 1, category_names[i]);
    }
    read_int("Category: ", 1, CATEGORY_COUNT, &choice, allow_empty);
    *category = choice - 1;
}

int read_yes_no(const char prompt[])
{
    char buf[LINE_SIZE];

    while (1) {
        read_line(prompt, buf, LINE_SIZE);

        if (strlen(buf) == 1) {
            char ans = tolower((unsigned char)buf[0]);
            if (ans == 'y') {
                return 1;
            }
            if (ans == 'n') {
                return 0;
            }
        }
        print_error("Enter y or n.");
    }
}
