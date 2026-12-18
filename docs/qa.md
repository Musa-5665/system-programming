# Q&A Preparation

## Docker and Bash

**Why no Docker Compose?**
The project rules do not allow it. start.sh does the same work step by step with `docker network create`, `docker volume create` and `docker run`.

**What does idempotent mean?**
Running a script twice gives the same result and no error. Each step first checks with `docker ... inspect` and skips if the object already exists.

**What does `set -euo pipefail` do?**
`-e` stops on an error, `-u` gives an error for an unset variable, `pipefail` makes a pipe fail if any command in it fails.

**What is `trap` for?**
The cleanup function runs when the script exits and prints the exit code if it failed.

**Why pg_isready?**
A running container does not mean the database accepts connections. start.sh tries up to 30 times, every 2 seconds.

**Named volume or bind mount?**
A named volume is managed by Docker. A bind mount uses a folder on the host. I use a named volume for the database data and a bind mount for the logs folder.

**How do the containers find each other?**
They are on the same private bridge network. Docker DNS resolves the container name, so `POSTGRES_HOST=sis-postgres`. The database port is not published to the host.

**stop.sh or reset.sh?**
stop.sh removes containers and the network, the data stays. reset.sh also removes the volume, so all data is deleted.

**Why mount at /var/lib/postgresql?**
The document asks for postgres:latest. Since PostgreSQL 18 the image stores data in a new folder layout, so the old /data path does not keep the data in the named volume. In a real project I would pin the version.

**Why does the app container not keep running?**
It is a CLI. Each `./sis` command starts a new container with `--rm`, runs one command and exits.

**Explain the Dockerfile.**
ubuntu:24.04, install build tools and libpqxx, copy the sources, build with CMake, ENTRYPOINT is the sis program. `.dockerignore` keeps `.env` and `.git` out of the image.

**Why is .env not in the repository?**
It contains the password. It is in .gitignore. `.env.example` is the template.

## C++ application

**How does the transaction work?**
A `pqxx::work` is opened, the query runs, then `commit()`. If an exception happens, commit is never reached and the transaction is rolled back when the work object is destroyed.

**How do you show the rollback?**
Updating a student with an email that already exists gives an error and the student stays unchanged. Integration tests 2 and 4 check this.

**What about SQL injection?**
All queries use `exec_params` with `$1, $2 ...` parameters. No SQL is built by joining strings.

**What are the validation rules?**
id: positive number, max 9 digits. name, surname, department: not empty, max 50 characters. email: no spaces, exactly one @, a dot after the @, max 100 characters. It is a simple check, for example `ali@.com` is accepted.

**How does update work?**
In one transaction: SELECT the row (if missing: "Student not found"), replace only the given fields, UPDATE, commit.

**What happens when deleting an unknown id?**
`affected_rows()` is 0, the program prints "Student not found" and exits with 1.

**Exit codes and errors?**
0 on success, 1 on any error. main catches all exceptions, so the program never crashes.

**How is the table created?**
`CREATE TABLE IF NOT EXISTS` when connecting. id is the primary key, email is unique.

**Why are the log times wrong?**
They are in UTC, because the container has no timezone set.

## Tests, CI and GitHub

**Unit or integration tests?**
5 unit tests check the validator without a database. 5 integration tests run add, update, delete and rollback on a real PostgreSQL.

**Can the tests delete real data?**
No. They use a separate `sis_test` database and refuse to run if the database name does not end with `_test`.

**What does the CI do?**
On every push and pull request to main and develop: checkout, shellcheck, copy .env.example, start.sh, test.sh, and stop.sh with `if: always()`.

**What is your branch strategy?**
main is stable, develop collects the work, every task has a feature branch. No direct push to main or develop, every change came with a pull request and a self-review.

**How did you push to Docker Hub?**
push.sh builds the image, tags it as v1.0 and latest and pushes it. The login is done with `docker login`, there is no password in the script.

**What would you improve?**
Multi-stage build for a smaller image, a fixed postgres version, stricter email check, timezone in the container, an interactive menu.
