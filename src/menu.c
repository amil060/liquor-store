#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "display.h"
#include "input.h"
#include "inventory.h"
#include "search.h"
#include "sort.h"
#include "storage.h"
#include "menu.h"

#define LAST_CHOICE 12
#define LAST_EDIT_CHOICE 12
#define FIELDS_PER_LINE 3
#define MAX_ABV 100

void print_success(const char message[])
{
    printf(COLOR_GREEN "%s" COLOR_RESET "\n", message);
}

void save_changes(const Inventory *inv)
{
    if (save_to_file(inv, DATA_FILE)) {
        print_success("Saved.");
    } else {
        print_error("Could not save to " DATA_FILE ".");
    }
}

// returns the index, or -1 if not found
int choose_product(const Inventory *inv)
{
    if (inv->count == 0) {
        printf("No products yet.\n");
        return -1;
    }

    int id;
    read_int("Product ID: ", FIRST_ID, MAX_ID, &id, REQUIRED);

    int index = find_by_id(inv, id);
    if (index == -1) {
        print_error("Product not found.");
    }
    return index;
}

void read_abv(Liquor *l, int allow_empty)
{
    double min = min_abv[l->category];
    double max = max_abv[l->category];
    char prompt[LINE_SIZE];

    snprintf(prompt, LINE_SIZE, "ABV %% (%.0f-%.0f): ", min, max);
    read_double(prompt, min, max, &l->abv, allow_empty);
}

void menu_add(Inventory *inv)
{
    Liquor l = {0};

    printf(COLOR_BOLD "--- ADD PRODUCT ---" COLOR_RESET "\n");
    read_category(&l.category, REQUIRED);
    read_text("Name: ", l.name, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN, REQUIRED);
    read_text("Producer: ", l.origin.producer, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN, REQUIRED);
    read_country("Country: ", l.origin.country, REQUIRED);
    read_abv(&l, REQUIRED);
    read_int("Volume (ml): ", MIN_VOLUME, MAX_VOLUME, &l.volume_ml, REQUIRED);
    read_double("Price: ", MIN_PRICE, MAX_PRICE, &l.price, REQUIRED);
    read_int("Stock: ", MIN_STOCK, MAX_STOCK, &l.stock, REQUIRED);
    read_bottled_date(&l.bottled_date, REQUIRED);
    if (has_expiry(l.category)) {
        read_expiry_date(l.bottled_date, &l.expiry_date, REQUIRED);
    }
    read_text("Supplier: ", l.supplier.name, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN, REQUIRED);
    read_phone("Supplier phone (+994501234567): ", l.supplier.phone, REQUIRED);

    l.id = inv->next_id;
    printf("\n");
    print_card(&l);
    if (!read_yes_no("Add this product? (y/n): ")) {
        printf("Cancelled.\n");
        return;
    }

    int index = inventory_add(inv, l);
    if (index == -1) {
        print_error("Could not add the product.");
        return;
    }
    remember_action(inv, ACTION_ADD, inv->items[index]);
    save_changes(inv);
}

// the caller must free the result
Liquor **create_view(const Inventory *inv)
{
    if (inv->count == 0) {
        printf("No products yet.\n");
        return NULL;
    }

    Liquor **view = malloc(inv->count * sizeof(Liquor *));
    if (view == NULL) {
        print_error("Not enough memory.");
    }
    return view;
}

void fill_view(const Inventory *inv, Liquor *view[])
{
    for (int i = 0; i < inv->count; i++) {
        view[i] = &inv->items[i];
    }
}

void menu_show_all(const Inventory *inv)
{
    Liquor **view = create_view(inv);
    if (view == NULL) {
        return;
    }

    fill_view(inv, view);
    print_table(view, inv->count);
    free(view);
}

void menu_details(const Inventory *inv)
{
    int index = choose_product(inv);
    if (index != -1) {
        print_card(&inv->items[index]);
    }
}

Field choose_field(void)
{
    int choice;

    for (int i = 0; i < FIELD_COUNT; i++) {
        printf("%2d. %-15s", i + 1, field_names[i]);
        if ((i + 1) % FIELDS_PER_LINE == 0 || i == FIELD_COUNT - 1) {
            printf("\n");
        }
    }
    read_int("Field: ", 1, FIELD_COUNT, &choice, REQUIRED);
    return choice - 1;
}

