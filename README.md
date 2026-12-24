![Cover](assets/cover.png)

# Multiplayer Untangle

A multiplayer real-time network puzzle. The playing field contains vertices
(points) connected by edges (threads). Players move vertices around the field
so that no two threads intersect.

## Overview

### Client architecture

```mermaid
sequenceDiagram
    box process: untangle_client
    participant C as thread: main (caller)
    participant Q@{"type": "queue"} as completion queue (ioc_)
    participant W as thread: network worker (net_thread_)
    end
    participant OS as OS kernel (TCP/IP stack)
    participant Svr as untangle_server

    Note over Q,W: Worker runs ioc_.run()

    C ->>+ C: TcpClient::connect(host, port)
    C ->>+ Q: resolver.async_resolve(host, port, onResolve)
    deactivate C
    deactivate Q

    rect rgba(0, 255, 255, 0.2)
        W -) Q: run() pops ready op (async_resolve)
        W -) OS: DNS query (getaddrinfo/sendto)
        OS --) W: IP (recvfrom)
        W ->>+ W: TcpClient::onResolve(ec, results)

        alt resolve error (ec)
            W ->> W: incoming_packets_.emplace(ErrorNoticeMsg{503, "Descr"})
        else resolve ok
            W ->>+ Q: async_connect(socket_, results, handler)
            deactivate Q
        end

        deactivate W
    end

    rect rgba(0, 0, 255, 0.2)
        W -) Q: run() pops ready op (async_connect)
        W -) OS: TCP connect (SYN)
        Note over OS,Svr: TCP 3-way handshake (kernel, both sides)
        OS -) Svr: SYN
        Svr --) OS: SYN-ACK
        OS -) Svr: ACK
        OS --) W: connected (epoll event)
        W ->>+ W: TcpClient::onConnect(ec, endpoint)

        alt connect error (ec)
            W ->> W: incoming_packets_.emplace(ErrorNoticeMsg{503, "Descr"})
        else connect ok
            W ->> W: is_connected_ = true
            W ->>+ W: doRead()
            W ->>+ Q: socket_.async_read_some(net::buffer(read_buf_), onRead)
            deactivate Q
            deactivate W
        end

        deactivate W
    end
```

## Build

### Build for Windows

> The commands are run in PowerShell from the project root.

**Debug:**

```powershell
conan install . --output-folder=build/debug --build=missing -s build_type=Debug
cmake -S . -B build/debug -DCMAKE_TOOLCHAIN_FILE='build/debug/conan_toolchain.cmake'
cmake --build build/debug --config Debug
ctest --test-dir build/debug -C Debug --output-on-failure
```

**Release:**

```powershell
conan install . --output-folder=build/release --build=missing -s build_type=Release
cmake -S . -B build/release -DCMAKE_TOOLCHAIN_FILE='build/release/conan_toolchain.cmake'
cmake --build build/release --config Release
ctest --test-dir build/release -C Release --output-on-failure
```

**Remove build artifacts:**

```powershell
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
Remove-Item -Force CMakeUserPresets.json -ErrorAction SilentlyContinue
```

### Build for Linux

> The commands are run in bash from the project root.
> `conan profile detect --force` is run once before the first build.

**Debug:**

```bash
conan install . --output-folder=build/debug --build=missing -s build_type=Debug
cmake -S . -B build/debug \
  -DCMAKE_TOOLCHAIN_FILE='build/debug/conan_toolchain.cmake' \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug
ctest --test-dir build/debug --output-on-failure
```

**Release:**

```bash
conan install . --output-folder=build/release --build=missing -s build_type=Release
cmake -S . -B build/release \
  -DCMAKE_TOOLCHAIN_FILE='build/release/conan_toolchain.cmake' \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
ctest --test-dir build/release --output-on-failure
```

**Remove build artifacts:**

```bash
rm -rf build
rm -f CMakeUserPresets.json
```
