#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cli.h"
#include "display.h"
#include "input.h"
#include "menu.h"
#include "search.h"
#include "sort.h"
#include "storage.h"

void print_usage(const char program[])
{
    printf("Usage:\n");
    printf("  %s                            open the menu\n", program);
    printf("  %s --help                     show this help\n", program);
    printf("  %s --count                    show the number of products\n", program);
    printf("  %s --search FIELD TEXT        search in a text field or category\n", program);
    printf("  %s --search FIELD MIN MAX     search in a number field\n", program);
    printf("  %s --list                     list all products\n", program);
    printf("  %s --list FIELD asc|desc      list sorted products\n", program);

    printf("Fields:");
    for (int i = 0; i < FIELD_COUNT; i++) {
        printf(" %s", field_names[i]);
    }
    printf("\n");
}

// returns -1 if not found
int field_from_text(const char text[])
{
    for (int i = 0; i < FIELD_COUNT; i++) {
        if (strcmp(text, field_names[i]) == 0) {
            return i;
        }
    }
    print_error("Unknown field.");
    return -1;
}

// the functions below return 1 on success, 0 on wrong arguments

int search_by_text(const Inventory *inv, Field field, const char text[], Liquor *view[])
{
    int found;

    if (field == FIELD_CATEGORY) {
        int category = category_from_text(text);
        if (category == -1) {
            print_error("Unknown category.");
            return 0;
        }
        found = search_range(inv, field, category, category, view);
    } else {
        found = search_text(inv, field, text, view);
    }

    print_results(view, found, inv->count);
    return 1;
}

int search_by_range(const Inventory *inv, Field field, const char min_text[],
                    const char max_text[], Liquor *view[])
{
    if (!is_valid_double_text(min_text) || !is_valid_double_text(max_text)) {
        print_error("MIN and MAX must be numbers.");
        return 0;
    }

    double min = atof(min_text);
    double max = atof(max_text);
    if (min > max) {
        print_error("MIN cannot be greater than MAX.");
        return 0;
    }

    int found = search_range(inv, field, min, max, view);
    print_results(view, found, inv->count);
    return 1;
}

int cli_search(const Inventory *inv, int argc, char *argv[], Liquor *view[])
{
    if (argc < 4) {
        print_error("--search needs a field and a value.");
        return 0;
    }

    int field = field_from_text(argv[2]);
    if (field == -1) {
        return 0;
    }

    if (is_text_field(field) || field == FIELD_CATEGORY) {
        if (argc != 4) {
            print_error("This field needs one TEXT. Use quotes for many words.");
            return 0;
        }
        return search_by_text(inv, field, argv[3], view);
    }

    if (argc != 5) {
        print_error("This field needs MIN and MAX.");
        return 0;
    }
    return search_by_range(inv, field, argv[3], argv[4], view);
}

int cli_list(const Inventory *inv, int argc, char *argv[], Liquor *view[])
{
    fill_view(inv, view);

    if (argc != 2) {
        if (argc != 4) {
            print_error("--list needs a field and asc or desc.");
            return 0;
        }

        int field = field_from_text(argv[2]);
        if (field == -1) {
            return 0;
        }

        int descending = strcmp(argv[3], "desc") == 0;
        if (!descending && strcmp(argv[3], "asc") != 0) {
            print_error("Order must be asc or desc.");
            return 0;
        }
        sort_view(view, inv->count, field, descending);
    }

    print_table(view, inv->count);
    return 1;
}

int run_command(const Inventory *inv, int argc, char *argv[])
{
    if (strcmp(argv[1], "--count") == 0 && argc == 2) {
        printf("Total products: %d\n", inv->count);
        return 1;
    }

    int is_search = strcmp(argv[1], "--search") == 0;
    int is_list = strcmp(argv[1], "--list") == 0;
    if (!is_search && !is_list) {
        print_error("Unknown command.");
        return 0;
    }

    if (inv->count == 0) {
        printf("No products yet.\n");
        return 1;
    }
    Liquor **view = create_view(inv);
    if (view == NULL) {
        return 0;
    }

    int ok;
    if (is_search) {
        ok = cli_search(inv, argc, argv, view);
    } else {
        ok = cli_list(inv, argc, argv, view);
    }
    free(view);
    return ok;
}

// returns the exit code of the program
int run_cli(int argc, char *argv[])
{
    if (strcmp(argv[1], "--help") == 0) {
        print_usage(argv[0]);
        return 0;
    }

    Inventory inv;
    inventory_init(&inv);
    if (!load_from_file(&inv, DATA_FILE)) {
        print_error("Could not open " DATA_FILE ".");
        return 1;
    }

    int ok = run_command(&inv, argc, argv);
    inventory_free(&inv);

    if (!ok) {
        print_usage(argv[0]);
        return 1;
    }
    return 0;
}
