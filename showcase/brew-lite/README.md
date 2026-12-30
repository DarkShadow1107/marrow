# `showcase/brew-lite` (Filspresso-Lite in Blood + Marrow)

Full-stack **v0.3.0** reference showcase demonstrating a coffee catalog, cart, exact integer EUR + 9% VAT checkout, CSRF-protected form actions, JSON API, progressive WASM island placeholder, and Caddy TLS/Docker Compose deployment — **100% Blood + Marrow with zero Node.js and zero `std.Unsafe`**.

## Run locally

```powershell
blood test showcase.brew_lite
blood build showcase.brew_lite.main -o build/BrewLite.exe
.\build\BrewLite.exe
```

## Deploy with Caddy + PostgreSQL + Redis

```bash
docker compose up -d
```

See [BENCHMARKS.md](BENCHMARKS.md) for measured binary size and in-process SSR/JSON latency vs. a typical Next.js + NestJS baseline.
