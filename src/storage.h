#ifndef STORAGE_H
#define STORAGE_H

#include "inventory.h"

#define DATA_FILE "data/liquors.txt"
#define BACKUP_FILE "data/backup.bin"

#define FILE_LINE_SIZE 512
#define PART_COUNT 13
#define MAX_ID 999999999

int is_valid_liquor(const Liquor *l);
int split_line(char line[], char *parts[], int max_parts);
int parse_line(char line[], Liquor *l);

// these return 1 on success, 0 on failure
int save_to_file(const Inventory *inv, const char path[]);
int load_from_file(Inventory *inv, const char path[]);
int backup_to_binary(const Inventory *inv, const char path[]);
int restore_from_binary(Inventory *inv, const char path[]);

#endif
