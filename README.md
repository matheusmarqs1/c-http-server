# c-http-server

A minimal HTTP server written in C using POSIX sockets, built from scratch for learning.

## Status
- [x] Create socket, bind and listen on localhost
- [ ] Accept connections
- [ ] Parse HTTP requests
- [ ] Serve responses and static files
- [ ] Handle multiple clients

## Build and run
gcc -Wall -Wextra -g server.c -o server
./server