# Student Information System (SIS)

A small C++ command-line program to manage students. It runs in Docker
containers and keeps the data in PostgreSQL.

Course project: System Programming (individual term project).

## Features
- Four commands: `add`, `list`, `update` and `delete` students
- PostgreSQL database, used from C++ with libpqxx
- Every write runs in a transaction, a failed command is rolled back
- Input validation with clear error messages (exit code 1 on error)
- Logging to `logs/sis.log`
- Bash scripts start and stop everything (no Docker Compose)
- Unit and integration tests
- GitHub Actions CI on every push and pull request

## Architecture
The system uses two containers:

- `sis-postgres`: the official `postgres` image. The data is stored in the
  named volume `sis-pgdata`, so it is kept after the container is removed.
- `sis-app`: the C++ program, built from our `Dockerfile`
  (Ubuntu 24.04, CMake, libpqxx).

Both containers are in the private bridge network `sis-network`. The app
connects to the database with the host name `sis-postgres`. The database
port is not published to the host, so it can only be reached inside this
network.

The app container is not a long running service. The `./sis` wrapper starts
a new app container for each command and removes it when the command ends.

## Project structure
```
system-programming/
├── .github/workflows/ci.yml   CI pipeline
├── include/                   header files
├── src/                       main.cpp, database, logger, validator, repository
├── tests/                     unit_tests.cpp, integration_tests.cpp
├── scripts/                   start, stop, status, reset, push, test
├── sis                        wrapper to run one app command
├── Dockerfile                 image for the C++ app
├── CMakeLists.txt             build file
├── .env.example               example settings
├── README.md
├── INSTALL.md
└── MANUAL.md
```

## Quick start
```bash
git clone https://github.com/Musa-5665/system-programming.git
cd system-programming
cp .env.example .env
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./scripts/stop.sh
```

See [INSTALL.md](INSTALL.md) for details.

## Scripts
| Script | What it does |
|---|---|
| `scripts/start.sh` | Creates the network and volume, starts PostgreSQL, builds the app image and runs it once |
| `scripts/stop.sh` | Removes the containers and the network, the volume (data) is kept |
| `scripts/status.sh` | Shows the containers, network, volume and if the database accepts connections |
| `scripts/reset.sh` | Runs stop.sh and also deletes the volume, all data is lost |
| `scripts/push.sh` | Builds the image and pushes it to Docker Hub, for example `./scripts/push.sh v1.0` |
| `scripts/test.sh` | Builds the image and runs the unit and integration tests |
| `sis` | Runs one app command in a new container, for example `./sis list` |

## Tests
Start the system first, then run:

```bash
./scripts/test.sh
```

There are 5 unit tests (validation) and 5 integration tests (add, list,
update, delete on a real database). The integration tests use a separate
database `sis_test`, so the normal data is not touched.

## Docker Hub
https://hub.docker.com/r/1musa/sis-project-app

```bash
docker pull 1musa/sis-project-app:v1.0
```

## Documentation
- [Installation guide](INSTALL.md)
- [User manual](MANUAL.md)

## Known limitations
- The email check is simple (one `@`, text before it, a `.` after it).
  It does not follow the full email standard.
- The app runs once per command, there is no interactive mode.
- Log timestamps are in UTC (the container has no time zone set).
- `list` shows all students, there is no search or paging.
- The integration tests need the database container to be running.
