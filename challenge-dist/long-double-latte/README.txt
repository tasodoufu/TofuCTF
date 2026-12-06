Long Double Latte — SysV AMD64 x87 extended-precision stack argument

The serving gate checks the 80-bit value 1.0L. Under the AMD64 ABI this
long-double argument is passed in a 16-byte stack slot, not an integer/SSE
argument register. A long order card overwrites the saved return address;
account for the ABI entry alignment and encode the extended-precision value.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: long-double-latte
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
