#ifndef CAR_RENTAL_DB_H
#define CAR_RENTAL_DB_H

#define PGDB "studentu"
#define PGUSER "masi2289"

int connect_db();
void disconnect_db();
int sql_ok(const char *context);

#endif
