High-Bit Hummus — TofuCTF #69

Topic: signed 8-bit index decoding, a missing lower-bound check, and a
one-byte write across a structure field boundary.
Architecture: amd64 Linux ELF

Start the local service (Docker required):
  ./run.sh

Connect from this machine:
  nc 127.0.0.1 31337

The service asks for a slot number and a byte value, both in decimal. The
prompt's advertised slot range is 0 through 7.

Stop the service and remove its container and flag volume:
  ./run.sh stop

The service binds only to 127.0.0.1. Do not expose it to an untrusted network.
