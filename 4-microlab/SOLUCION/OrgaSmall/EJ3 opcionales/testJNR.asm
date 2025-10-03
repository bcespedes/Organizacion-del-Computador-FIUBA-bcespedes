JMP seguir

seguir:
SET R0, show
SET R1, 0xFE
SET R2, 0x01
JMP testjump

show:
SET R7, 0x42
JMP halt

testjump:
ADD R1, R2
JNR R0

halt:
JMP halt
