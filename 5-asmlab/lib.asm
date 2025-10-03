global strClone
global strPrint
global strCmp
global strLen
global strDelete

global arrayNew
global arrayDelete
global arrayPrint
global arrayGetSize
global arrayAddLast
global arrayGet
global arrayRemove
global arraySwap

global cardCmp
global cardClone
global cardAddStacked
global cardDelete
global cardGetSuit
global cardGetNumber
global cardGetStacked
global cardPrint
global cardNew


extern malloc
extern free
extern fputs

extern getCloneFunction
extern getPrintFunction
extern getDeleteFunction

extern listNew
extern listPrint
extern listClone
extern listAddFirst
extern listDelete

extern intClone
extern intPrint
extern intCmp
extern intDelete


NULL_STR db "NULL", 0

BRACKET_OPEN db '[', 0
BRACKET_CLOSE db ']', 0
COMMA db ',', 0

BRACE_OPEN db '{', 0
HYPHEN db '-', 0
BRACE_CLOSE db '}', 0


%define OFFSET_ARRAY_TYPE 0
%define OFFSET_ARRAY_SIZE 4
%define OFFSET_ARRAY_CAPACITY 5
%define OFFSET_ARRAY_DATA 8
%define ARRAY_SIZE 16

%define OFFSET_CARD_SUIT 0
%define OFFSET_CARD_NUMBER 8
%define OFFSET_CARD_STACKED 16
%define CARD_SIZE 24
%define TYPE_CARD 3


section .text



; ** String **

;char* strClone(char* a);
strClone:

    push rbp
    mov rbp, rsp
    push r12
    push r13
    push r14
    sub rsp, 8

    mov r12, rdi                    ; r12 = a

    mov rdi, r12                    ; rdi = a
    call strLen
    mov r13, rax                    ; r13 = len(a)
    inc r13                         ; r13 = len(a) + 1

    mov rdi, r13
    call malloc
    mov r14, rax                    ; r14 = clonedStr

    mov r8, 0                       ; i = 0
    .loop:
        cmp r8b, r13b
        je .endLoop                 ; i == len(a) + 1
        mov r9b, BYTE [r12 + r8]    ; r9b = a[i]
        mov BYTE [r14 + r8], r9b    ; clonedStr[i] = a[i]
        inc r8b                     ; i++
        jmp .loop
    
    .endLoop:
        mov rax, r14                ; rax = clonedStr

    add rsp, 8
    pop r14
    pop r13
    pop r12
    pop rbp

ret


;void strPrint(char* a, FILE* pFile)
strPrint:

    push rbp
    mov rbp, rsp
    push r12
    push r13

    mov r12, rdi                ; r12 = a
    mov r13, rsi                ; r13 = *pFile

    cmp rdi, 0                  ; a == NULL
    jnz .notNullPointer

    .nullOrEmptyString:
        mov rdi, NULL_STR       ; a = "NULL"
        mov rsi, r13            ; rsi = *pFile
        jmp .writeString

    .notNullPointer:
        mov al, BYTE [rdi]      ; al = a[0]
        cmp al, 0               ; *a == 0
        jz .nullOrEmptyString   ; verifico si a[0] == "\0"
        mov rdi, r12            ; rdi = a
        mov rsi, r13            ; rsi = *pFile

    .writeString:
        call fputs

    pop r13
    pop r12
    pop rbp

ret


;uint32_t strLen(char* a);
strLen:

    push rbp
    mov rbp, rsp
    push r12
    sub rsp, 8

    mov r12d, 0                 ; uint32_t size = 0

    .whileNotZero:              ; do {
        inc r12d                    ; size++
        inc rdi                     ; a++
        cmp BYTE [rdi - 1], 0
        jne .whileNotZero       ; } while (*a != '\0')

    dec r12d                    ; size--  // fix do-while 1-offset
    mov eax, r12d               ; return size

    add rsp, 8
    pop r12
    pop rbp

ret


