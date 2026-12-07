Dispatch Danish — out-of-bounds function-pointer dispatch

The counter offers three pastries, but its dispatch table has a neighboring
entry. Check the index handling and the layout of the dispatch board.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: dispatch-danish
Architecture: amd64
Mitigations: NX / Stack Canary / PIE / Full RELRO
