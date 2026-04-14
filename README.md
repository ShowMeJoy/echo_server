# TCP Echo server

A simple TCP echo server written in C. Accepts client connection and sends back whatever it receives.

## Build & Run

Dependencies: GCC, Make, Linux

```bash
make            # build and run 
make build      # build only
make clean      # remove binary
```


## Usage

Start the server, then connect with netcat in separate terminal:

```bash
nc localhost 8080
```

Type anything - the server will echo it back. 
