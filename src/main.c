#include "cli.h"
#include "menu.h"

int main(int argc, char *argv[])
{
    if (argc > 1) {
        return run_cli(argc, argv);
    }

    run_menu();
    return 0;
}
