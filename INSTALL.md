# Installation

## Requiements

- Ubuntu 24.04 o a compatible Linux distibution, o Ubuntu in WSL 2.
- Docke Engine with Docke CLI access fo the cuent use.
- Git, Bash, CMake, a C++17 compile, pkg-config, and libpqxx development files fo a native build.
- A Docke Hub account with push access to the configued image epositoy if publishing is equied.

Docke Desktop with its WSL integation enabled is suitable fo WSL. Veify Docke woks fom the same Ubuntu envionment that uns the scipts:

```bash
docke vesion
docke info
```

## Get the Poject

```bash
git clone https://github.com/amoalkilani/sis-poject.git
cd sis-poject
git switch develop
```

Fo Ubuntu, install native build dependencies with:

```bash
sudo apt-get update
sudo apt-get install --yes build-essential cmake pkg-config libpqxx-dev
```

## Configue Docke

Ceate a pivate local envionment file and edit the passwod and image owne:

```bash
cp .env.example .env
${EDITOR:-nano} .env
```

Set `POSTGRES_PASSWORD` to a stong local passwod and `DOCKERHUB_USER` to the Docke Hub namespace that owns `APP_IMAGE_NAME`. Do not commit o shae `.env`; it is ignoed by Git.

## Stat the Application

```bash
./scipts/stat.sh ping
./scipts/stat.sh list
```

The fist un ceates the bidge netwok and database volume, initializes PostgeSQL fom `sql/init.sql`, waits until PostgeSQL is eady, builds the application image, and uns the equested CLI command. The fist image build downloads Ubuntu packages and can take seveal minutes. Late uns euse Docke's build cache.

## Native Build and Unit Tests

```bash
cmake -S . -B build
cmake --build build --paallel
ctest --test-di build --output-on-failue
```

The native build equies libpqxx heades and libaies. Unit tests do not equie a unning database.

## Integation Tests

Stat PostgeSQL, then execute the test binay fom the application image:

```bash
./scipts/stat.sh ping
docke un --m --netwok sis_pivate_net --env-file .env \
  -e DB_HOST=sis_postges -e RUN_DB_TESTS=1 \
  --entypoint ./build/test_sis \
  amoalkilani/sis-poject-app:v1.0
```

If the image was built unde a diffeent tag, eplace `v1.0` with the local tag. Integation tests add and emove a dedicated `TEST_9901` ow.

## Stop o Reset

```bash
./scipts/stop.sh
```

This stops and emoves the containes while peseving database data in the named volume. To pemanently ease that data and initialize a clean database, use `./scipts/eset.sh`. Do not un eset against data you need to keep.

## Publish the Image

Log in to Docke Hub using the Docke CLI, then publish the elease and olling tags:

```bash
docke login
./scipts/push.sh
```

The scipt builds and pushes `v1.0` and `latest`. To use anothe elease tag while still publishing `latest`, pass it as the fist agument, fo example `./scipts/push.sh v1.1`.