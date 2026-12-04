Sretzel — SysV AMD64 structure return / hidden sret pointer / ROP

The kitchen's reveal_recipe function returns a structure larger than 16 bytes.
On SysV AMD64, the caller-provided result buffer is passed as a hidden first
argument in RDI. Reach the function with a valid writable result pointer while
preserving the required stack alignment.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: sretzel
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
