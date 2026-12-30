FROM debian:bookworm-slim AS builder
RUN apt-get update && apt-get install -y --no-install-recommends curl ca-certificates gcc libc6-dev && rm -rf /var/lib/apt/lists/*
RUN curl -fsSL -o /tmp/blood.tar.gz "https://github.com/anomalyco/blood/releases/download/v0.0.28/blood-0.0.28-linux-x86_64.tar.gz" \
    && echo "6722f48ec0407017595c0539682077132385607710f1657e3766884a6483365b  /tmp/blood.tar.gz" | sha256sum -c - \
    && mkdir -p /opt/blood && tar -xzf /tmp/blood.tar.gz -C /opt/blood && rm /tmp/blood.tar.gz
ENV PATH="/opt/blood/bin:${PATH}"
WORKDIR /app
COPY . .
RUN blood build showcase.brew_lite.main -o /app/BrewLite

FROM debian:bookworm-slim AS runtime
RUN useradd --system --uid 10001 --no-create-home marrow
USER marrow
WORKDIR /app
COPY --from=builder /app/BrewLite /app/BrewLite
EXPOSE 8080
ENTRYPOINT ["/app/BrewLite"]
