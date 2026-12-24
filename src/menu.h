#ifndef MENU_H
#define MENU_H

#include "inventory.h"

// the caller must free the result
Liquor **create_view(const Inventory *inv);
void fill_view(const Inventory *inv, Liquor *view[]);
void print_results(Liquor *view[], int found, int total);

void run_menu(void);

#endif
