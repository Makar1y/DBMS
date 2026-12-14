#!/bin/sh
# paleidžia automobilių nuomos programą
#
# Numatytoji MIF aplinka:
#   PGHOST=pgsql2.mif
#   PGDATABASE=studentu
#   PGUSER=masi2289
#
# Slaptažodį galima nurodyti:
#   PGPASSWORD=... ./run.sh
#   DB_PASSWORD=... ./run.sh
#   DB_PASSFILE=/kelias/iki/slaptazodzio ./run.sh
#
# Jei norite naudoti kitą DB:
#   PGHOST=... PGDATABASE=... PGUSER=... ./run.sh

set -eu

cd "$(dirname "$0")"

if [ ! -x car_rental ] || [ -n "$(find src -type f \( -name '*.c' -o -name '*.h' \) -newer car_rental -print -quit)" ]; then
    ./build.sh
fi

export PGHOST="${PGHOST:-pgsql2.mif}"
export PGDATABASE="${PGDATABASE:-studentu}"
export PGUSER="${PGUSER:-masi2289}"

if [ -z "${PGPASSWORD:-}" ]; then
    if [ -n "${DB_PASSWORD:-}" ]; then
        PGPASSWORD="$DB_PASSWORD"
    elif [ -f "${DB_PASSFILE:-../.passwd}" ]; then
        PGPASSWORD=$(head -n 1 "${DB_PASSFILE:-../.passwd}")
    elif [ -f .passwd ]; then
        PGPASSWORD=$(head -n 1 .passwd)
    fi

    if [ -n "${PGPASSWORD:-}" ]; then
        export PGPASSWORD
    fi
fi

exec ./car_rental
