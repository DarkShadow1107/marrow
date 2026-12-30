# `showcase/brew-lite` Benchmarks

Measured locally on Windows x86_64 with **Blood `v0.0.28`** (release build `build/BrewLite.exe`).

## Measured Local Results (`BrewLite.exe`)

| Metric | Measured (`brew-lite` in Blood + Marrow) | Typical Next.js + NestJS Reference Baseline* |
|---|---|---|
| Artifact / runtime footprint | **189,952 bytes (~185.5 KB)** single native `.exe` (zero `node_modules`) | ~250–600 MB container image + Node.js runtime |
| In-process SSR + JSON latency (`/` + `/api/catalog`, 2,000 requests) | **4 µs / request** (average, `std.perf.now_ns()`) | ~1–15 ms / request (HTTP + React SSR + V8 overhead) |
| Exact currency math | Integer cents + half-up 9% VAT (`EUR 31.61` on 2× `EUR 14.50`) | Requires external decimal library (`dinero.js`, etc.) |
| Node.js dependency | **None (`zero_node=true`)** | Required |
| `std.Unsafe` in app code | **0** | N/A |

*\*Reference baseline ranges are typical full-stack Node.js figures for orientation, not a side-by-side HTTP `k6` load test. `brew-lite`'s `4 µs` number is an **in-process** handler benchmark (routing, HTML escaping, layout rendering, JSON serialization, and security headers without socket/TLS I/O).*

## Reproduce

```powershell
blood build showcase.brew_lite.main -o build/BrewLite.exe
(Get-Item build/BrewLite.exe).Length
.\build\BrewLite.exe
```

Sample output:

```text
BrewLite.exe size: 189952 bytes
brew-lite: health=200 catalog=200 csrf_reject=403 cart_add=303 checkout=303 total=EUR 31.61 avg_us=4 zero_node=true
```
