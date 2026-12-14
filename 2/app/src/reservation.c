#include <stdio.h>
#include <string.h>

EXEC SQL INCLUDE sqlca;

EXEC SQL BEGIN DECLARE SECTION;
int res_client_id;
int res_car_id;
int res_reservation_id;
int res_new_reservation_id;
char res_car_status[24];
char res_start_in[32];
char res_end_in[32];
EXEC SQL END DECLARE SECTION;

#include "common.h"
#include "catalog.h"
#include "reservation.h"
#include "db.h"

void create_reservation(void)
{
    if (!list_clients()) {
        return;
    }
    if (!read_int("Pasirinkite kliento ID: ", &res_client_id)) {
        return;
    }

    if (!list_cars()) {
        return;
    }
    if (!read_int("Pasirinkite automobilio ID: ", &res_car_id)) {
        return;
    }

    if (!read_datetime("Rezervacijos pradžia (YYYY-MM-DD HH:MI): ",
                       res_start_in, sizeof(res_start_in))) {
        return;
    }
    if (!read_datetime("Rezervacijos pabaiga (YYYY-MM-DD HH:MI): ",
                       res_end_in, sizeof(res_end_in))) {
        return;
    }

    EXEC SQL SELECT status
        INTO :res_car_status
        FROM car
        WHERE id = :res_car_id;

    if (sqlca.sqlcode == 100) {
        printf("Automobilis su ID %d nerastas.\n", res_car_id);
        return;
    }
    if (!sql_ok("SELECT car.status")) {
        return;
    }
    if (strcmp(res_car_status, "available") != 0) {
        printf("Automobilis nėra laisvas (būsena: %s).\n", res_car_status);
        return;
    }

    EXEC SQL COMMIT;  /* uždaro ankstesnę (read-only) transakciją */
    EXEC SQL BEGIN WORK;
    if (!sql_ok("BEGIN WORK")) {
        return;
    }

    EXEC SQL INSERT INTO reservation
        (client_id, car_id, start_time, end_time)
    VALUES
        (:res_client_id, :res_car_id,
         CAST(:res_start_in AS timestamp),
         CAST(:res_end_in AS timestamp));

    if (!sql_ok("INSERT reservation")) {
        EXEC SQL ROLLBACK;
        return;
    }

    EXEC SQL SELECT currval(pg_get_serial_sequence('reservation', 'id'))
        INTO :res_new_reservation_id;

    if (!sql_ok("SELECT currval reservation")) {
        EXEC SQL ROLLBACK;
        return;
    }

    EXEC SQL UPDATE car
        SET status = 'reserved'
        WHERE id = :res_car_id;

    if (!sql_ok("UPDATE car.status")) {
        EXEC SQL ROLLBACK;
        return;
    }

    EXEC SQL COMMIT;
    if (!sql_ok("COMMIT reservation")) {
        return;
    }

    printf("Rezervacija sėkmingai sukurta. Rezervacijos ID = %d\n",
           res_new_reservation_id);
}

/* ------------------------------------------------------------------ */
/* 3. Rezervacijos atšaukimas                                          */
/*    Transakcija: UPDATE reservation + perskaičiuoti car.status.      */
/* ------------------------------------------------------------------ */

void cancel_reservation(void)
{
    long affected;

    if (!list_active_reservations()) {
        return;
    }
    if (!read_int("Pasirinkite atšaukiamos rezervacijos ID: ",
                  &res_reservation_id)) {
        return;
    }

    EXEC SQL SELECT car_id
        INTO :res_car_id
        FROM reservation
        WHERE id = :res_reservation_id
          AND status = 'active';

    if (sqlca.sqlcode == 100) {
        printf("Aktyvi rezervacija su ID %d nerasta.\n", res_reservation_id);
        return;
    }
    if (!sql_ok("SELECT reservation.car_id")) {
        return;
    }

    EXEC SQL COMMIT;  /* uždaro ankstesnę (read-only) transakciją */
    EXEC SQL BEGIN WORK;
    if (!sql_ok("BEGIN WORK")) {
        return;
    }

    EXEC SQL UPDATE reservation
        SET status = 'cancelled'
        WHERE id = :res_reservation_id
          AND status = 'active';

    if (!sql_ok("UPDATE reservation.status")) {
        EXEC SQL ROLLBACK;
        return;
    }

    affected = (long)sqlca.sqlerrd[2];
    if (affected == 0) {
        EXEC SQL ROLLBACK;
        printf("Rezervacija nebuvo atnaujinta.\n");
        return;
    }

    EXEC SQL UPDATE car
        SET status = CASE
            WHEN EXISTS (
                SELECT 1
                FROM reservation r
                WHERE r.car_id = :res_car_id
                  AND r.status = 'active'
            ) THEN 'reserved'
            ELSE 'available'
        END
        WHERE id = :res_car_id;

    if (!sql_ok("UPDATE car.status after cancel")) {
        EXEC SQL ROLLBACK;
        return;
    }

    EXEC SQL COMMIT;
    if (!sql_ok("COMMIT cancel")) {
        return;
    }

    printf("Rezervacija ID %d atšaukta.\n", res_reservation_id);
}

/* ------------------------------------------------------------------ */
/* 4. Atšauktos rezervacijos trynimas                                  */
/* ------------------------------------------------------------------ */

void delete_cancelled_reservation(void)
{
    long affected;

    if (!list_cancelled_reservations()) {
        return;
    }
    if (!read_int("Pasirinkite trinamos atšauktos rezervacijos ID: ",
                  &res_reservation_id)) {
        return;
    }

    EXEC SQL DELETE FROM reservation
        WHERE id = :res_reservation_id
          AND status = 'cancelled';

    if (!sql_ok("DELETE reservation")) {
        EXEC SQL ROLLBACK;
        return;
    }

    affected = (long)sqlca.sqlerrd[2];
    if (affected == 0) {
        EXEC SQL COMMIT;
        printf("Atšaukta rezervacija su ID %d nerasta.\n", res_reservation_id);
        return;
    }

    EXEC SQL COMMIT;
    if (!sql_ok("COMMIT delete")) {
        return;
    }

    printf("Atšaukta rezervacija ID %d ištrinta.\n", res_reservation_id);
}

