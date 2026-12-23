#ifndef INVENTORY_H
#define INVENTORY_H

#include "liquor.h"

#define INITIAL_CAPACITY 10

typedef enum {
    ACTION_NONE,
    ACTION_ADD,
    ACTION_EDIT,
    ACTION_DELETE
} ActionType;

// items are always sorted by id
typedef struct {
    Liquor *items;
    int count;
    int capacity;
    int next_id;
    ActionType last_action;
    Liquor old_copy;
} Inventory;

void inventory_init(Inventory *inv);
void inventory_free(Inventory *inv);
int ensure_capacity(Inventory *inv);

int find_by_id(const Inventory *inv, int id);
int insert_by_id(Inventory *inv, Liquor l);
int inventory_add(Inventory *inv, Liquor l);
void delete_at(Inventory *inv, int index);

// call before edit or delete, but after add
void remember_action(Inventory *inv, ActionType action, Liquor l);
int undo_last(Inventory *inv);

void print_statistics(const Inventory *inv);

#endif
