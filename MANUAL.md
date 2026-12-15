# User Manual

This manual shows how to use the Student Information System (SIS).
For the installation see [INSTALL.md](INSTALL.md).

## Running commands
Start the system first:

```bash
./scripts/start.sh
```

Then run one command at a time with the `./sis` wrapper:

```bash
./sis <command> [options]
```

`./sis` starts a new app container on the `sis-network` network, runs the
command and removes the container again. If the database container is not
running, it prints:

```
[sis] database is not running, run ./scripts/start.sh first
```

### About the output
The program prints two kinds of lines:

- Log lines, with a time and a level, for example
  `2026-12-15 21:09:43 [INFO] Command: list`. They go to stderr and are
  also written to `logs/sis.log`.
- The result, for example `Student 1001 added successfully.` or
  `Error: Student not found`.

Log lines and normal output use different streams, so on your screen the
order of the lines can be a little different from the examples below. The
times will of course be different too.

## Commands

### help
Shows the usage text. `./sis` without a command does the same.

```bash
./sis help
```

Output:

```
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
```

### add
Adds a new student. All five options are required:

| Option | Meaning |
|---|---|
| `--id N` | Student id (positive number) |
| `--name X` | First name |
| `--surname X` | Last name |
| `--dept X` | Department |
| `--email X` | Email address (must be unique) |

The options can be given in any order. Each option needs a value. If a
value has spaces, put it in quotes, for example `--dept "Computer Engineering"`.

Example:

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

Output:

```
2026-12-15 21:09:43 [INFO] Command: add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
2026-12-15 21:09:43 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:09:43 [INFO] Added student 1001
Student 1001 added successfully.
```

A second student for the next examples:

```bash
./sis add --id 1002 --name Ayse --surname Kaya --dept EEE --email ayse@school.edu
```

Output:

```
2026-12-15 21:09:44 [INFO] Command: add --id 1002 --name Ayse --surname Kaya --dept EEE --email ayse@school.edu
2026-12-15 21:09:44 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:09:44 [INFO] Added student 1002
Student 1002 added successfully.
```

### list
Shows all students, sorted by id. It takes no options.

```bash
./sis list
```

Output:

```
2026-12-15 21:09:45 [INFO] Command: list
2026-12-15 21:09:45 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:09:45 [INFO] Listed 2 students
ID        NAME                SURNAME             DEPARTMENT          EMAIL
1001      Ali                 Yilmaz              CSE                 ali@school.edu
1002      Ayse                Kaya                EEE                 ayse@school.edu
```

If the table is empty it prints `No students found.`

### update
Changes one or more fields of a student. `--id` is required and tells
which student to change. At least one of `--name`, `--surname`, `--dept`,
`--email` is required. Fields that are not given stay the same.

