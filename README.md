# envParams

A **C++20** library that reads `KEY=VALUE` pairs from `.env` in the current directory.

## Example

```cpp
env::envParams params;
params["KEY"];
```

## Requirements

- C++20
- CMake 3.21+

## Usage

Use via `FetchContent` as `envParams::envParams`
