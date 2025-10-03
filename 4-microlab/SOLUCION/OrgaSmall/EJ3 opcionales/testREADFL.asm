JMP seguir

seguir:
SET R0, 0xFF
SET R1, 0x01

testflags:
ADD R0, R1
READFL R2

halt:
JMP halt
