Concat Congee — bounded inputs, unbounded string concatenation

The kitchen accepts a base note and a finishing note, checking each input
separately. Notice how strcat combines them into a single fixed-size receipt.
Can the adjacent approval field be changed without overwriting control data?

Local use:
  ./run.sh
  nc 127.0.0.1 31337
  ./run.sh stop

The service binds only to 127.0.0.1:31337 by default. Set PORT to another
available localhost port for author-side verification; the container still
listens on 31337. The flag is derived from the distributed binary and stored
in a Docker volume, not in the binary or image.

Challenge ID: concat-congee
Architecture: amd64
Mitigations: NX / Stack Canary / Full RELRO / No PIE
