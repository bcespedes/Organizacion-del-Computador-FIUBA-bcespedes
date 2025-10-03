JMP seguir

show:
SET R7, 0x42
JMP halt

seguir:
SET R0, show

testjump:
JMPR R0

halt:
JMP halt
