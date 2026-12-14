#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#include "common.h"

static void trim_newline(char *s)
{
    size_t len;
    if (s == NULL) {
        return;
    }
    len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

int read_line(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    trim_newline(buf);
    return 1;
}

int read_int(const char *prompt, int *value)
{
    char buf[64];
    char *end = NULL;
    long v;

    if (!read_line(prompt, buf, sizeof(buf))) {
        return 0;
    }
    if (buf[0] == '\0') {
        printf("Įvestis negali būti tuščia.\n");
        return 0;
    }

    errno = 0;
    v = strtol(buf, &end, 10);
    if (errno == ERANGE || end == buf || *end != '\0' ||
        v < INT_MIN || v > INT_MAX) {
        printf("Neteisingas skaičius.\n");
        return 0;
    }

    *value = (int)v;
    return 1;
}

int read_datetime(const char *prompt, char *out, size_t out_size)
{
    char buf[64];
    int year, month, day, hour, minute;

    if (!read_line(prompt, buf, sizeof(buf))) {
        return 0;
    }
    if (sscanf(buf, "%d-%d-%d %d:%d",
               &year, &month, &day, &hour, &minute) != 5) {
        printf("Neteisingas formatas. Naudokite YYYY-MM-DD HH:MI\n");
        return 0;
    }
    if (year < 2000 || year > 2100 ||
        month < 1 || month > 12 ||
        day < 1 || day > 31 ||
        hour < 0 || hour > 23 ||
        minute < 0 || minute > 59) {
        printf("Neteisinga datos arba laiko reikšmė.\n");
        return 0;
    }

    snprintf(out, out_size, "%04d-%02d-%02d %02d:%02d:00",
             year, month, day, hour, minute);
    return 1;
}

void print_header(const char *title)
{
    printf("\n=== %s ===\n", title);
}

