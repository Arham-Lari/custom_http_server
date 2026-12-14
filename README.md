# Custom HTTP Server in C++

A lightweight HTTP server built from scratch using C++ and Linux TCP sockets.

## Features

- TCP socket creation using `socket()`
- IP address and port binding using `bind()`
- Incoming connection handling using `listen()` and `accept()`
- HTTP request reception using `read()`
- HTTP response transmission using `write()`
- Basic HTML response generation

## Technologies

- C++
- Linux
- TCP/IP
- POSIX Socket API
- HTTP

## How to Run

Compile:

```bash
```

```bash
g++  server_linux.cpp http_Tcpserver_linux.cpp -o server
```

Run:

```bash
./server
```

Open in your browser:

```text
http://0.0.0.0:8080 or http://localhost:8080
```

## Learning Objectives

This project helped me understand TCP socket programming, client-server communication, HTTP response formatting, and low-level networking in C++.

## Future Improvements

- HTTP request parsing
- Multithreading
- Multiple client handling
- HTTP routing
- Static file serving
