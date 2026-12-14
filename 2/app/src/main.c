#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#include "common.h"
#include "db.h"
#include "search.h"
#include "reservation.h"

static void print_menu(void)
{
    printf("\n");
    printf("==============================================\n");
    printf(" Automobilių nuomos sistema\n");
    printf("==============================================\n");
    printf(" 1. Ieškoti laisvų automobilių\n");
    printf(" 2. Sukurti rezervaciją\n");
    printf(" 3. Atšaukti rezervaciją\n");
    printf(" 4. Ištrinti atšauktą rezervaciją\n");
    printf(" 0. Baigti darbą\n");
    printf("----------------------------------------------\n");
}

int main(void)
{
    char choice[16];

    setlocale(LC_ALL, "");

    if (!connect_db()) {
        return 1;
    }

    for (;;) {
        print_menu();
        if (!read_line("Pasirinkimas: ", choice, sizeof(choice))) {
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
            printf("Neteisingas pasirinkimas.\n");
        }
    }

    disconnect_db();
    return 0;
}
