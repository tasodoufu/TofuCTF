VM Bao — custom bytecode VM / off-by-one operand-stack overwrite

The VM has eight operand slots and a separate HALT callback. Inspect how PUSH
checks the stack depth, then use the one extra slot to redirect the callback.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: vm-bao
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
