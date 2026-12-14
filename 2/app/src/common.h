#ifndef CAR_RENTAL_COMMON_H
#define CAR_RENTAL_COMMON_H

#include <stddef.h>

int read_line(const char *prompt, char *buf, size_t size);
int read_int(const char *prompt, int *value);
int read_datetime(const char *prompt, char *out, size_t out_size);
void print_header(const char *title);

#endif
