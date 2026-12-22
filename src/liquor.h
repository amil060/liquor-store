#ifndef LIQUOR_H
#define LIQUOR_H

// buffer sizes
#define NAME_SIZE 50
#define COUNTRY_SIZE 30
#define PHONE_SIZE 20
#define CATEGORY_NAME_SIZE 10

// field limits
#define MIN_TEXT_LEN 1
#define MAX_TEXT_LEN 49
#define MIN_COUNTRY_LEN 2
#define MAX_COUNTRY_LEN 29

#define MIN_VOLUME 50
#define MAX_VOLUME 5000
#define MIN_PRICE 0.01
#define MAX_PRICE 10000.00
#define MIN_STOCK 0
#define MAX_STOCK 10000

#define MIN_YEAR 1900
#define MAX_EXPIRY_YEAR 2100

// inventory settings
#define MAX_PRODUCTS 100
#define FIRST_ID 1001

// tolerance for comparing doubles
#define EPSILON 0.001

// terminal colors
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BOLD "\033[1m"
#define COLOR_RESET "\033[0m"

// CATEGORY_COUNT is the number of categories
typedef enum {
    BEER,
    WINE,
    CHAMPAGNE,
    VODKA,
    WHISKEY,
    COGNAC,
    RUM,
    GIN,
    TEQUILA,
    LIQUEUR,
    CATEGORY_COUNT
} Category;

typedef enum {
    FIELD_ID,
    FIELD_NAME,
    FIELD_CATEGORY,
    FIELD_PRODUCER,
    FIELD_COUNTRY,
    FIELD_ABV,
    FIELD_VOLUME,
    FIELD_PRICE,
    FIELD_STOCK,
    FIELD_BOTTLED_DAY,
    FIELD_BOTTLED_MONTH,
    FIELD_BOTTLED_YEAR,
    FIELD_SUPPLIER,
    FIELD_PHONE,
    FIELD_EXPIRY_DAY,
    FIELD_EXPIRY_MONTH,
    FIELD_EXPIRY_YEAR,
    FIELD_COUNT
} Field;

// 0/0/0 means no date
typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char producer[NAME_SIZE];
    char country[COUNTRY_SIZE];
} Origin;

typedef struct {
    char name[NAME_SIZE];
    char phone[PHONE_SIZE];
} Supplier;

typedef struct {
    int id;
    char name[NAME_SIZE];
    Category category;
    Origin origin;
    double abv;
    int volume_ml;
    double price;
    int stock;
    Date bottled_date;
    Supplier supplier;
    Date expiry_date;
} Liquor;

extern const char category_names[CATEGORY_COUNT][CATEGORY_NAME_SIZE];
extern const double min_abv[CATEGORY_COUNT];
extern const double max_abv[CATEGORY_COUNT];

int category_from_text(const char text[]);
int has_expiry(Category c);

Date get_today(void);
int is_leap_year(int year);
int days_in_month(int month, int year);
int is_valid_date(Date d);
int compare_dates(Date a, Date b);

#endif
