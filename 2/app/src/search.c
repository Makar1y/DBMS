#include <stdio.h>

EXEC SQL INCLUDE sqlca;

EXEC SQL BEGIN DECLARE SECTION;
int srch_location_id;
char srch_start_in[32];
char srch_end_in[32];

int srch_car_id;
char srch_car_registration[16];
char srch_car_brand[64];
char srch_car_model[64];
char srch_car_category[8];
char srch_car_price[32];
EXEC SQL END DECLARE SECTION;

#include "common.h"
#include "catalog.h"
#include "search.h"
#include "db.h"

void search_available_cars(void)
{
    int found = 0;

    if (!list_locations()) {
        return;
    }
    if (!read_int("Pasirinkite vietos ID: ", &srch_location_id)) {
        return;
    }
    if (!read_datetime("Nuo (YYYY-MM-DD HH:MI): ", srch_start_in, sizeof(srch_start_in))) {
        return;
    }
    if (!read_datetime("Iki (YYYY-MM-DD HH:MI): ", srch_end_in, sizeof(srch_end_in))) {
        return;
    }

    EXEC SQL DECLARE cur_search CURSOR FOR
        SELECT c.id,
               c.registration_nr,
               c.brand,
               c.model,
               c.required_category,
               c.price::text
        FROM car c
        JOIN car_location cl ON cl.car_id = c.id
        JOIN location l      ON l.id = cl.location_id
        WHERE l.id = :srch_location_id
          AND c.status = 'available'
          AND cl.from_time <= CAST(:srch_start_in AS timestamp)
          AND (cl.to_time IS NULL OR
               cl.to_time > CAST(:srch_start_in AS timestamp))
          AND NOT EXISTS (
              SELECT 1
              FROM reservation r
              WHERE r.car_id = c.id
                AND r.status = 'active'
                AND CAST(:srch_start_in AS timestamp) < r.end_time
                AND CAST(:srch_end_in AS timestamp) > r.start_time
          )
        ORDER BY c.brand, c.model;

    EXEC SQL OPEN cur_search;
    if (!sql_ok("OPEN cur_search")) {
        return;
    }

    print_header("Laisvi automobiliai pasirinktoje vietoje");
    printf("%-5s %-14s %-14s %-14s %-8s %-10s\n",
           "ID", "Valst. nr.", "Markė", "Modelis", "Kat.", "Kaina/km");

    for (;;) {
        EXEC SQL FETCH cur_search
            INTO :srch_car_id, :srch_car_registration, :srch_car_brand, :srch_car_model,
                 :srch_car_category, :srch_car_price;

        if (sqlca.sqlcode == 100) {
            break;
        }
        if (!sql_ok("FETCH cur_search")) {
            EXEC SQL CLOSE cur_search;
            return;
        }

        printf("%-5d %-14s %-14s %-14s %-8s %-10s\n",
               srch_car_id, srch_car_registration, srch_car_brand, srch_car_model,
               srch_car_category, srch_car_price);
        found = 1;
    }

    EXEC SQL CLOSE cur_search;
    if (!found) {
        printf("(laisvų automobilių pagal šią vietą ir laikotarpį nerasta)\n");
    }
}

