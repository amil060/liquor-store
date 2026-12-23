#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"
#include "storage.h"

// checks that phone matches +994 50 123 45 67 format
int is_valid_saved_phone(const char phone[])
{
    char raw[PHONE_SIZE];
    char formatted[PHONE_SIZE];
    int len = 0;

    for (int i = 0; phone[i] != '\0'; i++) {
        if (phone[i] != ' ') {
            if (len >= PHONE_SIZE - 1) {
                return 0;
            }
            raw[len++] = phone[i];
        }
    }
    raw[len] = '\0';

    if (!is_valid_phone(raw)) {
        return 0;
    }

    format_phone(raw, formatted);
    if (strcmp(phone, formatted) != 0) {
        return 0;
    }
    return 1;
}

int has_valid_dates(const Liquor *l)
{
    Date none = {0, 0, 0};

    if (!is_valid_date(l->bottled_date)) {
        return 0;
    }
    if (compare_dates(l->bottled_date, get_today()) > 0) {
        return 0;
    }

    if (!has_expiry(l->category)) {
        if (compare_dates(l->expiry_date, none) != 0) {
            return 0;
        }
        return 1;
    }

    if (!is_valid_date(l->expiry_date)) {
        return 0;
    }
    if (compare_dates(l->expiry_date, l->bottled_date) <= 0) {
        return 0;
    }
    return 1;
}

int is_valid_liquor(const Liquor *l)
{
    if (l->id < FIRST_ID || l->id > MAX_ID) {
        return 0;
    }
    if (l->category < 0 || l->category >= CATEGORY_COUNT) {
        return 0;
    }

    if (!is_valid_text(l->name, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN)) {
        return 0;
    }
    if (!is_valid_text(l->origin.producer, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN)) {
        return 0;
    }
    if (!is_valid_text(l->supplier.name, NAME_SIZE, MIN_TEXT_LEN, MAX_TEXT_LEN)) {
        return 0;
    }
    if (!is_valid_country(l->origin.country)) {
        return 0;
    }
    if (!is_valid_saved_phone(l->supplier.phone)) {
        return 0;
    }

    if (l->abv < min_abv[l->category] || l->abv > max_abv[l->category]) {
        return 0;
    }
    if (l->price < MIN_PRICE || l->price > MAX_PRICE) {
        return 0;
    }
    if (l->volume_ml < MIN_VOLUME || l->volume_ml > MAX_VOLUME) {
        return 0;
    }
    if (l->stock < MIN_STOCK || l->stock > MAX_STOCK) {
        return 0;
    }

    return has_valid_dates(l);
}

int split_line(char line[], char *parts[], int max_parts)
{
    int count = 1;
    parts[0] = line;

    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == ';') {
            if (count == max_parts) {
                return max_parts + 1;
            }
            line[i] = '\0';
            parts[count] = &line[i + 1];
            count++;
        }
    }
    return count;
}

int copy_text(char dest[], const char text[], int size)
{
    if ((int)strlen(text) >= size) {
        return 0;
    }
    strcpy(dest, text);
    return 1;
}

int parse_line(char line[], Liquor *l)
{
    char *parts[PART_COUNT];
    Date none = {0, 0, 0};

    if (split_line(line, parts, PART_COUNT) != PART_COUNT) {
        return 0;
    }
    for (int i = 0; i < PART_COUNT; i++) {
        trim(parts[i]);
    }

    if (!is_valid_int_text(parts[0]) || !is_valid_double_text(parts[5]) ||
        !is_valid_int_text(parts[6]) || !is_valid_double_text(parts[7]) ||
        !is_valid_int_text(parts[8])) {
        return 0;
    }

    if (!copy_text(l->name, parts[1], NAME_SIZE) ||
        !copy_text(l->origin.producer, parts[3], NAME_SIZE) ||
        !copy_text(l->origin.country, parts[4], COUNTRY_SIZE) ||
        !copy_text(l->supplier.name, parts[10], NAME_SIZE) ||
        !copy_text(l->supplier.phone, parts[11], PHONE_SIZE)) {
        return 0;
    }

    int cat = category_from_text(parts[2]);
    if (cat == -1) {
        return 0;
    }
    if (!parse_date(parts[9], &l->bottled_date)) {
        return 0;
    }

    l->expiry_date = none;
    if (strcmp(parts[12], "0/0/0") != 0) {
        if (!parse_date(parts[12], &l->expiry_date)) {
            return 0;
        }
    }

    l->id = atoi(parts[0]);
    l->category = cat;
    l->abv = atof(parts[5]);
    l->volume_ml = atoi(parts[6]);
    l->price = atof(parts[7]);
    l->stock = atoi(parts[8]);

    return is_valid_liquor(l);
}

