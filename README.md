![Cover](assets/cover.png)

# Multiplayer Untangle

A multiplayer real-time network puzzle. The playing field contains vertices
(points) connected by edges (threads). Players move vertices around the field
so that no two threads intersect.

## Build

```sh
cmake -S . -B build
cmake --build build
```

This builds the client and server executables and the vendored spdlog library.

