Stacked Stracciatella — stack buffer overflow / ret2win

The order counter reserves 40 bytes for a note but its reader accepts 96.
Find the saved return address and redirect it to the hidden kitchen routine.
The challenge is a local amd64 ELF with NX enabled and no PIE.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: stacked-stracciatella
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
