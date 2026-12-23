#include <stdio.h>
#include <stdlib.h>
#include "inventory.h"

void inventory_init(Inventory *inv)
{
    inv->items = NULL;
    inv->count = 0;
    inv->capacity = 0;
    inv->next_id = FIRST_ID;
    inv->last_action = ACTION_NONE;
}

void inventory_free(Inventory *inv)
{
    free(inv->items);
    inventory_init(inv);
}

int ensure_capacity(Inventory *inv)
{
    if (inv->count < inv->capacity) {
        return 1;
    }

    int new_cap = INITIAL_CAPACITY;
    if (inv->capacity > 0) {
        new_cap = inv->capacity * 2;
    }

    Liquor *temp = realloc(inv->items, new_cap * sizeof(Liquor));
    if (temp == NULL) {
        return 0;
    }

    inv->items = temp;
    inv->capacity = new_cap;
    return 1;
}

int find_by_id(const Inventory *inv, int id)
{
    for (int i = 0; i < inv->count; i++) {
        if (inv->items[i].id == id) {
            return i;
        }
    }
    return -1;
}

// keeps items sorted by id
int insert_by_id(Inventory *inv, Liquor l)
{
    if (find_by_id(inv, l.id) != -1) {
        return -1;
    }
    if (!ensure_capacity(inv)) {
        return -1;
    }

    int i = inv->count;
    while (i > 0 && inv->items[i - 1].id > l.id) {
        inv->items[i] = inv->items[i - 1];
        i--;
    }
    inv->items[i] = l;
    inv->count++;

    if (l.id >= inv->next_id) {
        inv->next_id = l.id + 1;
    }
    return i;
}

int inventory_add(Inventory *inv, Liquor l)
{
    l.id = inv->next_id;
    return insert_by_id(inv, l);
}

void delete_at(Inventory *inv, int index)
{
    if (index < 0 || index >= inv->count) {
        return;
    }

    for (int i = index; i < inv->count - 1; i++) {
        inv->items[i] = inv->items[i + 1];
    }
    inv->count--;
}

void remember_action(Inventory *inv, ActionType action, Liquor l)
{
    inv->last_action = action;
    inv->old_copy = l;
}

int undo_last(Inventory *inv)
{
    if (inv->last_action == ACTION_NONE) {
        return 0;
    }

    if (inv->last_action == ACTION_ADD) {
        int index = find_by_id(inv, inv->old_copy.id);
        if (index == -1) {
            return 0;
        }
        delete_at(inv, index);
    } else if (inv->last_action == ACTION_EDIT) {
        int index = find_by_id(inv, inv->old_copy.id);
        if (index == -1) {
            return 0;
        }
        inv->items[index] = inv->old_copy;
    } else if (inv->last_action == ACTION_DELETE) {
        if (insert_by_id(inv, inv->old_copy) == -1) {
            return 0;
        }
    }

    inv->last_action = ACTION_NONE;
    return 1;
}

void print_statistics(const Inventory *inv)
{
    if (inv->count == 0) {
        printf("No products yet.\n");
        return;
    }

    int by_category[CATEGORY_COUNT] = {0};
    int total_bottles = 0;
    double total_value = 0;
    int cheapest = 0;
    int most_expensive = 0;

    for (int i = 0; i < inv->count; i++) {
        Liquor item = inv->items[i];

        if (item.category >= 0 && item.category < CATEGORY_COUNT) {
            by_category[item.category]++;
        }
        total_bottles += item.stock;
        total_value += item.price * item.stock;

        if (item.price < inv->items[cheapest].price) {
            cheapest = i;
        }
        if (item.price > inv->items[most_expensive].price) {
            most_expensive = i;
        }
    }

    printf(COLOR_BOLD "--- STATISTICS ---" COLOR_RESET "\n");
    printf("Total products:  %d\n", inv->count);
    printf("Total bottles:   %d\n", total_bottles);
    printf("Inventory value: %.2f\n", total_value);
    printf("Most expensive:  %s (%.2f)\n",
           inv->items[most_expensive].name, inv->items[most_expensive].price);
    printf("Cheapest:        %s (%.2f)\n",
           inv->items[cheapest].name, inv->items[cheapest].price);

    printf("\nProducts by category:\n");
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        if (by_category[i] > 0) {
            printf("  %-10s %d\n", category_names[i], by_category[i]);
        }
    }
}
