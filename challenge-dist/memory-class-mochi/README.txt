Memory-Class Mochi — SysV AMD64 memory-class structure arguments / ROP

The hidden serving function takes a 24-byte structure by value. Under the
SysV AMD64 ABI, this aggregate is passed on the stack rather than in registers.
Build a ROP layout with the structure fields in the right place and preserve
the required stack alignment.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: memory-class-mochi
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