;int32_t strCmp(char* a, char* b);
strCmp:

    push rbp
    mov rbp, rsp
    push r12
    push r13

    mov r12, rdi                    ; r12 = a
    mov r13, rsi                    ; r13 = b

    .loop:
        mov r8b, BYTE [r12]         ; r8b  = *a
        mov r9b, BYTE [r13]         ; r9b = *b
        cmp r8b, 0                  ; *a == "\0"
        je .endLoop
        cmp r9b, 0                  ; *b == "\0"
        je .endLoop
        cmp r8b, r9b
        jl .aLessThanB              ; *a < b
        jg .aGreaterThanB           ; *a > b
        inc r12                     ; a++
        inc r13                     ; b++
        jmp .loop

    .endLoop:
        cmp r8b, 0                  ; si *a == "\0", verifico si *b == "\0" también, sino, b terminö antes que b y a > b
        je .checkEquality
        jne .aGreaterThanB

    .checkEquality:
        cmp r9b, 0                  ; si *b == "\0", son iguales, sino, a terminö antes que b y a < b
        je .aEqualToB
        jne .aLessThanB

    .aEqualToB:
        mov eax, 0                  ; muevo 0 al registro eax (32 bits)
        jmp .end

    .aGreaterThanB:
        mov eax, -1                 ; muevo -1 al registro eax (32 bits)
        jmp .end

    .aLessThanB:
        mov eax, 1                  ; muevo 1 al registro eax (32 bits)
        jmp .end

    .end:
        pop r13
        pop r12
        pop rbp

ret


;void strDelete(char* a);
strDelete:

    push rbp
    mov rbp, rsp

    call free

    pop rbp

ret



; ** Array **

; uint8_t arrayGetSize(array_t* a)
arrayGetSize:

    push rbp
    mov rbp, rsp

    mov al, BYTE [rdi + OFFSET_ARRAY_SIZE]

    pop rbp

ret


; void arrayAddLast(array_t* a, void* data)
arrayAddLast:

    push rbp
    mov rbp, rsp
    push r12
    push r13
    push r14
    push r15

    mov r12, rdi                                ; r12 = a
    mov r13, rsi                                ; r13 = data
    mov r14, 0                                  ; clean r14
    mov r14b, BYTE [r12 + OFFSET_ARRAY_SIZE]    ; r14b = a -> size

    mov r8, QWORD [r12 + OFFSET_ARRAY_SIZE]
    cmp r8b, BYTE [r12 + OFFSET_ARRAY_CAPACITY]
    je .end                                     ; size == capacity

    mov rdi, QWORD [r12 + OFFSET_ARRAY_TYPE]    ; rdi = a -> type
    call getCloneFunction
    mov r15, rax                                ; r15 = cloneFunc

    mov rdi, r13                                ; rdi = data
    call r15                                    ; (funcClone_t)(data);
    mov r8, rax                                 ; r8 = element to add
    mov r9, QWORD [r12 + OFFSET_ARRAY_DATA]     ; r9 = a -> data
    mov QWORD [r9 + r14 * 8], r8                ; a -> data[a -> size] = element to add
    inc BYTE [r12 + OFFSET_ARRAY_SIZE]          ; a -> size++

.end:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp

ret


; void* arrayGet(array_t* a, uint8_t i)
arrayGet:

    push rbp
    mov rbp, rsp
    push r12
    push r13

    mov r12, rdi                                ; r12 = a
    mov r13, rsi                                ; r13 = i

    cmp r13b, 0
    jl .outOfBounds                             ; i < 0
    cmp r13b, BYTE [r12 + OFFSET_ARRAY_SIZE]
    jge .outOfBounds                            ; i >= a -> size

    mov r8, QWORD [r12 + OFFSET_ARRAY_DATA]     ; r8 = a -> data
    mov rax, QWORD [r8 + r13 * 8]               ; rax = a -> data[i]
    jmp .end

    .outOfBounds:
        mov rax, 0                              ; rax = 0
        jmp .end

    .end:
        pop r13
        pop r12
        pop rbp

ret


