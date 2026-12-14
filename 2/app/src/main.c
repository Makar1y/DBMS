#include <stdio.h>
// #include <stdlib.h>
#include <string.h>
#include <locale.h>

#include "common.h"
#include "db.h"
#include "search.h"
#include "reservation.h"

static void print_menu()
{
    printf("\n");
    printf("==============================================\n");
    printf("               Car sharing system             \n");
    printf("==============================================\n");
    printf(" 1. Search available cars \n");
    printf(" 2. Create reservation \n");
    printf(" 3. Cancel reservation \n");
    printf(" 4. Delete canceled reservation \n");
    printf(" 0. Exit \n");
    printf("----------------------------------------------\n");
}

int main()
{
    char choice[16];

    setlocale(LC_ALL, "");

    if (!connect_db()) {
        return 1;
    }

    for (;;) {
        print_menu();
        if (!read_line("Enter operation: ", choice, sizeof(choice))) {
            break;
        }

        if (strcmp(choice, "0") == 0) {
            break;
        } else if (strcmp(choice, "1") == 0) {
            search_available_cars();
        } else if (strcmp(choice, "2") == 0) {
            create_reservation();
        } else if (strcmp(choice, "3") == 0) {
            cancel_reservation();
        } else if (strcmp(choice, "4") == 0) {
            delete_cancelled_reservation();
        } else {
            printf("Cant recognize %s as one of operations.\n", choice);
        }
    }

    disconnect_db();
    return 0;
}