Example:

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
```

Output:

```
2026-12-15 21:09:45 [INFO] Command: update --id 1001 --email ali.yilmaz@school.edu
2026-12-15 21:09:45 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:09:46 [INFO] Updated student 1001
Student 1001 updated successfully.
```

More than one field at once:

```bash
./sis update --id 1002 --dept CSE --surname Demir
```

Output:

```
2026-12-15 21:09:47 [INFO] Command: update --id 1002 --dept CSE --surname Demir
2026-12-15 21:09:47 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:09:47 [INFO] Updated student 1002
Student 1002 updated successfully.
```

`./sis list` now shows:

```
ID        NAME                SURNAME             DEPARTMENT          EMAIL
1001      Ali                 Yilmaz              CSE                 ali.yilmaz@school.edu
1002      Ayse                Demir               CSE                 ayse@school.edu
```

### delete
Deletes one student. It needs exactly one option, `--id`.

```bash
./sis delete --id 1001
```

Output:

```
2026-12-15 21:10:01 [INFO] Command: delete --id 1001
2026-12-15 21:10:01 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:10:01 [INFO] Deleted student 1001
Student 1001 deleted successfully.
```

## Validation rules
The input is checked before the program connects to the database. All
problems are printed, not only the first one.

| Field | Rules | Error messages |
|---|---|---|
| id | not empty, digits only, max 9 digits, greater than 0 | `id must not be empty`, `id must be a positive integer`, `id is too large` |
| name | not empty, max 50 characters | `name must not be empty`, `name must be at most 50 characters` |
| surname | not empty, max 50 characters | `surname must not be empty`, `surname must be at most 50 characters` |
| dept | not empty, max 50 characters | `dept must not be empty`, `dept must be at most 50 characters` |
| email | not empty, max 100 characters, no spaces, exactly one `@`, text before the `@`, a `.` after the `@` | `email must not be empty`, `email must be at most 100 characters`, `email must not contain spaces`, `email must contain exactly one '@'`, `email must have text before the '@'`, `email must have a '.' after the '@'` |

The length is counted in bytes, so letters like `ş` or `ü` count as 2.

The id and the email must also be unique. This is checked by the
database.

## Errors and exit codes
| Exit code | Meaning |
|---|---|
| 0 | Success |
| 1 | Error (wrong command or option, invalid input, student not found, duplicate id or email, database error) |

Every error is printed as `Error: ...` and also written to the log file.
You can see the exit code with `echo $?` after a command.

Common errors (log lines are left out here):

| Command | Output |
|---|---|
| `./sis add --id abc --name "" --surname Can --dept CSE --email mehmet-school.edu` | `Error: id must be a positive integer`<br>`Error: name must not be empty`<br>`Error: email must contain exactly one '@'` |
| `./sis add --id 1003 --name Mehmet --surname Can --dept CSE --email ali.yilmaz@school.edu` | `Error: A student with this id or email already exists` |
| `./sis update --id 9999 --name Test` | `Error: Student not found` |
| `./sis delete --id 9999` | `Error: Student not found` |
| `./sis update --id 1001` | `Error: nothing to update, give at least one of --name, --surname, --dept, --email` and the usage text |
| `./sis add --id 1003 --name Mehmet` | `Error: missing option --surname`<br>`Error: missing option --dept`<br>`Error: missing option --email` and the usage text |
| `./sis add --id 1003 --name Mehmet --age 20` | `Error: unknown option: --age` and the usage text |
| `./sis list extra` | `Error: list does not take options` and the usage text |
| `./sis foo` | `Error: unknown command: foo` and the usage text |

Full output of the duplicate email example:

```
2026-12-15 21:09:55 [INFO] Command: add --id 1003 --name Mehmet --surname Can --dept CSE --email ali.yilmaz@school.edu
2026-12-15 21:09:55 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:09:55 [ERROR] Add failed, duplicate id or email: ERROR:  duplicate key value violates unique constraint "students_email_key"
DETAIL:  Key (email)=(ali.yilmaz@school.edu) already exists.

Error: A student with this id or email already exists
```

## Transactions and rollback
Every command that changes data (`add`, `update`, `delete`) runs inside
one database transaction. The changes are saved only at the end, when
everything worked. If something goes wrong in the middle, the transaction
is rolled back and the database stays exactly as it was before.

So a failed `add` or `update` changes nothing. Example: student 1001 has
the email `ali.yilmaz@school.edu`. We try to give student 1002 a new name
and the same email:

```bash
./sis update --id 1002 --name Zeynep --email ali.yilmaz@school.edu
```

Output:

```
2026-12-15 21:13:50 [INFO] Command: update --id 1002 --name Zeynep --email ali.yilmaz@school.edu
2026-12-15 21:13:50 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:13:50 [ERROR] Update failed, duplicate email: ERROR:  duplicate key value violates unique constraint "students_email_key"
DETAIL:  Key (email)=(ali.yilmaz@school.edu) already exists.

Error: A student with this email already exists
```

`./sis list` still shows `Ayse`, the name was not changed either.

A `delete` of an id that does not exist also changes nothing and prints
`Error: Student not found`.

## Log file
The log file is `logs/sis.log` in the project folder. `./sis` creates the
`logs` folder and mounts it into the container. New lines are added at
the end of the file.

Format:

```
YYYY-MM-DD HH:MM:SS [LEVEL] message
```

The level is `INFO` or `ERROR`. The time is in UTC. The password is never
written to the log. Example (a few lines from the file):

```
2026-12-15 21:13:44 [INFO] Command: delete --id 9999
2026-12-15 21:13:44 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:13:44 [ERROR] Delete failed, student 9999 not found
2026-12-15 21:13:52 [INFO] Command: delete --id 1001
2026-12-15 21:13:52 [INFO] Connecting to database sis_db at sis-postgres:5432 as sis_user
2026-12-15 21:13:52 [INFO] Deleted student 1001
```

To follow the log while you use the program:

```bash
tail -f logs/sis.log
```

## Stop, status and reset
| Command | What it does |
|---|---|
| `./scripts/status.sh` | Shows the containers, network, volume and if the database accepts connections |
| `./scripts/stop.sh` | Removes the containers and the network, the data is kept in the volume |
| `./scripts/reset.sh` | Like stop.sh, and also deletes the volume, all data is lost |

After `stop.sh` you can run `./scripts/start.sh` again and your students
are still there. After `reset.sh` the database is empty.
