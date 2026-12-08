Counted Cannelloni — fread element-count/byte-count confusion / stack overflow / ret2win

The order card is a byte array, but the counter passes an eight-byte element
size to fread. Work out how the size and element count combine, then use the
oversized card to return to the hidden recipe.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: counted-cannelloni
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
