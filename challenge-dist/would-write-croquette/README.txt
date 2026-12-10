Would-Write Croquette
=====================

Local amd64 pwn challenge: snprintf returns the length it wanted to write,
which may be larger than its destination. The service mistakenly reuses that
count as the size of a raw read into a stack object whose callback follows the
64-byte preview.

Requirements: Docker and a local `nc` client.

Start the service:
  ./run.sh

Connect locally:
  nc 127.0.0.1 31337

Stop the service and remove its container and flag volume:
  ./run.sh stop

The service binds only to 127.0.0.1. The author source and exploit are not
included in this distribution.
