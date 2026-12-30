# Migrating TypeScript (Next.js + NestJS) → Blood

> **Status:** **Phases 13–15 shipped (`v0.2.5`–`v0.3.0`)** — `tools/ts2blood` (`marrow-ts2blood`), `sys/argon2`, `sys/sodium`, `packages/auth`, `templates/caddy-blood`, `packages/web-kit` (`marrow.web_kit`), `examples/ssr-app`, and `showcase/brew-lite` are live on **Blood `v0.0.28`**. See [PLAN.md](../PLAN.md) for the upcoming `v0.3.x` AI & Python-gateway track (Phases 16–19).

Can Blood replace a full-stack **TypeScript + Next.js + NestJS** project (such as a simpler version of **Filspresso**: catalog, pricing, cart, orders, auth, PostgreSQL/SQLite, Redis caching, rate limits, PDF/CSV exports, and SSR pages)?

**Short answer:** **Yes — incrementally, using the strangler pattern** behind a reverse proxy (Caddy), once the missing security & tooling pieces in Phases 13–15 are built. **Do not** attempt a big-bang rewrite on Blood `v0.0.26` today.

---

## 1. What Blood `v0.0.26` Already Ships

| Next.js / NestJS piece | Blood `v0.0.26` first-party equivalent | Readiness |
|---|---|---|
| Express / Fastify / NestJS HTTP server | `http` (HTTP/1.1 & HTTP/2, routing, OpenAPI, SSE, WebSockets) | Ready to build on |
| PostgreSQL / SQLite (`pg`, `prisma`, `typeorm`) | `pg`, `bsqlite`, `sql`, `sql.pg`, `sql.sqlite` | Ready to build on |
| Redis (`ioredis`, throttler storage) | `redis` (early), `ratelimit` (early), `cache` (early) | Early — test carefully |
| Connection pools & queues (`bullmq` light) | `pool`, `schedule` (backoff, jitter, 5-field cron) | Ready to build on |
| Money math (`dinero.js`) | `decimal` (early) | Ready for prototyping |
| Env & config (`dotenv`, `@nestjs/config`) | `config` (`.env` + TOML, hides secrets in errors) | Ready |
| Markdown / HTML / PDF / CSV exports | `md`, `html` (early), `pdf`, `csv`, `excel` (manual/CSV) | Ready |
| Interactive browser islands | `ui.web` (WASM surface ABI v2) | Early |

## 2. Critical Gaps Today (Why Phases 13–15 Exist)

1. **Pre-alpha Cryptography Warning (Blocker for Production Auth/TLS):**  
   Blood's own `blood guide packages` explicitly warns:
   > *Blood's cryptography and TLS are early pre-alpha and unaudited: `std.crypto`, BLAKE3 in `std.hash`, `bls`, `kzg`, `merkle`, `secp256k1`, `tls`, and anything built on them, such as `jwt`. Don't use them in production.*
   - **Required fix:** Terminate **TLS / mTLS / HTTP/3** in **Caddy** in front of Blood. Bind password hashing (`argon2`), AEAD encryption, and signatures to **audited C libraries** (`sys/argon2`, `sys/sodium`, or OpenSSL 3) via `marrow-bindgen`.
2. **No TypeScript/NestJS migration scanner:**  
   Hand-translating `@Controller`, `@Get`/`@Post`, DTO validation (`class-validator`), and DI services is slow. Marrow Phase 13 adds **`tools/ts2blood` (`marrow-ts2blood`)**.
3. **No Next.js App Router SSR + layouts + Server Actions layer:**  
   Blood has `http`, `html`, and `md`, but not a web framework tying together file routes, layouts, CSRF/cookie sessions, typed form/RPC actions, and progressive `ui.web` WASM islands. Marrow Phase 14 adds **`packages/web-kit`**.

---

## 3. Target Architecture (Strangler Pattern)

```mermaid
flowchart LR
  classDef proxy fill:#121d33,stroke:#58a6ff,color:#eef6ff,stroke-width:1.5px
  classDef node fill:#261c0d,stroke:#f5b942,color:#fff6e0,stroke-width:1.5px
  classDef blood fill:#0e241c,stroke:#3ddc84,color:#e9fff4,stroke-width:1.5px
  classDef sec fill:#2b1116,stroke:#ff4d5a,color:#ffffff,stroke-width:1.5px

  Client["Browser / Desktop Client"] --> Caddy["Caddy Reverse Proxy<br/>(TLS 1.3 / mTLS / Headers)"]:::proxy
  Caddy -->|"/api/legacy/*"| Nest["NestJS (Node.js)<br/>Existing routes"]:::node
  Caddy -->|"/app-legacy/*"| Next["Next.js (Node.js)<br/>Existing pages"]:::node
  Caddy -->|"/api/v2/* &amp; /"| Blood["Blood Server<br/>(http + web-kit + sql)"]:::blood
  Blood --> Crypto["Audited C FFI<br/>(sys/argon2, sys/sodium)"]:::sec
  Blood --> DB[("PostgreSQL / SQLite<br/>+ Redis")]:::blood
```

## 4. Step-by-Step Migration Playbook (Modeled on a Simpler Filspresso)

Start with a **small vertical slice** (e.g., `brew-lite`: coffee catalog, cart, exact decimal pricing, and order submission) rather than migrating an entire production monolith at once:

1. **Step 1 — Keep Caddy in front (zero downtime):** Route all traffic through Caddy so you can flip one path prefix (`/api/catalog`, `/health`, `/cart`) at a time from NestJS/Next.js to Blood and roll back instantly.
2. **Step 2 — Run `marrow-ts2blood` (Phase 13, planned):** Point it at `nestjs-backend/src/` to emit:
   - Blood route handler skeletons (`http`) for each `@Controller` / `@Get` / `@Post`,
   - typed Blood `struct`s for DTOs (`class-validator` rules converted into explicit validation checks),
   - a **hazard report** flagging decorators, dynamic reflection, RxJS streams, LangGraph/AI SDK calls (keep AI orchestration in Python/FastAPI or Node until needed), and unaudited crypto.
3. **Step 3 — Wire database & decimal pricing:** Share the existing PostgreSQL (or SQLite for dev) schema via `sql.pg` / `sql.sqlite`. Replace `dinero.js` with Blood's `decimal` package for exact currency math.
4. **Step 4 — Keep auth & crypto audited:** Delegate TLS to Caddy and password hashing / token signing to `sys/argon2` + `sys/sodium` (never `std.crypto` / `jwt` in production).
5. **Step 5 — Replace Next.js pages progressively with `packages/web-kit` (Phase 14, planned):**
   - Static/read-heavy pages (`/`, `/catalog`, `/docs`) become fast server-rendered Blood HTML (`http` + `html` + `md`).
   - Interactive widgets (cart drawer, filter bar) become small typed RPC actions or `ui.web` WASM islands — **zero `node_modules`**, tiny container image, instant cold start.
6. **Step 6 — Benchmark against Node.js:** Record container image size, idle RSS RAM, cold-start ms, and p95 latency under `k6` load before migrating the next slice.

## 5. Honest Scope: What to Keep Outside Blood for Now

- Heavy JS/Python ecosystems (e.g., LangChain/LangGraph AI pipelines, `@react-email`, `sharp`, `docx`/`exceljs` rich authoring) should stay in sidecar services behind HTTP/gRPC contracts until Blood libraries mature.
- Production TLS, OAuth/OIDC, and cryptographic primitives must stay in Caddy and audited C libraries (`libsodium`, `argon2`, OpenSSL 3) until Blood lifts its pre-alpha crypto warning.
