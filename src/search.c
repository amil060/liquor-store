#include <ctype.h>
#include "search.h"

// same order as the Field enum
const char field_names[FIELD_COUNT][FIELD_NAME_SIZE] = {
    "id", "name", "category", "producer", "country",
    "abv", "volume", "price", "stock",
    "bottled_day", "bottled_month", "bottled_year",
    "supplier", "phone",
    "expiry_day", "expiry_month", "expiry_year"
};

int is_text_field(Field field)
{
    return field == FIELD_NAME || field == FIELD_PRODUCER ||
           field == FIELD_COUNTRY || field == FIELD_SUPPLIER ||
           field == FIELD_PHONE;
}

const char *get_text(const Liquor *l, Field field)
{
    if (field == FIELD_NAME) {
        return l->name;
    }
    if (field == FIELD_PRODUCER) {
        return l->origin.producer;
    }
    if (field == FIELD_COUNTRY) {
        return l->origin.country;
    }
    if (field == FIELD_SUPPLIER) {
        return l->supplier.name;
    }
    if (field == FIELD_PHONE) {
        return l->supplier.phone;
    }
    return "";
}

double get_number(const Liquor *l, Field field)
{
    switch (field) {
    case FIELD_ID: return l->id;
    case FIELD_CATEGORY: return l->category;
    case FIELD_ABV: return l->abv;
    case FIELD_VOLUME: return l->volume_ml;
    case FIELD_PRICE: return l->price;
    case FIELD_STOCK: return l->stock;
    case FIELD_BOTTLED_DAY: return l->bottled_date.day;
    case FIELD_BOTTLED_MONTH: return l->bottled_date.month;
    case FIELD_BOTTLED_YEAR: return l->bottled_date.year;
    case FIELD_EXPIRY_DAY: return l->expiry_date.day;
    case FIELD_EXPIRY_MONTH: return l->expiry_date.month;
    case FIELD_EXPIRY_YEAR: return l->expiry_date.year;
    default: return 0;
    }
}

// checks if text has part at this position, ignoring case and spaces
int starts_with(const char text[], const char part[])
{
    int i = 0;
    int j = 0;

    while (part[j] != '\0') {
        if (part[j] == ' ') {
            j++;
        } else if (text[i] == ' ') {
            i++;
        } else if (tolower((unsigned char)text[i]) == tolower((unsigned char)part[j])) {
            i++;
            j++;
        } else {
            return 0;
        }
    }
    return 1;
}

int contains_text(const char text[], const char part[])
{
    if (part[0] == '\0') {
        return 1;
    }
    for (int i = 0; text[i] != '\0'; i++) {
        if (starts_with(&text[i], part)) {
            return 1;
        }
    }
    return 0;
}

int is_in_range(double value, double min, double max)
{
    return value > min - EPSILON && value < max + EPSILON;
}

int search_text(const Inventory *inv, Field field, const char part[], Liquor *view[])
{
    int n = 0;

    for (int i = 0; i < inv->count; i++) {
        if (contains_text(get_text(&inv->items[i], field), part)) {
            view[n] = &inv->items[i];
            n++;
        }
    }
    return n;
}

int search_range(const Inventory *inv, Field field, double min, double max, Liquor *view[])
{
    int n = 0;

    for (int i = 0; i < inv->count; i++) {
        if (is_in_range(get_number(&inv->items[i], field), min, max)) {
            view[n] = &inv->items[i];
            n++;
        }
    }
    return n;
}

int filter_products(const Inventory *inv, Category category, const char country[],
                    double min_price, double max_price, Liquor *view[])
{
    int n = 0;

    for (int i = 0; i < inv->count; i++) {
        Liquor *l = &inv->items[i];

        if (category != CATEGORY_COUNT && l->category != category) {
            continue;
        }
        if (!contains_text(l->origin.country, country)) {
            continue;
        }
        if (!is_in_range(l->price, min_price, max_price)) {
            continue;
        }
        view[n] = l;
        n++;
    }
    return n;
}
