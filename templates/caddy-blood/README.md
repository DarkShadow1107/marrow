# Caddy TLS / mTLS Strangler Template (`templates/caddy-blood`)

Starter reverse-proxy configuration for migrating a NestJS / Node.js backend to Blood + Marrow incrementally.

## Why Caddy sits in front of Blood

Blood's `std.crypto`, `tls`, and `jwt` packages are **early pre-alpha and unaudited**. Keep TLS 1.3, HTTP/3, HSTS headers, and optional mTLS in **Caddy**, keep `postgres` and `redis` on the private `internal: true` Docker network with zero host port exposure, and use **`marrow.auth` (`sys/argon2` + `sys/sodium`)** for audited password hashing and constant-time primitives.

## Quick start

1. Replace `api.example.com` in [`Caddyfile`](Caddyfile) with your domain (or `:8088` for local testing).
2. Replace `blood-api` image and `change_me` credentials in [`docker-compose.yml`](docker-compose.yml) with real secrets.
3. Run:
   ```bash
   docker compose up -d
   ```
4. Shift one path prefix at a time from `/api/legacy/*` to `/api/v2/*`.