void read_int_range(int min, int max, double *low, double *high)
{
    int lo = min;
    int hi = max;

    read_int("Min: ", min, max, &lo, OPTIONAL);
    read_int("Max: ", lo, max, &hi, OPTIONAL);
    *low = lo;
    *high = hi;
}

void read_double_range(double min, double max, double *low, double *high)
{
    double lo = min;
    double hi = max;

    read_double("Min: ", min, max, &lo, OPTIONAL);
    read_double("Max: ", lo, max, &hi, OPTIONAL);
    *low = lo;
    *high = hi;
}

void read_field_range(Field field, double *low, double *high)
{
    printf("Press Enter for no limit.\n");

    switch (field) {
    case FIELD_ID:
        read_int_range(FIRST_ID, MAX_ID, low, high);
        break;
    case FIELD_ABV:
        read_double_range(0, MAX_ABV, low, high);
        break;
    case FIELD_VOLUME:
        read_int_range(MIN_VOLUME, MAX_VOLUME, low, high);
        break;
    case FIELD_PRICE:
        read_double_range(MIN_PRICE, MAX_PRICE, low, high);
        break;
    case FIELD_STOCK:
        read_int_range(MIN_STOCK, MAX_STOCK, low, high);
        break;
    case FIELD_BOTTLED_DAY:
    case FIELD_EXPIRY_DAY:
        read_int_range(1, 31, low, high);
        break;
    case FIELD_BOTTLED_MONTH:
    case FIELD_EXPIRY_MONTH:
        read_int_range(1, 12, low, high);
        break;
    default:
        read_int_range(MIN_YEAR, MAX_EXPIRY_YEAR, low, high);
        break;
    }
}

void print_results(Liquor *view[], int found, int total)
{
    printf("\nFound %d of %d products.\n", found, total);
    if (found > 0) {
        print_table(view, found);
    }
}

void menu_search(const Inventory *inv)
{
    Liquor **view = create_view(inv);
    if (view == NULL) {
        return;
    }

    Field field = choose_field();
    int found;

    if (is_text_field(field)) {
        char part[NAME_SIZE];
        read_text("Search for: ", part, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN, REQUIRED);
        found = search_text(inv, field, part, view);
    } else if (field == FIELD_CATEGORY) {
        Category category = BEER;
        read_category(&category, REQUIRED);
        found = search_range(inv, field, category, category, view);
    } else {
        double low, high;
        read_field_range(field, &low, &high);
        found = search_range(inv, field, low, high, view);
    }

    print_results(view, found, inv->count);
    free(view);
}

void menu_filter(const Inventory *inv)
{
    Liquor **view = create_view(inv);
    if (view == NULL) {
        return;
    }

    Category category = CATEGORY_COUNT;
    char country[COUNTRY_SIZE] = "";
    double low, high;

    printf("Press Enter to skip a condition.\n");
    read_category(&category, OPTIONAL);
    read_text("Country: ", country, COUNTRY_SIZE, MIN_TEXT_LEN, MAX_COUNTRY_LEN, OPTIONAL);
    printf("Price\n");
    read_double_range(MIN_PRICE, MAX_PRICE, &low, &high);

    int found = filter_products(inv, category, country, low, high, view);
    print_results(view, found, inv->count);
    free(view);
}

void menu_sort(const Inventory *inv)
{
    Liquor **view = create_view(inv);
    if (view == NULL) {
        return;
    }

    Field field = choose_field();
    int order;
    read_int("Order (1. ascending, 2. descending): ", 1, 2, &order, REQUIRED);

    fill_view(inv, view);
    sort_view(view, inv->count, field, order == 2);
    print_table(view, inv->count);
    free(view);
}

// abv and expiry date depend on the category
void edit_category(Liquor *l)
{
    read_category(&l->category, OPTIONAL);

    if (l->abv < min_abv[l->category] || l->abv > max_abv[l->category]) {
        printf("ABV does not fit this category.\n");
        read_abv(l, REQUIRED);
    }

    if (!has_expiry(l->category)) {
        Date none = {0, 0, 0};
        l->expiry_date = none;
    } else if (l->expiry_date.day == 0) {
        printf("This category needs an expiry date.\n");
        read_expiry_date(l->bottled_date, &l->expiry_date, REQUIRED);
    }
}

