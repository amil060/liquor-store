#ifndef DISPLAY_H
#define DISPLAY_H

#include "liquor.h"

#define DATE_SIZE 12

void format_date(Date d, char text[]);
void print_padded(const char text[], int width);

void print_table_border(void);
void print_table_header(void);
void print_table_row(const Liquor *l);
void print_table(Liquor *view[], int n);

void print_card(const Liquor *l);

#endif
