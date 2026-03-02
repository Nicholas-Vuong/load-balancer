# CSCE 412 Project 3 - Load Balancer Simulation

This project simulates web request load balancing with:
- Random request generation (`IP in`, `IP out`, `time`, `job type`)
- Queue-based dispatching to web servers
- Dynamic server scaling based on queue thresholds
- Firewall IP range blocking
- Config-driven behavior (`config/config.txt`)
- ANSI colored terminal output
- Optional bonus switch mode (routes `P` and `S` jobs to separate load balancers)

## Build

```bash
make
```

## Run

```bash
./load_balancer config/config.txt
```

or

```bash
make run
```

## Doxygen Docs

```bash
make docs
```

Generated HTML path:

- `docs/doxygen/html/index.html`

## Pre-Deliverable Design Page

- `docs/design/index.html`
- `docs/design/styles.css`

## Project Files

- `include/Request.h`, `src/Request.cpp`
- `include/WebServer.h`, `src/WebServer.cpp`
- `include/Firewall.h`, `src/Firewall.cpp`
- `include/LoadBalancer.h`, `src/LoadBalancer.cpp`
- `include/Switch.h`, `src/Switch.cpp` (bonus)
- `include/Config.h`, `src/Config.cpp`
- `src/main.cpp`
- `config/config.txt`
- `Makefile`
- `Doxyfile`
