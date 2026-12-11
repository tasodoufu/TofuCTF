PLT Popover — ret2plt / ROP argument setup

The order terminal keeps today's special in a global buffer. A 64-byte card
is read without a matching bound, and the program already imports puts through
the PLT. Return through the alignment gadget, set RDI to the buffer, and call
puts@plt to print the special.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: plt-popover
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE / ASLR
