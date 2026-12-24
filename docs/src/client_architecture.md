# Client architecture

## Sequence Diagram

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
