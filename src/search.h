#ifndef SEARCH_H
#define SEARCH_H

#include "inventory.h"

#define FIELD_NAME_SIZE 15

extern const char field_names[FIELD_COUNT][FIELD_NAME_SIZE];

int is_text_field(Field field);
const char *get_text(const Liquor *l, Field field);
double get_number(const Liquor *l, Field field);
int contains_text(const char text[], const char part[]);

// these fill view with matching products and return how many were found
int search_text(const Inventory *inv, Field field, const char part[], Liquor *view[]);
int search_range(const Inventory *inv, Field field, double min, double max, Liquor *view[]);

// CATEGORY_COUNT means any category, "" means any country
int filter_products(const Inventory *inv, Category category, const char country[],
                    double min_price, double max_price, Liquor *view[]);

#endif
