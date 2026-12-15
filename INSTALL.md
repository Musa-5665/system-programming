# Installation Guide

This guide shows how to install and run the Student Information System
on a Linux computer.

## Requirements
- Ubuntu or a similar Linux system
- Docker (your user must be able to run `docker` commands)
- Git
- Optional: `shellcheck`, to check the Bash scripts

Docker Compose is not used. You do not need to install a C++ compiler or
PostgreSQL on your computer, both are inside the containers.

## 1. Clone the repository
```bash
git clone https://github.com/Musa-5665/system-programming.git
cd system-programming
```

## 2. Create the .env file
```bash
cp .env.example .env
```

The `.env` file holds all settings. It is in `.gitignore`, so it is never
committed. The variables are:

| Variable | Default | Meaning |
|---|---|---|
| `POSTGRES_USER` | `sis_user` | Database user |
| `POSTGRES_PASSWORD` | `change_me` | Database password |
| `POSTGRES_DB` | `sis_db` | Database name |
| `POSTGRES_HOST` | `sis-postgres` | Host name the app uses to reach the database (must be the same as `DB_CONTAINER`) |
| `POSTGRES_PORT` | `5432` | Database port inside the network |
| `POSTGRES_IMAGE` | `postgres:latest` | Docker image for the database |
| `NETWORK_NAME` | `sis-network` | Name of the private bridge network |
| `VOLUME_NAME` | `sis-pgdata` | Name of the volume for the database data |
| `DB_CONTAINER` | `sis-postgres` | Name of the database container |
| `APP_CONTAINER` | `sis-app` | Name of the app container that start.sh runs |
| `APP_IMAGE` | `sis-project-app` | Name of the app image |
| `DOCKERHUB_USER` | `your_dockerhub_username` | Your Docker Hub user name, only used by push.sh |

Change `POSTGRES_PASSWORD` to your own password. Set `DOCKERHUB_USER` only
if you want to push the image to Docker Hub. The other values can stay as
they are.

Note: the password is used when the database volume is created for the
first time. If you change it later, run `./scripts/reset.sh` (this deletes
the data) and start again.

## 3. Start the system
```bash
./scripts/start.sh
```

start.sh does these steps in this order:
1. Checks that Docker is installed and running
2. Loads `.env`
3. Creates the network `sis-network` (if it does not exist)
4. Creates the volume `sis-pgdata` (if it does not exist)
5. Starts the `sis-postgres` container, or reuses it if it already exists
6. Waits until PostgreSQL accepts connections (max 30 tries, 2 seconds apart)
7. Builds the app image `sis-project-app:latest` from the `Dockerfile`
8. Runs the app container `sis-app` once and removes it

The first run takes a few minutes, because Docker downloads Ubuntu and
PostgreSQL and compiles the program. Later runs use the Docker cache and
are fast.

The output of a first run looks like this (the Docker build lines are
removed here):

```
[start] Environment loaded (network=sis-network, volume=sis-pgdata)
[start] Created network sis-network
[start] Created volume sis-pgdata
[start] Created container sis-postgres (postgres:latest)
[start] Waiting for database... (1/30)
[start] Waiting for database... (2/30)
[start] Database is ready
[start] Building image sis-project-app:latest
...
[start] Built image sis-project-app:latest
[start] Running container sis-app
SIS - Student Information System

Usage:
  sis add --id N --name X --surname X --dept X --email X
  sis list
  sis update --id N [--name X] [--surname X] [--dept X] [--email X]
  sis delete --id N
  sis help

Examples:
  sis update --id 1001 --email ali.yilmaz@school.edu
  sis delete --id 1001
[start] Container sis-app finished
```

The app is started without a command, so it only prints the usage text.
This shows that the image works.

## 4. Check the status
```bash
./scripts/status.sh
```

Example output:

```
[status] Containers:
NAMES          IMAGE             STATUS
sis-postgres   postgres:latest   Up 42 seconds
[status] Network sis-network: exists
[status] Volume sis-pgdata: exists
[status] Database check:
/var/run/postgresql:5432 - accepting connections
```

Now you can use the program with `./sis`, see [MANUAL.md](MANUAL.md).

## 5. Run the tests
```bash
./scripts/test.sh
```

It creates the test database `sis_test` (only the first time), builds the
image, then runs the unit tests and the integration tests. At the end it
prints:

```
[test] All tests passed
```

## 6. Stop the system
```bash
./scripts/stop.sh
```

This removes the containers and the network. The volume is kept, so your
students are still there after the next `./scripts/start.sh`.

## 7. Delete everything
```bash
./scripts/reset.sh
```

This runs stop.sh and also deletes the volume `sis-pgdata`. All data is
lost.

## Using the image from Docker Hub
The image is public on Docker Hub:
https://hub.docker.com/r/1musa/sis-project-app

```bash
docker pull 1musa/sis-project-app:v1.0
```

The app needs the database, so start the system first with
`./scripts/start.sh`. Then you can run a command with the Docker Hub image
instead of the local one:

```bash
docker run --rm --network sis-network --env-file .env 1musa/sis-project-app:v1.0 list
```

Note: `start.sh`, `test.sh` and `./sis` always use the local image
`sis-project-app:latest` that start.sh builds.

## Troubleshooting

**Docker permission denied.**
You see `permission denied while trying to connect to the Docker daemon
socket`, or start.sh prints
`[start] ERROR: cannot connect to the docker daemon (is docker running?)`.
Add your user to the docker group, then log out and log in again:

```bash
sudo usermod -aG docker $USER
```

If Docker is not running, start it with `sudo systemctl start docker`.

**"database is not running".**
`./sis` or test.sh prints
`database is not running, run ./scripts/start.sh first`.
Run `./scripts/start.sh` first.

**.env not found.**
A script prints `.env not found. Run: cp .env.example .env`.
Run `cp .env.example .env` in the project folder.

**Name or port conflict with an old container.**
If Docker says that a container name is already in use, or an old
container from an earlier try is still there, run `./scripts/stop.sh` and
then `./scripts/start.sh` again.
