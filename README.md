# Author
Kibalo Béni TAGBA

# Port Scanner

This project is a simple TCP port scanner developed for educational purposes.  
It demonstrates how network ports work, how TCP connections are established, and how open ports can be identified using socket programming.

## Simple Python Version

### Goals and Implementation

This version aims to verify the availability of well-known ports (1–1024) by performing a full TCP IPv4 connection.

The target IPv4 address is provided via the command line.  
For each port, a TCP socket is created and a connection attempt is made using the `connect_ex()` system call.

A timeout is configured in order to:
- avoid indefinite blocking,
- detect filtered ports,
- and ensure the scan completes in a reasonable amount of time.

### Execution

Navigate to `/port_scanner/SimplePythonVersion` and execute (for localhost):

```bash
python3 SimpleScanner.py 127.0.0.1
```

### Limitations

This method relies on a full TCP connection attempt (connect_ex()), which makes the scan inefficient in several aspects.  
First, the scan is sequential and slow:
- Each port is scanned one after another.
- Each attempt requires a complete TCP handshake.
- For filtered ports, the program waits until the timeout expires.

For example, if 500 ports are filtered and a 1-second timeout is used, the scan will take approximately 500 seconds.  
Second, this method provides limited information:
- It does not distinguish between closed and filtered ports.
- It cannot determine whether packets are blocked by a firewall or if the host is unreachable.
- It only reports whether a port is open or not.

Finally, this approach does not scale well:
- One socket is created per port.
- Connections are repeatedly opened and closed.
- No reuse or parallelization is performed.

As a result, this method leads to:
- increased CPU usage,
- potential resource saturation during large scans,
- reduced scalability compared to parallel or asynchronous scanning techniques.

## C version
### Scanner C mono-port

#### Goals and Implementation
The goal of this version is to implement a minimal TCP port scanner in C in order to understand how port scanning works at a low level using BSD sockets.

This program verifies whether a single TCP port is open on a given IPv4 host by attempting to establish a TCP connection using the connect() system call.
The target IPv4 address and port number are provided via the command line and are first validated to ensure correct input.

The scanner creates a TCP/IPv4 socket (AF_INET, SOCK_STREAM) and constructs a sockaddr_in structure containing the destination address and port in network byte order.
The IP address is converted from its human-readable presentation format to its binary network representation using inet_pton().

A successful call to connect() indicates that the TCP handshake has completed and that a service is actively listening on the target port.
If the connection fails, the error is reported using errno, allowing basic interpretation of closed or unreachable ports.

This mono-port implementation serves as a foundational step for later extensions, such as scanning a range of ports, adding application-level timeouts, and improving performance and accuracy.

#### Execution

Navigate to `/port_scanner/CVersion` and execute (for localhost and port 80):

(for compilation)
```bash
gcc -Wall -Wextra -O2 -o MonoScan MonoScan.c
```
(for execution)
```bash
./MonoScan 127.0.0.1 80
```
#### Comparison with the Python Version

Compared to the Python implementation, this C version operates at a lower level and interacts directly with the operating system through system calls such as socket() and connect().

While the C version provides a deeper understanding of network programming concepts (such as byte order, address structures, and error handling with errno), the Python version is more concise, easier to read, and faster to implement.

Python abstracts many low-level details, including timeout management and socket configuration, making it more suitable for rapid prototyping and educational demonstrations. In contrast, C requires explicit handling of every networking component, which increases complexity but offers greater control.

#### Limitations

Although this mono-port C implementation demonstrates the core principle of TCP port scanning, it has several important limitations.

1. Blocking Behavior (No Application-Level Timeout)

The connect() function is blocking by default and relies on the operating system’s internal TCP timeout mechanism.
If the target port is filtered or silently dropped by a firewall, the program may block for several seconds before returning.

This behavior becomes inefficient when scanning multiple ports and will be addressed in the next version by implementing a controlled timeout mechanism.

2. Single-Port Scope

This implementation scans only one port at a time.
It does not yet support scanning a range of ports, which limits its usefulness for real analysis or auditing tasks.

The next version will introduce a loop structure to scan multiple ports sequentially.

3. Limited Port State Classification

Currently, the program distinguishes only between:

successful connection (open port)

failed connection (closed/error)

However, it does not precisely differentiate between:

closed ports,

filtered ports,

unreachable hosts.

Improved classification based on errno and timeout handling will be explored in later iterations.

4. No Performance Optimization

Each connection attempt creates a new socket and performs a full TCP handshake.
There is no parallelization, asynchronous handling, or resource optimization.

As a result, the implementation is not scalable for large port ranges.
Performance improvements will be considered in future versions.