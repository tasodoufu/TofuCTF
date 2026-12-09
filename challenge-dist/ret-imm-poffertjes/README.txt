RET-Imm Poffertjes
==================

Local amd64 pwn challenge: use the x86 ret-imm16 stack adjustment in a ROP
chain. The `pop rdi; ret $0x10` gadget skips two stack words after selecting
the ticket argument.

Requirements: Docker and a local `nc` client.

Start the service:
  ./run.sh

Connect locally:
  nc 127.0.0.1 31337

Stop the service and remove its container and flag volume:
  ./run.sh stop

The service binds only to 127.0.0.1. The author source and exploit are not
included in this distribution.
