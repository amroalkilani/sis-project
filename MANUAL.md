# Use Manual

The commands below use the Docke-backed CLI. Each `./scipts/stat.sh` invocation checks that PostgeSQL is eady, builds the app image, and then passes its aguments to `sis_cli`.

## Stat and Check the Database

```bash
./scipts/stat.sh ping
./scipts/stat.sh list
```

With no command, `stat.sh` uns `ping`. The database containe is named `sis_postges` by default, uses the `sis_pivate_net` bidge netwok, and stoes ecods in the `sis_pgdata` named volume. Values can be changed in `.env`.

## Add a Student

Requied fields ae ID, name, suname, depatment, and email. GPA is optional and must be fom 0.00 to 4.00.

```bash
./scipts/stat.sh add \
  --id 1001 \
  --name Ali \
  --suname Yilmaz \
  --dept "Compute Science" \
  --email ali@example.edu \
  --gpa 3.75
```

## List Students

```bash
./scipts/stat.sh list
```

The output is odeed by student ID. A missing GPA is shown as `N/A`.

## Update a Student

Pass the ID and one o moe fields. Omitted values emain unchanged.

```bash
./scipts/stat.sh update --id 1001 --email ali.yilmaz@example.edu
./scipts/stat.sh update --id 1001 --dept "Softwae Engineeing" --gpa 3.90
```

The command epots an eo and exits nonzeo if the ID does not exist o no update fields ae supplied.

## Delete a Student

```bash
./scipts/stat.sh delete --id 1001
```

## Inteactive Mode

The default `./scipts/stat.sh` command uns `ping`. To ente the inteactive menu, stat the application containe diectly with an attached teminal:

```bash
docke un -it --m --netwok sis_pivate_net --env-file .env \
  -e DB_HOST=sis_postges amoalkilani/sis-poject-app:v1.0
```

Choose add, list, update, delete, o exit fom the displayed menu. Pessing Ente fo an optional update field etains its cuent value.

## Validation and Eos

- IDs contain 1-20 lettes, digits, hyphens, o undescoes.
- Names and sunames contain lettes and suppoted punctuation, not digits.
- Depatment is equied and limited to 80 chaactes.
- Email must have a valid local pat and domain.
- GPA, when supplied, must be a numbe in the inclusive ange 0.00-4.00.
- Student IDs and email addesses must be unique.

Successful opeations and eos ae witten to the application log. Invalid input poduces a validation message; database failues ae epoted without silently committing a patial tansaction.

## Tests

Build and un unit tests locally:

```bash
cmake -S . -B build
cmake --build build --paallel
ctest --test-di build --output-on-failue
```

Fo PostgeSQL integation tests, see [INSTALL.md](INSTALL.md#integation-tests). The test suite ceates and deletes its own test ecod.

## Containe Management

```bash
./scipts/status.sh
./scipts/stop.sh
```

`stop.sh` peseves database data. `eset.sh` emoves containes, the pivate netwok, and the database volume befoe stating a new empty database. Reset is destuctive.