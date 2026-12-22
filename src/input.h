#ifndef INPUT_H
#define INPUT_H

#include "liquor.h"

#define LINE_SIZE 256

// values for allow_empty
#define REQUIRED 0
#define OPTIONAL 1

void print_error(const char message[]);
void read_line(const char prompt[], char line[], int size);
void trim(char text[]);
int visible_length(const char text[]);

int is_valid_int_text(const char text[]);
int is_valid_double_text(const char text[]);
int is_valid_text(const char text[], int size, int min, int max);
int is_valid_country(const char text[]);
int is_valid_phone(const char text[]);
void format_phone(const char raw[], char phone[]);
int parse_date(const char text[], Date *date);

// if OPTIONAL, pressing Enter keeps the old value
void read_int(const char prompt[], int min, int max, int *value, int allow_empty);
void read_double(const char prompt[], double min, double max, double *value, int allow_empty);
void read_text(const char prompt[], char text[], int size, int min, int max, int allow_empty);
void read_country(const char prompt[], char country[], int allow_empty);
void read_phone(const char prompt[], char phone[], int allow_empty);
void read_date(const char prompt[], Date *date, int allow_empty);
void read_bottled_date(Date *bottled, int allow_empty);
void read_expiry_date(Date bottled, Date *expiry, int allow_empty);
void read_category(Category *category, int allow_empty);
int read_yes_no(const char prompt[]);

#endif