; array_t* arrayNew(type_t t, uint8_t capacity)
arrayNew:

    push rbp
    mov rbp, rsp

    push r12
    push r13
    push r14
    sub rsp, 8

    mov r12, rdi                                    ; r12 = t
    mov r13, rsi                                    ; r13 = capacity
    mov rdi, ARRAY_SIZE                             ; rdi = 16 (array size)
    call malloc
    mov r14, rax                                    ; r14 = array
    mov DWORD [r14 + OFFSET_ARRAY_TYPE], r12d       ; array -> type = t
    mov BYTE [r14 + OFFSET_ARRAY_SIZE], 0           ; array -> size = 0
    mov BYTE [r14 + OFFSET_ARRAY_CAPACITY], r13b    ; array -> capacity = capacity

    mov rdi, r13                                    ; rdi = capacity
    shl rdi, 3                                      ; rdi = capacity * 8
    call malloc
    mov QWORD [r14 + OFFSET_ARRAY_DATA], rax        ; array -> data = *data
    mov rax, r14                                    ; rax = array

    add rsp, 8
    pop r14
    pop r13
    pop r12
    pop rbp

ret


; void* arrayRemove(array_t* a, uint8_t i)
arrayRemove:

    push rbp
    mov rbp, rsp
    push r12
    push r13
    push r14
    push r15

    mov r12, rdi                                    ; r12 = a
    mov r13, rsi                                    ; r13 = i

    cmp r13b, BYTE [r12 + OFFSET_ARRAY_SIZE]
    jge .outOfBounds                                ; r13b >= size

    mov rdi, r12
    mov rsi, r13
    call arrayGet

    mov r14, rax                                    ; r14 = rax (element to remove)
    mov r15, r13                                    ; r15 = r13 (j)
    dec BYTE [r12 + OFFSET_ARRAY_SIZE]              ; a -> size--

    .loop:
        cmp r15b, BYTE [r12 + OFFSET_ARRAY_SIZE]
        je .endLoop                                 ; j == a -> size - 1
        mov r8, QWORD [r12 + OFFSET_ARRAY_DATA]
        mov r9, QWORD [r8 + (r15 + 1) * 8]          ; r9 = a -> data[j + 1]
        mov QWORD [r8 + r15 * 8], r9                ; a -> data[j] = a -> data[j + 1]
        inc r15b                                    ; j++
        jmp .loop

    .endLoop:
        mov rax, r14                                ; rax = r14 (element to remove)
        jmp .end

    .outOfBounds:
        mov rax, 0                                  ; rax = 0
        jmp .end

    .end:
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbp

ret


; void arraySwap(array_t* a, uint8_t i, uint8_t j)
arraySwap:

    push rbp
    mov rbp, rsp
    push r12
    push r13
    push r14
    push r15

    mov r12, rdi                                ; array_t* a
    mov r13, rsi                                ; uint8_t  i
    mov r14, rdx                                ; uint8_t  j

    ; a->size
    mov r8, 0
    add r8b, BYTE [r12 + OFFSET_ARRAY_SIZE]

    ; if (i >= a->size) return
    cmp r13b, r8b
    jge .end

    ; if (j >= a->size) return
    cmp r14b, r8b
    jge .end

    ; void *aux = a->data[i]
    call arrayGet
    mov r15, rax                                ; a->data[i]

    ; a->data[i] = a->data[j]
    mov sil, r14b
    call arrayGet
    mov r9, rax                                 ; a->data[j]
    mov r10, QWORD [rdi + OFFSET_ARRAY_DATA]
    mov QWORD [r10 + 8 * r13], r9

    ; a->data[j] = aux
    mov QWORD [r10 + 8 * r14], r15

    .end:
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbp

ret


