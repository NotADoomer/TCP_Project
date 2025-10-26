# TCP Server-Client Application

Qt-based TCP server and client application that displays connected client count.

## Features
- TCP Server tracks connected clients
- Sends data structure with client count to all connected clients
- Client GUI displays received information using Qt widgets

## Requirements
- Qt 6.x
- Qt Network module

## How to Build
1. Open `Task_Server/Task_Server.pro` in Qt Creator
2. Open `Task_Client/Task_Client.pro` in Qt Creator
3. Build both projects
4. Add `QT += network` to .pro files (already included)

## How to Run
1. Run the server application
2. Run client application (can run multiple instances)
3. Each client shows total connected clients

## Project Structure
```
├── Task_Server/     # Server source code
└── Task_Client/     # Client source code
```

## Technology Stack
- Qt 6.9.3
- C++
- Qt Network (QTcpServer, QTcpSocket)
- Qt Widgets