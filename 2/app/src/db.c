#include <stdio.h>
#include <stdlib.h>
#include <string.h>

EXEC SQL INCLUDE sqlca;

EXEC SQL BEGIN DECLARE SECTION;
char db_name[64];
char db_user[64];
EXEC SQL END DECLARE SECTION;

#include "db.h"

int sql_ok(const char *context)
{
    if (sqlca.sqlcode < 0) {
        fprintf(stderr, "\nSQL klaida (%s): %s\n",
                context, sqlca.sqlerrm.sqlerrmc);
        return 0;
    }
    return 1;
}


int connect_db(void)
{
    const char *env;

    env = getenv("PGDATABASE");
    snprintf(db_name, sizeof(db_name), "%s",
             (env != NULL && env[0] != '\0') ? env : "studentu");

    env = getenv("PGUSER");
    snprintf(db_user, sizeof(db_user), "%s",
             (env != NULL && env[0] != '\0') ? env : "masi2289");

    EXEC SQL CONNECT TO :db_name USER :db_user;
    if (!sql_ok("CONNECT")) {
        return 0;
    }

    EXEC SQL SET search_path TO masi2289, public;
    if (!sql_ok("SET search_path")) {
        EXEC SQL DISCONNECT ALL;
        return 0;
    }

    /* ECPG dirba su implicitine transakcija. Daugiasakiniams
       veiksmams prieš BEGIN WORK uždarome ankstesnę transakciją. */
    EXEC SQL SET AUTOCOMMIT TO OFF;

    return 1;
}


void disconnect_db(void)
{
    EXEC SQL COMMIT;
    EXEC SQL DISCONNECT ALL;
}
