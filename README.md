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