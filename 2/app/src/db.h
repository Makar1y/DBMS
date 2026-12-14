#ifndef CAR_RENTAL_DB_H
#define CAR_RENTAL_DB_H

int connect_db(void);
void disconnect_db(void);
int sql_ok(const char *context);

#endif
