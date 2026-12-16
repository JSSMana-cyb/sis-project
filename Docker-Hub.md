# Docker Hub

Image: https://hub.docker.com/r/jsscyb/sis-project-app (public)

| Tag | Content |
|---|---|
| `v0.1` | Week 2 skeleton image |
| `v1.0` | final release |
| `latest` | same as `v1.0` |

```bash
docker pull jsscyb/sis-project-app:v1.0
docker run --rm jsscyb/sis-project-app:v1.0 help
```

Publishing: `docker login -u jsscyb` (access token with Read & Write), then `./scripts/push.sh v1.0`.
