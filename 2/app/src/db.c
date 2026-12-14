#include <stdio.h>

#include "db.h"

EXEC SQL INCLUDE sqlca;

EXEC SQL BEGIN DECLARE SECTION;
char db_name[64];
char db_user[64];
EXEC SQL END DECLARE SECTION;

int sql_ok(const char *context)
{
    if (sqlca.sqlcode < 0) {
        fprintf(stderr, "\nSQL error (%s): %s\n",
                context, sqlca.sqlerrm.sqlerrmc);
        return 0;
    }
    return 1;
}


int connect_db()
{
    snprintf(db_name, sizeof(db_name), "%s", PGDB);

    snprintf(db_user, sizeof(db_user), "%s", PGUSER);

    EXEC SQL CONNECT TO :db_name USER :db_user;
    if (!sql_ok("CONNECT")) {
        return 0;
    }

    EXEC SQL SET search_path TO masi2289, public;
    if (!sql_ok("SET search_path")) {
        EXEC SQL DISCONNECT ALL;
        return 0;
    }

    /* Transactions */
    EXEC SQL SET AUTOCOMMIT TO OFF;

    return 1;
}


void disconnect_db()
{
    EXEC SQL COMMIT;
    EXEC SQL DISCONNECT ALL;
}
