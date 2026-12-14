# Dalykine sriti - automobiliu nuoma

## 1 d

Er modelis - [PNG](docs/er-model.png) | [Drawio](docs/er-model.drawio)

Reliacine schema - [PNG](docs/relational-schema.png) | [Drawio](docs/relational-schema.drawio)

## 2 d

- [01_create_tables.sql](sql/01_create_tables.sql) — lentelės ir apribojimai
- [02_create_indexes.sql](sql/02_create_indexes.sql) — indeksai
- [03_create_views.sql](sql/03_create_views.sql) — virtualiosios lentelės
- [04_create_materialized_view.sql](sql/04_create_materialized_view.sql) — materializuota virtualioji lentelė
- [05_create_triggers.sql](sql/05_create_triggers.sql) — trigeriai
- [06_data.sql](sql/06_data.sql) — testiniai duomenys
- [07_tests_constraints.sql](sql/07_tests_constraints.sql) — apribojimų ir numatytųjų reikšmių testai
- [08_tests_triggers.sql](sql/08_tests_triggers.sql) — trigerių testai
- [09_tests_views.sql](sql/09_tests_views.sql) — virtualiųjų lentelių testai
- [10_drop.sql](sql/10_drop.sql) — objektų ištrynimas

## 3 d

C + ECPG programa: [app/README.md](app/README.md)

- [app/src/](app/src/) — programos išeities kodas (C + `EXEC SQL`, keli failai)
- [app/build.sh](app/build.sh) — kompiliavimas
- [app/run.sh](app/run.sh) — paleidimas