void edit_bottled_date(Liquor *l)
{
    read_bottled_date(&l->bottled_date, OPTIONAL);

    if (has_expiry(l->category) &&
        compare_dates(l->expiry_date, l->bottled_date) <= 0) {
        printf("Expiry date must be after the bottled date.\n");
        read_expiry_date(l->bottled_date, &l->expiry_date, REQUIRED);
    }
}

void edit_field(Liquor *l, int choice)
{
    switch (choice) {
    case 1:
        read_text("Name: ", l->name, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN, OPTIONAL);
        break;
    case 2:
        edit_category(l);
        break;
    case 3:
        read_text("Producer: ", l->origin.producer, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN, OPTIONAL);
        break;
    case 4:
        read_country("Country: ", l->origin.country, OPTIONAL);
        break;
    case 5:
        read_abv(l, OPTIONAL);
        break;
    case 6:
        read_int("Volume (ml): ", MIN_VOLUME, MAX_VOLUME, &l->volume_ml, OPTIONAL);
        break;
    case 7:
        read_double("Price: ", MIN_PRICE, MAX_PRICE, &l->price, OPTIONAL);
        break;
    case 8:
        read_int("Stock: ", MIN_STOCK, MAX_STOCK, &l->stock, OPTIONAL);
        break;
    case 9:
        edit_bottled_date(l);
        break;
    case 10:
        read_text("Supplier: ", l->supplier.name, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN, OPTIONAL);
        break;
    case 11:
        read_phone("Supplier phone (+994501234567): ", l->supplier.phone, OPTIONAL);
        break;
    case 12:
        if (has_expiry(l->category)) {
            read_expiry_date(l->bottled_date, &l->expiry_date, OPTIONAL);
        } else {
            printf("This category has no expiry date.\n");
        }
        break;
    }
}

int print_changes(const Liquor *a, const Liquor *b)
{
    int changes = 0;

    if (strcmp(a->name, b->name) != 0) {
        printf("Name:          %s -> %s\n", a->name, b->name);
        changes++;
    }
    if (a->category != b->category) {
        printf("Category:      %s -> %s\n",
               category_names[a->category], category_names[b->category]);
        changes++;
    }
    if (strcmp(a->origin.producer, b->origin.producer) != 0) {
        printf("Producer:      %s -> %s\n", a->origin.producer, b->origin.producer);
        changes++;
    }
    if (strcmp(a->origin.country, b->origin.country) != 0) {
        printf("Country:       %s -> %s\n", a->origin.country, b->origin.country);
        changes++;
    }
    if (a->abv != b->abv) {
        printf("ABV:           %.2f -> %.2f\n", a->abv, b->abv);
        changes++;
    }
    if (a->volume_ml != b->volume_ml) {
        printf("Volume:        %d -> %d\n", a->volume_ml, b->volume_ml);
        changes++;
    }
    if (a->price != b->price) {
        printf("Price:         %.2f -> %.2f\n", a->price, b->price);
        changes++;
    }
    if (a->stock != b->stock) {
        printf("Stock:         %d -> %d\n", a->stock, b->stock);
        changes++;
    }
    if (compare_dates(a->bottled_date, b->bottled_date) != 0) {
        char old_date[DATE_SIZE], new_date[DATE_SIZE];
        format_date(a->bottled_date, old_date);
        format_date(b->bottled_date, new_date);
        printf("Bottled date:  %s -> %s\n", old_date, new_date);
        changes++;
    }
    if (strcmp(a->supplier.name, b->supplier.name) != 0) {
        printf("Supplier:      %s -> %s\n", a->supplier.name, b->supplier.name);
        changes++;
    }
    if (strcmp(a->supplier.phone, b->supplier.phone) != 0) {
        printf("Phone:         %s -> %s\n", a->supplier.phone, b->supplier.phone);
        changes++;
    }
    if (compare_dates(a->expiry_date, b->expiry_date) != 0) {
        char old_date[DATE_SIZE], new_date[DATE_SIZE];
        format_date(a->expiry_date, old_date);
        format_date(b->expiry_date, new_date);
        printf("Expiry date:   %s -> %s\n", old_date, new_date);
        changes++;
    }

    return changes;
}

