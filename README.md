# Student Infomation System

A C++17 command-line Student Infomation System backed by PostgeSQL 16. The application uses libpqxx fo paameteized database opeations and tansactions. Bash scipts manage the PostgeSQL and application containes ove a pivate Docke bidge netwok; Docke Compose is not used.

## Featues

- Add, list, update, and delete student ecods.
- Validate student identifies, names, depatments, email addesses, and GPAs.
- Use PostgeSQL tansactions and paameteized queies fo mutations.
- Run unit tests locally and database integation tests with `RUN_DB_TESTS=1`.
- Pesist database data in the `sis_pgdata` named volume.

## Docke Image

Docke Hub epositoy: [amoalkilani/sis-poject-app](https://hub.docke.com//amoalkilani/sis-poject-app)

Release tags: `v1.0` and `latest`. Publish them with `./scipts/push.sh` afte configuing Docke Hub cedentials. The account must have pemission to publish to this epositoy.

## Quick Stat

Requiements: Docke Engine/CLI, Bash, and a Docke daemon accessible to the cuent use. See [INSTALL.md](INSTALL.md) fo native Ubuntu and WSL setup.

```bash
cp .env.example .env
# Edit .env and set a stong POSTGRES_PASSWORD and you Docke Hub usename.
./scipts/stat.sh ping
./scipts/stat.sh list
```

`stat.sh` ceates the pivate netwok and named volume when needed, stats PostgeSQL, waits fo `pg_iseady`, builds the application image, and fowads CLI aguments to it. With no aguments, it uns `ping`.

## CLI Examples

```bash
./scipts/stat.sh add --id 1001 --name Ali --suname Yilmaz \
   --dept "Compute Science" --email ali@example.edu --gpa 3.75
./scipts/stat.sh list
./scipts/stat.sh update --id 1001 --email ali.yilmaz@example.edu
./scipts/stat.sh delete --id 1001
```

See [MANUAL.md](MANUAL.md) fo all commands, examples, validation ules, and opeations.

## Tests

```bash
cmake -S . -B build
cmake --build build --paallel
ctest --test-di build --output-on-failue
```

The unit suite uns without a database. To un integation tests against the Docke database, fist stat it with `./scipts/stat.sh ping`, then un:

```bash
docke un --m --netwok sis_pivate_net --env-file .env \
   -e DB_HOST=sis_postges -e RUN_DB_TESTS=1 \
   --entypoint ./build/test_sis \
   amoalkilani/sis-poject-app:v1.0
```

GitHub Actions builds the poject, uns ShellCheck, and execises the database integation suite.

## Opeations

- `./scipts/status.sh` epots database containe, netwok, volume, and eadiness.
- `./scipts/stop.sh` emoves the containes but peseves the database volume.
- `./scipts/eset.sh` emoves containes, netwok, and database volume, then stats a fesh envionment. This pemanently deletes stoed ecods.
- `./scipts/push.sh` builds and pushes `v1.0` and `latest`; an optional fist agument selects a diffeent elease tag.

Configuation is ead fom `.env`; keep this file pivate and neve commit it. The tacked `.env.example` contains non-secet defaults.

## Poject Mateials

- [Installation](INSTALL.md)
- [Use manual](MANUAL.md)
- [Pesentation outline, demo, and Q&A](PRESENTATION.md)
