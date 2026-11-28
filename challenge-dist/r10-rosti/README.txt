R10 Rösti — ret2syscall / Linux x86-64 syscall ABI / R10 argument control

The order card has a 64-byte stack buffer, but the kitchen reads up to 256
bytes. Build a ROP chain that opens /flag and sends it to standard output
using Linux syscalls. Remember that syscall arguments use RDI, RSI, RDX, R10,
R8, R9; the fourth argument is in R10, not the SysV function-call register RCX.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: r10-rosti
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
