# Cerver

A minimal HTTP server in C.

## Build

```bash
make
```

## Run

```bash
./cerver          # runs on port 8080
./cerver 3000     # runs on port 3000
```

## Test

```bash
curl http://localhost:8080/
curl http://localhost:8080/health
```

## Endpoints

| Path | Response |
|------|----------|
| `/` | HTML welcome page |
| `/health` | JSON health check |
| `*` | 404 page |

## Project Structure

```
src/
  main.c       - entry point
  server.c/h   - socket handling
  request.c/h  - parse HTTP requests
  response.c/h - build HTTP responses
  platform.h   - cross-platform abstractions
examples/
  custom_routes.c - example with custom routes
```

## Cross Platform

Works on:
- macOS / Linux (BSD sockets)
- Windows (Winsock2)
