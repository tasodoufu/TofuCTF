UB Babka — signed-overflow check / compiler optimization / ret2win

The counter adds 128 to a signed length before checking it. Under the provided
-O2 build, the range check assumes signed overflow cannot occur. The later
8-bit conversion turns a large accepted value into a 127-byte read into a
40-byte stack note. Trace the optimized guard, calculate the saved-return
address offset, and return to the hidden kitchen routine.

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: ub-babka
Architecture: amd64
Mitigations: NX / Full RELRO / No PIE
