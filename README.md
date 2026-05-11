# CSCE 1102 Capstone Chat (Spring 2026)

Real-time client-server text chat application:

- **Client**: Qt 6 Widgets GUI (`client/`) using asynchronous networking (Qt `QTcpSocket`).
- **Server**: CLI app (`server/`) using Boost.Asio async TCP sockets.
- **Protocol**: newline-delimited JSON (NDJSON) over TCP.
- **Testing**: GoogleTest (+ GoogleMock for client-side network mocking).
- **Bonus**: SQLite persistence + private chats + chat groups + optional LLM assistant command.

## Build prerequisites

- CMake 3.24+
- C++20 compiler (Clang or GCC)
- Qt 6 (Widgets + Network)
- Boost (Boost.System)
- SQLite3 (for bonus DB persistence)

## Configure & build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Run

### Server

```bash
./build/server/chat_server --port 5555
```

### Client

```bash
./build/client/chat_client
```

## Tests

```bash
ctest --test-dir build --output-on-failure
```

## LLM bonus (optional)

If you set an OpenAI-compatible key, the client can use `/ai <prompt>` in any chat to request a response:

- `OPENAI_API_KEY`
- `OPENAI_BASE_URL` (optional, defaults to OpenAI)
- `OPENAI_MODEL` (optional)

