#include <ctype.h>
#include "search.h"
#include "sort.h"

// like strcmp, but ignores case
int compare_text(const char a[], const char b[])
{
    int i = 0;

    while (a[i] != '\0' &&
           tolower((unsigned char)a[i]) == tolower((unsigned char)b[i])) {
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

// <0 if a comes first, 0 if equal, >0 if b comes first
int compare_products(const Liquor *a, const Liquor *b, Field field)
{
    if (is_text_field(field)) {
        return compare_text(get_text(a, field), get_text(b, field));
    }

    double first = get_number(a, field);
    double second = get_number(b, field);

    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

void swap_products(Liquor **a, Liquor **b)
{
    Liquor *temp = *a;
    *a = *b;
    *b = temp;
}

// bubble sort, equal products keep their order
void sort_view(Liquor *view[], int n, Field field, int descending)
{
    int swapped = 1;

    for (int i = 0; i < n - 1 && swapped; i++) {
        swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            int result = compare_products(view[j], view[j + 1], field);
            if (descending) {
                result = -result;
            }
            if (result > 0) {
                swap_products(&view[j], &view[j + 1]);
                swapped = 1;
            }
        }
    }
}