; void arrayDelete(array_t* a) {
arrayDelete:

    push rbp
    mov rbp, rsp
    push r12
    push r13
    push r14
    add rsp, 8

    mov r12, rdi                                    ; r12 = a

    mov edi, DWORD [r12 + OFFSET_ARRAY_TYPE]        ; edi = a -> type
    call getDeleteFunction
    mov r13, rax                                    ; r13 = deleteFunc

    mov r14, 0                                      ; r14 = 0 (indice)

    .deleteLoop:
        cmp r14b, BYTE [r12 + OFFSET_ARRAY_SIZE]
        je .endLoop                                 ; i == a -> size
        mov r9, QWORD [r12 + OFFSET_ARRAY_DATA]     ; r9 = a -> data
        mov rdi, QWORD [r9 + r14 * 8]               ; rdi = a -> data[i]
        call r13                                    ; (funcDelete_t)(a -> data[i]);
        inc r14b                                    ; i++
        jmp .deleteLoop

    .endLoop:
        mov rdi, QWORD [r12 + OFFSET_ARRAY_DATA]    ; rdi = a -> data
        call free
        mov rdi, r12                                ; rdi = a
        call free

    sub rsp, 8
    pop r14
    pop r13
    pop r12
    pop rbp

ret


; void arrayPrint(array_t* a, FILE* pFile)
arrayPrint:

    push rbp
    mov rbp, rsp
    push r12
    push r13
    push r14
    push r15

    mov r12, rdi                                    ; r12 = a
    mov r13, rsi                                    ; r13 = pFile

    mov edi, BRACKET_OPEN                           ; edi = '['
    mov rsi, r13                                    ; rsi = pFile
    call fputs

    mov edi, DWORD [r12 + OFFSET_ARRAY_TYPE]        ; edi = a -> type
    call getPrintFunction
    mov r14, rax                                    ; r14 = printFunc

    mov r15, 0                                      ; r15 = 0 (indice)

    .printLoop:
        cmp r15b, BYTE [r12 + OFFSET_ARRAY_SIZE]
        je .endLoop                                 ; i == a -> size
        mov r8, QWORD [r12 + OFFSET_ARRAY_DATA]     ; r8 = a -> data
        mov rdi, QWORD [r8 + r15 * 8]               ; rdi = a -> data[i]
        mov rsi, r13                                ; rsi = pFile
        call r14                                    ; (funcPrint_t)(a -> data[i], pFile);
        inc r15b                                    ; i++
        cmp r15b, BYTE [r12 + OFFSET_ARRAY_SIZE]
        jne .writeComma                             ; i < a -> size
        jmp .printLoop

    .writeComma:
        mov edi, COMMA                              ; edi = ','
        mov rsi, r13                                ; rsi = pFile
        call fputs
        jmp .printLoop

    .endLoop:
        mov edi, BRACKET_CLOSE                      ; edi = ']'
        mov rsi, r13                                ; rsi = pFile
        call fputs

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp

ret



; ** Card **

;card_t* cardNew(char* suit, int32_t* number)
cardNew:

    push rbp
    mov rbp, rsp
    push r12
    push r13
    push r14
    sub rsp, 8

    mov r12, rdi                                ; r12 = suit
    mov r13, rsi                                ; r13 = number

    mov rdi, CARD_SIZE                          ; rdi = 24 (sizeof(card_t))
    call malloc
    mov r14, rax                                ; r14 = card
    mov rdi, r12                                ; rdi = suit
    call strClone
    mov QWORD [r14 + OFFSET_CARD_SUIT], rax     ; card -> suit = suit (clonado)
    mov rdi, r13                                ; rdi = number
    call intClone
    mov QWORD [r14 + OFFSET_CARD_NUMBER], rax   ; card -> number = number (clonado)
    mov rdi, TYPE_CARD                          ; rdi = 3 (TypeCard)
    call listNew
    mov QWORD [r14 + OFFSET_CARD_STACKED], rax  ; card -> stacked = stacked (lista vacía)

    mov rax, r14                                ; rax = card

    add rsp, 8
    pop r14
    pop r13
    pop r12
    pop rbp

ret


;char* cardGetSuit(card_t* c)
cardGetSuit:

    push rbp
    mov rbp, rsp

    mov rax, QWORD [rdi + OFFSET_CARD_SUIT]
    
    pop rbp

ret


;int32_t* cardGetNumber(card_t* c)
cardGetNumber:

    push rbp
    mov rbp, rsp

    mov rax, QWORD [rdi + OFFSET_CARD_NUMBER]
    
    pop rbp

ret


;list_t* cardGetStacked(card_t* c)
cardGetStacked:

    push rbp
    mov rbp, rsp

    mov rax, QWORD [rdi + OFFSET_CARD_STACKED]

    pop rbp

ret


;void cardPrint(card_t* c, FILE* pFile)
cardPrint:

    push rbp
    mov rbp, rsp
    push r12
    push r13

    mov r12, rdi                                ; r12 = c
    mov r13, rsi                                ; r13 = pFile

    mov edi, BRACE_OPEN                         ; edi = '{'
    mov rsi, r13                                ; rsi = pFile
    call fputs

    mov rdi, QWORD [r12 + OFFSET_CARD_SUIT]     ; rdi = c -> suit
    mov rsi, r13                                ; rsi = pFile
    call strPrint

    mov edi, HYPHEN                             ; edi = '-'
    mov rsi, r13                                ; rsi = pFile
    call fputs

    mov rdi, QWORD [r12 + OFFSET_CARD_NUMBER]   ; rdi = c -> number
    mov rsi, r13                                ; rsi = pFile
    call intPrint

    mov edi, HYPHEN                             ; edi = '-'
    mov rsi, r13                                ; rsi = pFile
    call fputs

    mov rdi, QWORD [r12 + OFFSET_CARD_STACKED]  ; rdi = c -> stacked
    mov rsi, r13                                ; rsi = pFile
    call listPrint

    mov edi, BRACE_CLOSE                        ; edi = '}'
    mov rsi, r13                                ; rsi = pFile
    call fputs

    pop r13
    pop r12
    pop rbp

ret


;int32_t cardCmp(card_t* a, card_t* b)
cardCmp:

    push rbp
    mov rbp, rsp
    push r12
    push r13

    mov r12, rdi    ; card_t* a
    mov r13, rsi    ; card_t* b

    ; if (cmp != 0) return cmp
    mov rdi, QWORD [r12 + OFFSET_CARD_SUIT]  ; a->suit
    mov rsi, QWORD [r13 + OFFSET_CARD_SUIT]  ; b->suit
    call strCmp
    cmp eax, 0
    jne .end

    ; return intCmp(a->number, a->number)
    mov rdi, QWORD [r12 + OFFSET_CARD_NUMBER]  ; a->number
    mov rsi, QWORD [r13 + OFFSET_CARD_NUMBER]  ; b->number
    call intCmp

    .end:
    pop r13
    pop r12
    pop rbp

ret


;card_t* cardClone(card_t* c)
cardClone:

    push rbp
    mov rbp, rsp
    push r12
    push r13

    mov r12, rdi                                ; r12 = c
    mov rdi, CARD_SIZE                          ; rdi = 24 (sizeof(card_t))
    call malloc
    mov r13, rax                                ; r13 = clonedC

    mov rdi, QWORD [r12 + OFFSET_CARD_SUIT]     ; rdi = c -> suit
    call strClone
    mov QWORD [r13 + OFFSET_CARD_SUIT], rax     ; clonedC -> suit = c -> suit
    mov rdi, QWORD [r12 + OFFSET_CARD_NUMBER]   ; rdi = c -> number
    call intClone
    mov QWORD [r13 + OFFSET_CARD_NUMBER], rax   ; clonedC -> number = c -> number
    mov rdi, QWORD [r12 + OFFSET_CARD_STACKED]  ; rdi = c -> stacked
    call listClone
    mov QWORD [r13 + OFFSET_CARD_STACKED], rax  ; clonedC -> stacked = c -> stackedd

    mov rax, r13                                ; rax = clonedC

    pop r13
    pop r12
    pop rbp

ret


;void cardAddStacked(card_t* c, card_t* card)
cardAddStacked:

    push rbp
    mov rbp, rsp
    push r12
    push r13

    mov r12, rdi                                ; r12 = c
    mov r13, rsi                                ; r13 = card

    mov rdi, QWORD [r12 + OFFSET_CARD_STACKED]  ; rdi = c -> stacked (list)
    mov rsi, r13                                ; rsi = card
    call listAddFirst

    pop r13
    pop r12
    pop rbp

ret


;void cardDelete(card_t* c)
cardDelete:

    push rbp
    mov rbp, rsp
    push r12
    sub rsp, 8

    mov r12, rdi                                ; r12 = c
    mov rdi, QWORD [r12 + OFFSET_CARD_SUIT]     ; rdi = c -> suit
    call strDelete

    mov rdi, QWORD [r12 + OFFSET_CARD_NUMBER]   ; rdi = c -> number
    call intDelete

    mov rdi, QWORD [r12 + OFFSET_CARD_STACKED]  ; rdi = c -> stacked
    call listDelete

    mov rdi, r12                                ; rdi = c
    call free

    add rsp, 8
    pop r12
    pop rbp

ret