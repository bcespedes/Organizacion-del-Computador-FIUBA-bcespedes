JMP seguir

seguir:
SET R0, 0x55
SET R1, 0xAA

testmix:
MIX R0, R1

halt:
JMP halt
