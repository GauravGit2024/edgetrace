
# EdgeTrace

A lightweight, privacy-focused telemetry agent built in C++20.

## Current Features

- **JSONL ingestion:** Parse telemetry events from JSONL files.
- **Input validation:** Validate required fields, data types, and event structure.
- **Normalization:** Standardize event fields, including log levels.
- **Secret redaction:**
  - Detect sensitive metadata keys.
  - Recursively process nested JSON objects and arrays.
  - Redact credentials and tokens in free-text messages using regular expressions.
- **Event filtering:** Filter events based on log levels, services, and sources.
- **JSONL export:** Export processed events to JSONL files.

## Architecture

Current processing pipeline:

JSONL Input → Parser → Normalizer → Redactor → Filter → Exporter → JSONL Output

## Configuration

EdgeTrace uses a JSON configuration file.

Example (`configs/edgetrace.json`):

```json
{
  "filters": {
    "levels": ["ERROR", "WARN"],
    "services": ["inference-api"],
    "sources": ["application"]
  }
}
```

Empty filter arrays disable filtering for that criterion.

## Sample Input

Events are provided as JSON objects, one per line.

```json
{
  "timestamp": "2026-12-07T10:00:00Z",
  "source": "application",
  "level": "ERROR",
  "service": "inference-api",
  "message": "Inference request failed",
  "metadata": {
    "model": "gpt-4o",
    "api_key": "secret123"
  }
}
```

## Build

### Dependencies

- C++20 compatible compiler
- CMake
- Ninja
- nlohmann/json

### Build Instructions

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## Project Status

Currently implementing the core telemetry processing pipeline.

Future development includes:
- Log file monitoring
- Process metrics collection
- Bounded concurrent processing
- Reliable disk buffering
- HTTP/OTLP exporters
- AI inference observability
- Plugin support
