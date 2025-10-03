JMP seguir

seguir:
SET R0, show
SET R1, 0xFF
SET R2, 0x01
JMP testjump

show:
SET R7, 0x42
JMP halt

testjump:
ADD R1, R2
JZR R0

halt:
JMP halt
