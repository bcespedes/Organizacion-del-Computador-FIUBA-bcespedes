JMP seguir

seguir:
SET R0, 0x07    ; 1 1 1
SET R1, 0x05    ; 1 0 1
SET R2, 0x08    ; (1) 0 0 0
SET R3, 0x09    ; (1) 0 0 1

testflags:
SETFL R0  ; Todo 1
SETFL R1  ; Algunos 1
SETFL R2  ; Mayor a 7, todo 0
SETFL R3  ; Mayor a 7, algunos 1

halt:
JMP halt
