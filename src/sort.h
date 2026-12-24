#ifndef SORT_H
#define SORT_H

#include "liquor.h"

int compare_products(const Liquor *a, const Liquor *b, Field field);
void sort_view(Liquor *view[], int n, Field field, int descending);

#endif
