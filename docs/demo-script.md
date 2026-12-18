# Demo Script

## Before the presentation

```bash
cd ~/system-programming
git checkout main && git pull origin main
ls .env || cp .env.example .env
docker pull postgres:latest
./scripts/start.sh      # warm up the build cache
./scripts/reset.sh      # start the demo with an empty database
```

## Demo steps

1. Show the project, no Docker Compose:
   ```bash
   ls
   ls scripts
   ls docker-compose.yml
   ```
2. Start the system and explain each line (network, volume, postgres, pg_isready, build, app):
   ```bash
   ./scripts/start.sh
   ```
3. Run it again to show it is idempotent:
   ```bash
   ./scripts/start.sh
   ```
4. Show the Docker objects:
   ```bash
   ./scripts/status.sh
   docker ps
   docker volume ls | grep sis
   ```
5. CRUD cycle:
   ```bash
   ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
   ./sis add --id 1002 --name Ayse --surname Demir --dept EEE --email ayse@school.edu
   ./sis list
   ./sis update --id 1001 --email ali.yilmaz@school.edu
   ./sis list
   ```
6. Errors and rollback:
   ```bash
   ./sis update --id 1002 --email ali.yilmaz@school.edu ; echo "exit: $?"
   ./sis add --id abc --name Test --surname User --dept CSE --email abc ; echo "exit: $?"
   ./sis list
   ```
7. Delete:
   ```bash
   ./sis delete --id 1002
   ./sis list
   ```
8. Data is kept after stop and start:
   ```bash
   ./scripts/stop.sh
   ./scripts/start.sh
   ./sis list
   ```
9. Log, shellcheck and tests:
   ```bash
   tail -5 logs/sis.log
   shellcheck scripts/*.sh sis && echo "shellcheck clean"
   ./scripts/test.sh
   ```
10. Show on GitHub: Actions, pull requests, issues, project board, wiki, release v1.0, Docker Hub.
11. Clean up:
    ```bash
    ./scripts/stop.sh
    ./scripts/reset.sh
    ```

## If something goes wrong

- `permission denied ... docker.sock`: run `newgrp docker`.
- Other errors: `./scripts/status.sh`, `docker logs sis-postgres | tail -20`, then `./scripts/reset.sh && ./scripts/start.sh`.
- Last option: show the green GitHub Actions run, it runs the same scripts on a clean machine.
