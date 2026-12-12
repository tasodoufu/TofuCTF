Stage-2 Takoyaki — ret2read / staged ROP / BSS stack pivot

The first card overflows a 32-byte stack buffer. Use a first-stage ROP chain
that prints the second-stage prompt, reads a second chain into the serving
area, and pivots RSP there. The second stage can then reach the hidden order.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: stage-2-takoyaki
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
