#include <stdio.h>
#include "display.h"
#include "input.h"

#define NAME_WIDTH 20
#define COUNTRY_WIDTH 12
#define COLUMN_COUNT 9

void format_date(Date d, char text[])
{
    if (d.day == 0) {
        snprintf(text, DATE_SIZE, "N/A");
    } else {
        snprintf(text, DATE_SIZE, "%d/%d/%d", d.day, d.month, d.year);
    }
}

// prints text with fixed column width (handles utf-8 letters like ə, ö)
void print_padded(const char text[], int width)
{
    int len = visible_length(text);
    int limit = len;
    int printed = 0;

    if (len > width) {
        limit = width - 2;
    }

    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char ch = text[i];
        if (ch < 0x80 || ch > 0xBF) {
            if (printed == limit) {
                break;
            }
            printed++;
        }
        putchar(text[i]);
    }

    if (len > width) {
        printf("..");
        printed += 2;
    }

    while (printed < width) {
        putchar(' ');
        printed++;
    }
}

void print_table_border(void)
{
    int widths[COLUMN_COUNT] = {6, NAME_WIDTH, 9, COUNTRY_WIDTH, 5, 4, 8, 5, 10};

    for (int i = 0; i < COLUMN_COUNT; i++) {
        putchar('+');
        for (int j = 0; j < widths[i] + 2; j++) {
            putchar('-');
        }
    }
    printf("+\n");
}

void print_table_header(void)
{
    print_table_border();
    printf("| %-6s | %-20s | %-9s | %-12s | %5s | %4s | %8s | %5s | %-10s |\n",
           "ID", "Name", "Category", "Country", "ABV%", "ml", "Price", "Stock", "Expiry");
    print_table_border();
}

void print_table_row(const Liquor *l)
{
    char expiry[DATE_SIZE];
    format_date(l->expiry_date, expiry);

    printf("| %-6d | ", l->id);
    print_padded(l->name, NAME_WIDTH);
    printf(" | %-9s | ", category_names[l->category]);
    print_padded(l->origin.country, COUNTRY_WIDTH);
    printf(" | %5.1f | %4d | %8.2f | %5d | %-10s |\n",
           l->abv, l->volume_ml, l->price, l->stock, expiry);
}

void print_table(Liquor *view[], int n)
{
    if (n <= 0) {
        printf("No products to show.\n");
        return;
    }

    print_table_header();
    for (int i = 0; i < n; i++) {
        print_table_row(view[i]);
    }
    print_table_border();
}

void print_card(const Liquor *l)
{
    char bottled[DATE_SIZE];
    char expiry[DATE_SIZE];

    format_date(l->bottled_date, bottled);
    format_date(l->expiry_date, expiry);

    printf(COLOR_BOLD "--- PRODUCT %d ---" COLOR_RESET "\n", l->id);
    printf("Name:          %s\n", l->name);
    printf("Category:      %s\n", category_names[l->category]);
    printf("Producer:      %s\n", l->origin.producer);
    printf("Country:       %s\n", l->origin.country);
    printf("ABV:           %.2f%%\n", l->abv);
    printf("Volume:        %d ml\n", l->volume_ml);
    printf("Price:         %.2f\n", l->price);
    printf("Stock:         %d\n", l->stock);
    printf("Bottled date:  %s\n", bottled);
    printf("Supplier:      %s\n", l->supplier.name);
    printf("Phone:         %s\n", l->supplier.phone);
    printf("Expiry date:   %s\n", expiry);
}
