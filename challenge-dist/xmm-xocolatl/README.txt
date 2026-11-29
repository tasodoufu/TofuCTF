XMM Xocolatl — SysV AMD64 floating-point argument in XMM0 / ROP

The 64-byte chocolate order card overflows into the saved return address. The
hidden serving function expects the exact double 13.375 in XMM0, not in an
integer argument register. Build a ROP chain that transfers the double's IEEE
754 bit pattern from RAX into XMM0 before calling it.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: xmm-xocolatl
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