void menu_edit(Inventory *inv)
{
    int index = choose_product(inv);
    if (index == -1) {
        return;
    }

    Liquor edited = inv->items[index];
    int choice;

    do {
        printf("\n");
        print_card(&edited);
        printf("\n1. Name      2. Category   3. Producer       4. Country\n");
        printf("5. ABV       6. Volume     7. Price          8. Stock\n");
        printf("9. Bottled  10. Supplier  11. Phone         12. Expiry\n");
        printf("0. Done\n");
        read_int("Field to edit: ", 0, LAST_EDIT_CHOICE, &choice, REQUIRED);
        if (choice != 0) {
            printf("Press Enter to keep the old value.\n");
            edit_field(&edited, choice);
        }
    } while (choice != 0);

    printf("\n");
    if (print_changes(&inv->items[index], &edited) == 0) {
        printf("Nothing changed.\n");
        return;
    }
    if (!read_yes_no("Save these changes? (y/n): ")) {
        printf("Cancelled.\n");
        return;
    }

    remember_action(inv, ACTION_EDIT, inv->items[index]);
    inv->items[index] = edited;
    save_changes(inv);
}

void menu_delete(Inventory *inv)
{
    int index = choose_product(inv);
    if (index == -1) {
        return;
    }

    Liquor l = inv->items[index];
    print_card(&l);
    if (l.stock > 0) {
        printf(COLOR_YELLOW "Warning: still has %d bottles in stock." COLOR_RESET "\n", l.stock);
    }
    if (!read_yes_no("Delete this product? (y/n): ")) {
        printf("Cancelled.\n");
        return;
    }

    remember_action(inv, ACTION_DELETE, l);
    delete_at(inv, index);
    save_changes(inv);
}

void menu_undo(Inventory *inv)
{
    const char action_names[][10] = {"nothing", "add", "edit", "delete"};

    if (inv->last_action == ACTION_NONE) {
        printf("Nothing to undo.\n");
        return;
    }

    printf("Last change: %s product %d (%s)\n", action_names[inv->last_action],
           inv->old_copy.id, inv->old_copy.name);
    if (!read_yes_no("Undo it? (y/n): ")) {
        printf("Cancelled.\n");
        return;
    }

    if (undo_last(inv)) {
        save_changes(inv);
    } else {
        print_error("Could not undo.");
    }
}

void menu_backup(const Inventory *inv)
{
    if (backup_to_binary(inv, BACKUP_FILE)) {
        print_success("Backup created.");
    } else {
        print_error("Could not write " BACKUP_FILE ".");
    }
}

void menu_restore(Inventory *inv)
{
    if (!read_yes_no("Replace all current products with the backup? (y/n): ")) {
        printf("Cancelled.\n");
        return;
    }

    if (restore_from_binary(inv, BACKUP_FILE)) {
        print_success("Backup restored.");
        save_changes(inv);
    } else {
        print_error("No valid backup found.");
    }
}

void print_menu(int count)
{
    printf("\n" COLOR_BOLD "===== LIQUOR STORE =====" COLOR_RESET);
    printf("   Total products: %d\n", count);
    printf(" 1. Add product\n");
    printf(" 2. Show all products\n");
    printf(" 3. Show product details\n");
    printf(" 4. Search by one field\n");
    printf(" 5. Filter products\n");
    printf(" 6. Sort products\n");
    printf(" 7. Edit product\n");
    printf(" 8. Delete product\n");
    printf(" 9. Undo last change\n");
    printf("10. Statistics\n");
    printf("11. Backup data\n");
    printf("12. Restore from backup\n");
    printf(" 0. Exit\n");
}

void run_menu(void)
{
    Inventory inv;
    int choice;

    inventory_init(&inv);
    if (!load_from_file(&inv, DATA_FILE)) {
        printf("Could not open %s, starting with an empty list.\n", DATA_FILE);
    }

    do {
        print_menu(inv.count);
        read_int("Choice: ", 0, LAST_CHOICE, &choice, REQUIRED);
        printf("\n");

        switch (choice) {
        case 1: menu_add(&inv); break;
        case 2: menu_show_all(&inv); break;
        case 3: menu_details(&inv); break;
        case 4: menu_search(&inv); break;
        case 5: menu_filter(&inv); break;
        case 6: menu_sort(&inv); break;
        case 7: menu_edit(&inv); break;
        case 8: menu_delete(&inv); break;
        case 9: menu_undo(&inv); break;
        case 10: print_statistics(&inv); break;
        case 11: menu_backup(&inv); break;
        case 12: menu_restore(&inv); break;
        case 0: printf("Goodbye!\n"); break;
        }
    } while (choice != 0);

    inventory_free(&inv);
}
