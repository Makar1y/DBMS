#!/bin/sh
# Kompiliuoja ECPG programą.
#
# Naudojimas:
#   ./build.sh
#
# Jei reikia, galima nurodyti:
#   ECPG=/path/to/ecpg CC=gcc PG_INCLUDEDIR=... PG_LIBDIR=... ./build.sh

set -eu

cd "$(dirname "$0")"

ECPG="${ECPG:-ecpg}"
CC="${CC:-cc}"

if ! command -v "$ECPG" >/dev/null 2>&1; then
    echo "Nerastas ecpg. Įdiekite PostgreSQL client/dev paketą." >&2
    exit 1
fi

if command -v pg_config >/dev/null 2>&1; then
    INCLUDEDIR=$(pg_config --includedir)
    LIBDIR=$(pg_config --libdir)
else
    ECPG_PATH=$(command -v "$ECPG")
    PREFIX=$(dirname "$(dirname "$ECPG_PATH")")
    INCLUDEDIR="${PG_INCLUDEDIR:-$PREFIX/include}"
    LIBDIR="${PG_LIBDIR:-$PREFIX/lib}"
fi

echo "ecpg:        $ECPG"
echo "include dir: $INCLUDEDIR"
echo "library dir: $LIBDIR"

# Failai, kuriuose yra EXEC SQL (juos pirmiausia apdoroja ecpg).
SQL_SOURCES="
src/db.c
src/catalog.c
src/search.c
src/reservation.c
"

# Grynos C dalys (be EXEC SQL).
C_SOURCES="
src/input.c
src/main.c
"

rm -rf build
mkdir -p build

for src in $SQL_SOURCES; do
    base=$(basename "$src" .c)
    "$ECPG" -o "build/$base.c" "$src"
done

"$CC" -std=c99 -Wall -Wextra \
    -Isrc \
    -I"$INCLUDEDIR" \
    -o car_rental build/*.c $C_SOURCES \
    -L"$LIBDIR" -lecpg

echo "Sukurta: $(pwd)/car_rental"