int save_to_file(const Inventory *inv, const char path[])
{
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return 0;
    }

    fprintf(file, "%d\n", inv->count);
    for (int i = 0; i < inv->count; i++) {
        Liquor l = inv->items[i];

        fprintf(file, "%d;%s;%s;%s;%s;",
                l.id, l.name, category_names[l.category],
                l.origin.producer, l.origin.country);
        fprintf(file, "%.2f;%d;%.2f;%d;",
                l.abv, l.volume_ml, l.price, l.stock);
        fprintf(file, "%d/%d/%d;",
                l.bottled_date.day, l.bottled_date.month, l.bottled_date.year);
        fprintf(file, "%s;%s;",
                l.supplier.name, l.supplier.phone);
        fprintf(file, "%d/%d/%d\n",
                l.expiry_date.day, l.expiry_date.month, l.expiry_date.year);
    }

    int failed = ferror(file);
    if (fclose(file) != 0 || failed) {
        return 0;
    }
    return 1;
}

void skip_line(FILE *file)
{
    int ch = fgetc(file);
    while (ch != '\n' && ch != EOF) {
        ch = fgetc(file);
    }
}

int load_from_file(Inventory *inv, const char path[])
{
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }

    char line[FILE_LINE_SIZE];
    int line_num = 0;
    int expected = -1;

    while (fgets(line, FILE_LINE_SIZE, file) != NULL) {
        line_num++;

        int too_long = 0;
        if (strchr(line, '\n') == NULL && !feof(file)) {
            too_long = 1;
            skip_line(file);
        }

        trim(line);
        if (line[0] == '\0') {
            continue;
        }

        if (line_num == 1 && is_valid_int_text(line)) {
            expected = atoi(line);
            continue;
        }

        Liquor item = {0};
        if (too_long || !parse_line(line, &item) || insert_by_id(inv, item) == -1) {
            printf(COLOR_YELLOW "Warning: line %d skipped." COLOR_RESET "\n", line_num);
        }
    }

    fclose(file);

    if (expected != -1 && expected != inv->count) {
        printf(COLOR_YELLOW "Warning: file says %d products, loaded %d." COLOR_RESET "\n",
               expected, inv->count);
    }
    return 1;
}

int backup_to_binary(const Inventory *inv, const char path[])
{
    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        return 0;
    }

    if (fwrite(&inv->count, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    if (inv->count > 0) {
        int written = fwrite(inv->items, sizeof(Liquor), inv->count, file);
        if (written != inv->count) {
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        return 0;
    }
    return 1;
}

// make sure strings end with '\0' in case binary file is corrupted
void end_texts(Liquor *l)
{
    l->name[NAME_SIZE - 1] = '\0';
    l->origin.producer[NAME_SIZE - 1] = '\0';
    l->origin.country[COUNTRY_SIZE - 1] = '\0';
    l->supplier.name[NAME_SIZE - 1] = '\0';
    l->supplier.phone[PHONE_SIZE - 1] = '\0';
}

int restore_from_binary(Inventory *inv, const char path[])
{
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        return 0;
    }

    int count = 0;
    if (fread(&count, sizeof(int), 1, file) != 1 || count < 0) {
        fclose(file);
        return 0;
    }

    Inventory restored;
    inventory_init(&restored);

    for (int i = 0; i < count; i++) {
        Liquor item;
        if (fread(&item, sizeof(Liquor), 1, file) != 1) {
            fclose(file);
            inventory_free(&restored);
            return 0;
        }

        end_texts(&item);
        if (!is_valid_liquor(&item) || insert_by_id(&restored, item) == -1) {
            fclose(file);
            inventory_free(&restored);
            return 0;
        }
    }

    fclose(file);

    // keep next_id moving forward so old ids are not reused
    if (inv->next_id > restored.next_id) {
        restored.next_id = inv->next_id;
    }

    inventory_free(inv);
    *inv = restored;
    return 1;
}
