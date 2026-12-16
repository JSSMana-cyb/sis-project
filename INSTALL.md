# Installation

This guide installs and starts the Student Information System on a Linux machine.
It was tested on Kali Linux (rolling) and Ubuntu 24.04.

## 1. Requirements

| Tool | Why | Check |
|---|---|---|
| Docker Engine | runs the containers | `docker --version` |
| Git | downloads the project | `git --version` |
| Bash | runs the scripts | `bash --version` |
| shellcheck (optional) | checks the scripts | `shellcheck --version` |

No C++ compiler or PostgreSQL installation is needed on the host: everything is
built and run inside Docker.

## 2. Install Docker (Kali / Debian / Ubuntu)

```bash
sudo apt update
sudo apt install -y docker.io git
sudo systemctl enable --now docker
sudo usermod -aG docker "$USER"
newgrp docker                      # or log out and in again
docker run --rm hello-world        # should print "Hello from Docker!"
```

## 3. Get the project

```bash
git clone https://github.com/JSSMana-cyb/sis-project.git
cd sis-project
```

## 4. Configure

```bash
cp .env.example .env
nano .env                          # set your own POSTGRES_PASSWORD
```

| Variable | Default | Meaning |
|---|---|---|
| `NETWORK_NAME` | `sis-net` | private bridge network |
| `VOLUME_NAME` | `sis-pgdata` | named volume for database files |
| `DB_CONTAINER` | `sis-db` | PostgreSQL container name (also the DB host name) |
| `APP_CONTAINER` | `sis-app` | application container name |
| `POSTGRES_IMAGE` | `postgres:latest` | database image |
| `APP_IMAGE` | `jsscyb/sis-project-app:latest` | application image name |
| `POSTGRES_USER` | `sis_user` | database user |
| `POSTGRES_PASSWORD` | `change-me` | database password, **change it** |
| `POSTGRES_DB` | `sis_db` | database name |
| `DB_WAIT_SECONDS` | `60` | how long `start.sh` waits for PostgreSQL |

`.env` is listed in `.gitignore` and must never be committed. If `.env` is
missing, `start.sh` creates it from `.env.example`.

## 5. Start

```bash
./scripts/start.sh
```

The first run downloads `postgres` and `ubuntu` images and compiles the
application, which takes a few minutes. It ends with:

```
[..] System is ready. Try: ./sis help
```

## 6. Verify

```bash
./scripts/status.sh                # both containers running, PostgreSQL ready
./sis help
./scripts/test.sh                  # 13 unit + 8 integration tests
```

## 7. Use the image from Docker Hub (optional)

The application image is public:

```bash
docker pull jsscyb/sis-project-app:v1.0
docker run --rm jsscyb/sis-project-app:v1.0 help
```

## 8. Stop or remove

```bash
./scripts/stop.sh                  # stop, keep the data
./scripts/reset.sh                 # delete everything, including all data
docker rmi jsscyb/sis-project-app:latest sis-project-app:test   # optional
```

## Troubleshooting

| Problem | Solution |
|---|---|
| `Docker daemon is not running` | `sudo systemctl start docker` |
| `permission denied ... docker.sock` | `sudo usermod -aG docker "$USER"`, then `newgrp docker` |
| `PostgreSQL was not ready after 60s` | check `docker logs sis-db`, or raise `DB_WAIT_SECONDS` in `.env` |
| `cannot connect to the database` from `./sis` | run `./scripts/status.sh`, then `./scripts/start.sh` |
| Password changed in `.env` but login fails | the old password is stored in the volume: `./scripts/reset.sh --yes`, then `./scripts/start.sh` |
| `push.sh`: `insufficient scopes` | create a Docker Hub access token with **Read & Write**, then `docker login` |
