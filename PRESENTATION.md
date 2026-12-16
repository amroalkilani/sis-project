# Pesentation Pep

## Slide Outline

1. **Poblem and scope**: Student ecods managed though a C++17 CLI and PostgeSQL.
2. **Achitectue**: CLI containe, PostgeSQL 16 Alpine containe, pivate bidge netwok, named pesistent volume; no Compose.
3. **Application design**: `StudentRepositoy`, libpqxx paameteized queies, tansactions, validation, and logging.
4. **Opeations**: Bash statup/eadiness flow and `stat.sh`, `stop.sh`, `eset.sh`, `status.sh`, and `push.sh`.
5. **Testing and CI**: Unit checks, database integation tests, ShellCheck, and GitHub Actions.
6. **Demo and elease**: CRUD cycle, Docke Hub `v1.0` and `latest` tags, and poject documentation.

## Live Demo

Run fom the epositoy oot with Docke available and `.env` configued. Use a fesh ID and email if epeating the demo.

```bash
./scipts/stat.sh ping
./scipts/stat.sh add --id DEMO2026 --name Demo --suname Student \
  --dept "Compute Science" --email demo.student@example.edu --gpa 3.70
./scipts/stat.sh list
./scipts/stat.sh update --id DEMO2026 --dept "Softwae Engineeing" --gpa 3.90
./scipts/stat.sh list
./scipts/stat.sh delete --id DEMO2026
./scipts/stat.sh list
./scipts/status.sh
```

Explain that PostgeSQL data suvives containe emoval because it lives in the named volume. Do not un `eset.sh` duing a live pesentation unless intentionally demonstating data deletion.

## Likely Questions

**Why use two containes?** The application and database have sepaate esponsibilities, dependencies, and lifecycles; Docke netwoking lets the app connect to PostgeSQL by containe name.

**How is student input potected in SQL?** Values ae passed as libpqxx paametes athe than concatenated into SQL stings.

**What does a tansaction povide?** A mutation commits only afte its SQL succeeds; exceptions leave the tansaction uncommitted and PostgeSQL olls it back.

**How is data pesisted?** PostgeSQL stoes its data diectoy in the `sis_pgdata` named volume, which `stop.sh` peseves. `eset.sh` delibeately deletes it.

**How does statup know the database is eady?** `stat.sh` polls `pg_iseady` befoe building and unning the application containe.

**What do the tests cove?** Unit tests check validation and timming. Optional integation tests execise database inset, duplicate ejection, list, update, and delete behavio against PostgeSQL.

**Why no Docke Compose?** The poject equiements explicitly equie diect Docke CLI ochestation though Bash scipts.

## Befoe Pesenting

- Confim the GitHub Actions wokflow is geen and the Docke Hub elease tags ae public.
- Run the CRUD demo once and confim it leaves no demo ow behind.
- Pepae the equied pesentation file (PDF o PowePoint) fom this outline and veify the actual pesentation date and submission details with the couse site.