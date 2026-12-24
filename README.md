# Liquor Store Management System

Console application written in C for managing the inventory of a liquor store.
CSCI 1101 (Programming Principles I) term project, ADA University.

## Features

- Add, edit and delete products, with undo for the last change
- Show all products in a table, or one product in detail
- Search by any field, filter by category, country and price
- Sort by any field, ascending or descending
- Statistics: total bottles, inventory value, products by category
- Automatic saving to a text file, binary backup and restore
- Command line options for quick search and listing

## Build and Run

Run all commands from the project folder, because the program opens
`data/liquors.txt` from there.

macOS / Linux:

```bash
gcc -Wall -Wextra src/*.c -o liquor_store
./liquor_store
```

Windows (Command Prompt, with GCC installed):

```bat
gcc -Wall -Wextra src/main.c src/menu.c src/cli.c src/liquor.c src/input.c src/inventory.c src/storage.c src/display.c src/search.c src/sort.c -o liquor_store.exe
chcp 65001
liquor_store.exe
```

`chcp 65001` is needed to show letters like `ş` and `ə` correctly.
The product table is 107 characters wide, so use a wide terminal window.

## Command Line Options

| Command | Result |
|---|---|
| `./liquor_store` | open the menu |
| `./liquor_store --help` | show usage and field names |
| `./liquor_store --count` | show the number of products |
| `./liquor_store --search FIELD TEXT` | search in a text field or category |
| `./liquor_store --search FIELD MIN MAX` | search in a number field |
| `./liquor_store --list` | list all products |
| `./liquor_store --list FIELD asc\|desc` | list sorted products |

Examples:

```bash
./liquor_store --search country "united k"
./liquor_store --search price 20 40
./liquor_store --list price desc
```

The exit code is `0` on success and `1` on an error.

## Category Rules

| Category | ABV (%) | Expiry Date |
|---|---|---|
| Beer | 0-15 | Yes |
| Wine | 5-22 | Yes |
| Champagne | 5-15 | Yes |
| Liqueur | 15-55 | Yes |
| Vodka, Gin, Tequila | 35-60 | No |
| Whiskey, Cognac | 40-70 | No |
| Rum | 35-80 | No |

## Input Formats

- **Date:** `D/M/YYYY` (e.g. `15/3/2020`)
- **Phone:** `+994XXXXXXXXX` (e.g. `+994501234567`, saved as `+994 50 123 45 67`)

## Data File

`data/liquors.txt` starts with the number of products, then has one product per line:

```text
id;name;category;producer;country;abv;volume;price;stock;bottled;supplier;phone;expiry
1003;Heineken;BEER;Heineken NV;Netherlands;5.00;330;2.50;120;10/9/2026;Agro Trade;+994 55 765 43 21;10/6/2027
```

`0/0/0` means the product has no expiry date. Invalid lines are skipped with a warning.
The backup is saved to `data/backup.bin`.

## Project Structure

| Files (in `src/`) | Purpose |
|---|---|
| `main.c` | starts the menu or the command line mode |
| `menu` | interactive menu |
| `cli` | command line options |
| `liquor` | structs, category rules, date helpers |
| `input` | reading and checking user input |
| `inventory` | dynamic product list, undo, statistics |
| `storage` | text file, binary backup and restore |
| `display` | product table and product card |
| `search` | search and filter |
| `sort` | bubble sort by any field |

## Known Limits

- Undo works only for the last add, edit or delete.
- Search ignores upper and lower case only for English letters.
- When sorting by expiry, products without an expiry date count as 0.
