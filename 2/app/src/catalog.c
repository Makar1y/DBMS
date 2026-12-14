#include <stdio.h>

EXEC SQL INCLUDE sqlca;

EXEC SQL BEGIN DECLARE SECTION;
int location_id;
char location_name[128];
char location_city[64];

int client_id;
char client_name[64];
char client_surname[64];
char client_email[128];

int car_id;
char car_registration[16];
char car_brand[64];
char car_model[64];
char car_category[8];
char car_status[24];

int reservation_id;
char client_full_name[160];
char start_out[32];
char end_out[32];
EXEC SQL END DECLARE SECTION;

#include "common.h"
#include "catalog.h"
#include "db.h"

int list_locations(void)
{
    int found = 0;

    print_header("Stovėjimo vietos");
    printf("%-5s %-30s %-20s\n", "ID", "Pavadinimas", "Miestas");

    EXEC SQL DECLARE cur_locations CURSOR FOR
        SELECT id, name, city
        FROM location
        ORDER BY id;

    EXEC SQL OPEN cur_locations;
    if (!sql_ok("OPEN cur_locations")) {
        return 0;
    }

    for (;;) {
        EXEC SQL FETCH cur_locations
            INTO :location_id, :location_name, :location_city;

        if (sqlca.sqlcode == 100) {
            break;
        }
        if (!sql_ok("FETCH cur_locations")) {
            EXEC SQL CLOSE cur_locations;
            return 0;
        }

        printf("%-5d %-30s %-20s\n",
               location_id, location_name, location_city);
        found = 1;
    }

    EXEC SQL CLOSE cur_locations;
    if (!found) {
        printf("(nėra duomenų)\n");
    }
    return 1;
}

int list_clients(void)
{
    int found = 0;

    print_header("Klientai");
    printf("%-5s %-18s %-18s %-32s\n",
           "ID", "Vardas", "Pavardė", "El. paštas");

    EXEC SQL DECLARE cur_clients CURSOR FOR
        SELECT id, name, surname, email
        FROM client
        ORDER BY id;

    EXEC SQL OPEN cur_clients;
    if (!sql_ok("OPEN cur_clients")) {
        return 0;
    }

    for (;;) {
        EXEC SQL FETCH cur_clients
            INTO :client_id, :client_name, :client_surname, :client_email;

        if (sqlca.sqlcode == 100) {
            break;
        }
        if (!sql_ok("FETCH cur_clients")) {
            EXEC SQL CLOSE cur_clients;
            return 0;
        }

        printf("%-5d %-18s %-18s %-32s\n",
               client_id, client_name, client_surname, client_email);
        found = 1;
    }

    EXEC SQL CLOSE cur_clients;
    if (!found) {
        printf("(nėra duomenų)\n");
    }
    return 1;
}

int list_cars(void)
{
    int found = 0;

    print_header("Automobiliai");
    printf("%-5s %-14s %-14s %-14s %-8s %-12s\n",
           "ID", "Valst. nr.", "Markė", "Modelis", "Kat.", "Būsena");

    EXEC SQL DECLARE cur_cars CURSOR FOR
        SELECT id, registration_nr, brand, model, required_category, status
        FROM car
        ORDER BY id;

    EXEC SQL OPEN cur_cars;
    if (!sql_ok("OPEN cur_cars")) {
        return 0;
    }

    for (;;) {
        EXEC SQL FETCH cur_cars
            INTO :car_id, :car_registration, :car_brand, :car_model,
                 :car_category, :car_status;

        if (sqlca.sqlcode == 100) {
            break;
        }
        if (!sql_ok("FETCH cur_cars")) {
            EXEC SQL CLOSE cur_cars;
            return 0;
        }

        printf("%-5d %-14s %-14s %-14s %-8s %-12s\n",
               car_id, car_registration, car_brand, car_model,
               car_category, car_status);
        found = 1;
    }

    EXEC SQL CLOSE cur_cars;
    if (!found) {
        printf("(nėra duomenų)\n");
    }
    return 1;
}

int list_active_reservations(void)
{
    int found = 0;

    print_header("Aktyvios rezervacijos");
    printf("%-5s %-22s %-14s %-16s %-16s\n",
           "ID", "Klientas", "Automobilis", "Nuo", "Iki");

    EXEC SQL DECLARE cur_active CURSOR FOR
        SELECT r.id,
               c.name || ' ' || c.surname,
               ca.registration_nr,
               to_char(r.start_time, 'YYYY-MM-DD HH24:MI'),
               to_char(r.end_time,   'YYYY-MM-DD HH24:MI')
        FROM reservation r
        JOIN client c  ON c.id = r.client_id
        JOIN car ca    ON ca.id = r.car_id
        WHERE r.status = 'active'
        ORDER BY r.start_time, r.id;

    EXEC SQL OPEN cur_active;
    if (!sql_ok("OPEN cur_active")) {
        return 0;
    }

    for (;;) {
        EXEC SQL FETCH cur_active
            INTO :reservation_id, :client_full_name, :car_registration,
                 :start_out, :end_out;

        if (sqlca.sqlcode == 100) {
            break;
        }
        if (!sql_ok("FETCH cur_active")) {
            EXEC SQL CLOSE cur_active;
            return 0;
        }

        printf("%-5d %-22s %-14s %-16s %-16s\n",
               reservation_id, client_full_name, car_registration,
               start_out, end_out);
        found = 1;
    }

    EXEC SQL CLOSE cur_active;
    if (!found) {
        printf("(nėra aktyvių rezervacijų)\n");
    }
    return 1;
}

int list_cancelled_reservations(void)
{
    int found = 0;

    print_header("Atšauktos rezervacijos");
    printf("%-5s %-22s %-14s %-16s %-16s\n",
           "ID", "Klientas", "Automobilis", "Nuo", "Iki");

    EXEC SQL DECLARE cur_cancelled CURSOR FOR
        SELECT r.id,
               c.name || ' ' || c.surname,
               ca.registration_nr,
               to_char(r.start_time, 'YYYY-MM-DD HH24:MI'),
               to_char(r.end_time,   'YYYY-MM-DD HH24:MI')
        FROM reservation r
        JOIN client c  ON c.id = r.client_id
        JOIN car ca    ON ca.id = r.car_id
        WHERE r.status = 'cancelled'
        ORDER BY r.start_time, r.id;

    EXEC SQL OPEN cur_cancelled;
    if (!sql_ok("OPEN cur_cancelled")) {
        return 0;
    }

    for (;;) {
        EXEC SQL FETCH cur_cancelled
            INTO :reservation_id, :client_full_name, :car_registration,
                 :start_out, :end_out;

        if (sqlca.sqlcode == 100) {
            break;
        }
        if (!sql_ok("FETCH cur_cancelled")) {
            EXEC SQL CLOSE cur_cancelled;
            return 0;
        }

        printf("%-5d %-22s %-14s %-16s %-16s\n",
               reservation_id, client_full_name, car_registration,
               start_out, end_out);
        found = 1;
    }

    EXEC SQL CLOSE cur_cancelled;
    if (!found) {
        printf("(nėra atšauktų rezervacijų)\n");
    }
    return 1;
}

