/*
 * CS:APP Data Lab
 *
 * <Please put your name and userid here>
 *
 * bits.c - Source file with your solutions to the Lab.
 *          This is the file you will hand in to your instructor.
 *
 * WARNING: Do not include the <stdio.h> header; it confuses the dlc
 * compiler. You can still use printf for debugging without including
 * <stdio.h>, although you might get a compiler warning. In general,
 * it's not good practice to ignore compiler warnings, but in this
 * case it's OK.
 */

#if 0
/*
 * Instructions to Students:
 *
 * STEP 1: Read the following instructions carefully.
 */

You will provide your solution to the Data Lab by
editing the collection of functions in this source file.

INTEGER CODING RULES:

  Replace the "return" statement in each function with one
  or more lines of C code that implements the function. Your code
  must conform to the following style:

  int Funct(arg1, arg2, ...) {
      /* brief description of how your implementation works */
      int var1 = Expr1;
      ...
      int varM = ExprM;

      varJ = ExprJ;
      ...
      varN = ExprN;
      return ExprR;
  }

  Each "Expr" is an expression using ONLY the following:
  1. Integer constants 0 through 255 (0xFF), inclusive. You are
      not allowed to use big constants such as 0xffffffff.
  2. Function arguments and local variables (no global variables).
  3. Unary integer operations ! ~
  4. Binary integer operations & ^ | + << >>

  Some of the problems restrict the set of allowed operators even further.
  Each "Expr" may consist of multiple operators. You are not restricted to
  one operator per line.

  You are expressly forbidden to:
  1. Use any control constructs such as if, do, while, for, switch, etc.
  2. Define or use any macros.
  3. Define any additional functions in this file.
  4. Call any functions.
  5. Use any other operations, such as &&, ||, -, or ?:
  6. Use any form of casting.
  7. Use any data type other than int.  This implies that you
     cannot use arrays, structs, or unions.


  You may assume that your machine:
  1. Uses 2s complement, 32-bit representations of integers.
  2. Performs right shifts arithmetically.
  3. Has unpredictable behavior when shifting if the shift amount
     is less than 0 or greater than 31.


EXAMPLES OF ACCEPTABLE CODING STYLE:
  /*
   * pow2plus1 - returns 2^x + 1, where 0 <= x <= 31
   */
  int pow2plus1(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     return (1 << x) + 1;
  }

  /*
   * pow2plus4 - returns 2^x + 4, where 0 <= x <= 31
   */
  int pow2plus4(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     int result = (1 << x);
     result += 4;
     return result;
  }

FLOATING POINT CODING RULES

For the problems that require you to implement floating-point operations,
the coding rules are less strict.  You are allowed to use looping and
conditional control.  You are allowed to use both ints and unsigneds.
You can use arbitrary integer and unsigned constants. You can use any arithmetic,
logical, or comparison operations on int or unsigned data.

You are expressly forbidden to:
  1. Define or use any macros.
  2. Define any additional functions in this file.
  3. Call any functions.
  4. Use any form of casting.
  5. Use any data type other than int or unsigned.  This means that you
     cannot use arrays, structs, or unions.
  6. Use any floating point data types, operations, or constants.


NOTES:
  1. Use the dlc (data lab checker) compiler (described in the handout) to
     check the legality of your solutions.
  2. Each function has a maximum number of operations (integer, logical,
     or comparison) that you are allowed to use for your implementation
     of the function.  The max operator count is checked by dlc.
     Note that assignment ('=') is not counted; you may use as many of
     these as you want without penalty.
  3. Use the btest test harness to check your functions for correctness.
  4. Use the BDD checker to formally verify your functions
  5. The maximum number of ops for each function is given in the
     header comment for each function. If there are any inconsistencies
     between the maximum ops in the writeup and in this file, consider
     this file the authoritative source.

/*
 * STEP 2: Modify the following functions according the coding rules.
 *
 *   IMPORTANT. TO AVOID GRADING SURPRISES:
 *   1. Use the dlc compiler to check that your solutions conform
 *      to the coding rules.
 *   2. Use the BDD checker to formally verify that your solutions produce
 *      the correct answers.
 */


#endif


//1

/* 
 * bitOr - x|y using only ~ and & 
 *   Example: bitOr(6, 5) = 7
 *   Legal ops: ~ &
 *   Max ops: 8
 *   Rating: 1
 */
int bitOr(int x, int y) {

    // De Morgan: x OR y = ~(~x AND ~y)

    int result = 0;

    x =~ x;
    y =~ y;

    result = ~(x & y);

    return result;
}


/*
 * bitParity - returns 1 if x contains an odd number of 0's
 *   Examples: bitParity(5) = 0, bitParity(7) = 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 20
 *   Rating: 4
 */
int bitParity(int x) {

    int result = 0;

    x ^= x >> 16;
    x ^= x >> 8;
    x ^= x >> 4;
    x ^= x >> 2;
    x ^= x >> 1;

    result = x & 0x1;

    /*
    Ejemplo con un número de 8 bits (para evitar los primeros 2 shifts)
    00000111 = 7 en decimal (Shift >> 4) = 00000000

    00000111 ^ 00000000 = 00000111 (Shift >> 2) = 00000001

    00000111 ^ 00000001 = 00000110 (Shift >> 1) = 00000011

    00000110 ^ 00000011 = 00000101

    00000101 & 00000001 = 00000001 (Si fuese un número con 1s pares tendriamos un 0 en el bit menos significativo)
    */

    return result;
}


/* 
 * bitNor - ~(x|y) using only ~ and & 
 *   Example: bitNor(0x6, 0x5) = 0xFFFFFFF8
 *   Legal ops: ~ &
 *   Max ops: 8
 *   Rating: 1
 */
int bitNor(int x, int y) {

    // x NOR y = ~(x OR y)
    // De Morgan: x OR y = ~(~x AND ~y)
    // De Morgan: ~(~(~x AND ~y)) = ~x AND ~y

    int result = 0;

    x =~ x;
    y =~ y;

    result = x & y;

    return result;
}


/* 
 * bitXor - x^y using only ~ and & 
 *   Example: bitXor(4, 5) = 1
 *   Legal ops: ~ &
 *   Max ops: 14
 *   Rating: 1
 */
int bitXor(int x, int y) {

    // x XOR y = (x AND ~y) OR (~x AND y)
    // De Morgan: x OR y = ~(~x AND ~y)
    // De Morgan: (x AND ~y) OR (~x AND y)  = ~(~(x AND ~y) AND ~(~x AND y))

    int notX, notY, result = 0;

    notX = ~x;
    notY = ~y;

    x &= notY;
    y &= notX;

    x =~ x;
    y =~ y;

    result = ~(x & y);

    return result;
}


//2

/* 
 * evenBits - return word with all even-numbered bits set to 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 8
 *   Rating: 1
 */
int evenBits(void) {

    int mask = 0x55;    // En binario = 01010101

    mask |= mask << 8;  // 0x5555, en binario lo mismo de arriba pero con 2 bytes
    mask |= mask << 16; // 0x55555555, en binario lo mismo de arriba pero con 4 bytes

    return mask;
}


/* 
 * anyOddBit - return 1 if any odd-numbered bit in word set to 1
 *   where bits are numbered from 0 (least significant) to 31 (most significant)
 *   Examples anyOddBit(0x5) = 0, anyOddBit(0x7) = 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 2
 */
int anyOddBit(int x) {

    int mask = 0xAA, result = 0;    // 0xAA en binario = 10101010

    mask |= mask << 8;              // 0xAAAA, en binario lo mismo de arriba pero con 2 bytes
    mask |= mask << 16;             // 0xAAAAAAAA, en binario lo mismo de arriba pero con 4 bytes

    result = !!(mask & x);

    return result;
}


/* 
 * byteSwap - swaps the nth byte and the mth byte
 *  Examples: byteSwap(0x12345678, 1, 3) = 0x56341278
 *            byteSwap(0xDEADBEEF, 0, 2) = 0xDEEFBEAD
 *  You may assume that 0 <= n <= 3, 0 <= m <= 3
 *  Legal ops: ! ~ & ^ | + << >>
 *  Max ops: 25
 *  Rating: 2
 */
int byteSwap(int x, int n, int m) {

    int bitsForN = n << 3;  // (X << 3) equals X * 8
    int bitsForM = m << 3;

    // mask for position N
    int takeByteN = 0xFF << bitsForN;           
    int maskN = x & takeByteN;

    // mask for position M
    int takeByteM = 0xFF << bitsForM;
    int maskM = x & takeByteM;

    // mask excluding N and M positions
    int takeNotNM = ~(takeByteN | takeByteM);   
    int maskNotNM = x & takeNotNM;

    // move bits to start and then move to its switched position

    int ONE_AND_ALL_ZEROES = (1 << 31);
    int undoCarrySign_N = ~(ONE_AND_ALL_ZEROES >> bitsForN << 1);
    int undoCarrySign_M = ~(ONE_AND_ALL_ZEROES >> bitsForM << 1);

    int byteN_atStart = (maskN >> bitsForN) & undoCarrySign_N;
    int byteM_atStart = (maskM >> bitsForM) & undoCarrySign_M;

    int swapped_N_to_M = byteN_atStart << bitsForM;
    int swapped_M_to_N = byteM_atStart << bitsForN;

    // concat masks
    return swapped_N_to_M | swapped_M_to_N | maskNotNM;
}


/* 
 * fitsBits - return 1 if x can be represented as an 
 *  n-bit, two's complement integer.
 *   1 <= n <= 32
 *   Examples: fitsBits(5,3) = 0, fitsBits(-4,3) = 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 15
 *   Rating: 2
 */
int fitsBits(int x, int n) {

    int shift, shifted, negatedN = 0;

    negatedN = ~n + 1;                  // caculo n negado
    shift = 32 + negatedN;              // calcula 32 - n . 
    shifted = (x << shift) >> shift;    // desplaza a la izquierda y luego a la derecha

    return !(x ^ shifted);              // Si x es igual al valor extendido, entra en n bits
}


/* 
 * oddBits - return word with all odd-numbered bits set to 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 8
 *   Rating: 2
 */
int oddBits(void) {

    int mask = 0xAA;    // En binario = 10101010

    mask |= mask << 8;  // 0xAAAA, en binario lo mismo de arriba pero con 2 bytes
    mask |= mask << 16; // 0xAAAAAAAA, en binario lo mismo de arriba pero con 4 bytes

    return mask;
}


/* 
 * sign - return 1 if positive, 0 if zero, and -1 if negative
 *  Examples: sign(130) = 1
 *            sign(-23) = -1
 *  Legal ops: ! ~ & ^ | + << >>
 *  Max ops: 10
 *  Rating: 2
 */
int sign(int x) {

    int shiftedX, result = 0;

    shiftedX = x >> 31;         // Se aplica shifteo aritmético (si x es negativo se replica el signo, sino el resultado es 0)

    result = shiftedX | !!x;    // !!x = 1 si x era != 0, !!x = 0 si x era == 0

    return result;
}


//3

/* 
 * addOK - Determine if can compute x+y without overflow
 *   Example: addOK(0x80000000,0x80000000) = 0,
 *            addOK(0x80000000,0x70000000) = 1, 
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 20
 *   Rating: 3
 */
int addOK(int x, int y) {

    int signX, signY, signSum, sum = x + y, result = 0;

    signX = x >> 31;
    signY = y >> 31;
    signSum = sum >> 31;

    // Recordar la definición de overflow, hay que chequear los signos de los operandos y el resultado
    // Si el signo de los operandos es el mismo y el del resultado de la suma es distinto -> overflow
    result = !((signX ^ signSum) & (signY ^ signSum));

    return result;
}


/* 
 * bitMask - Generate a mask consisting of all 1's 
 *   lowbit and highbit
 *   Examples: bitMask(5,3) = 0x38
 *   Assume 0 <= lowbit <= 31, and 0 <= highbit <= 31
 *   If lowbit > highbit, then mask should be all 0's
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 16
 *   Rating: 3
 */
int bitMask(int highbit, int lowbit) {

    int sub = highbit + (~lowbit + 1);
    int sign = (sub >> 31);

    int preMaskHB = ~0 << highbit << 1;
    int preMaskLB = ~0 << lowbit;
    int invertedMask = ~(preMaskHB ^ preMaskLB);

    int invertedResult_AllOneIfNegative = invertedMask | sign;
    int result_AllZeroIfNegative = ~invertedResult_AllOneIfNegative;

    return result_AllZeroIfNegative;
}


/* 
 * conditional - same as x ? y : z 
 *   Example: conditional(2,4,5) = 4
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 16
 *   Rating: 3
 */
int conditional(int x, int y, int z) {

    int mask = !!x << 31 >> 31;//aca creamos una mascara que todos 1 si x != 0, sino todos 0

    return (mask & y) | (~mask & z); //retorna y si x es distinto de 0, sino retorna z
}


/*
 * bitCount - returns count of number of 1's in word
 *   Examples: bitCount(5) = 2, bitCount(7) = 3
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 40
 *   Rating: 4
 */
int bitCount(int x) {

    int singleMask = 0x55, pairMask = 0x33, nibbleMask = 0x0F, result = 0;

    singleMask = (0x55 << 8) | singleMask;
    singleMask = (singleMask << 16) | singleMask;

    pairMask = (0x33 << 8) | pairMask;
    pairMask = (pairMask << 16) | pairMask;

    nibbleMask = (0x0F << 8) | nibbleMask;
    nibbleMask = (nibbleMask << 16) | nibbleMask;

    x = (x & singleMask) + (x >> 1 & singleMask);
    x = (x & pairMask) + (x >> 2 & pairMask);
    x = (x & nibbleMask) + (x >> 4 & nibbleMask);

    x = x + (x >> 8);
    x = x + (x >> 16);

    result = x & 0x3F;

    /*
    Ejemplo con un número de 8 bits: 11111111

    11111111 & 01010101)        = 01010101
    11111111 >> 1 & 01010101    = 11111111 & 01010101 = 01010101
    01010101 + 01010101         = 10101010 (De a uno)

    10101010 & 00110011         = 00100010
    10101010 >> 2 & 00110011    = 11101010 & 00110011 = 00100010
    00100010 + 00100010         = 01000100 (De a pares)

    01000100 & 00001111         = 00000100
    01000100 >> 4 & 00001111    = 00000100 & 00001111 = 00000100
    00000100 + 00000100         = 00001000 (De a nibbles)

    Los ultimos 2 shifts (>> 8 y >> 16) ya no tendrían sentido, pues en todo caso darían 0
    Por ultimo, filtramos los primeros 6 bits con la máscara 0x3F = 0000...00111111
    El resultado es 00001000 = 8 en decimal
    */

    return result;
}


/* 
 * bitMatch - Create mask indicating which bits in x match those in y
 *            using only ~ and & 
 *   Example: bitMatch(0x7, 0xE) = 0x6
 *   Legal ops: ~ & |
 *   Max ops: 14
 *   Rating: 1
 */
int bitMatch(int x, int y) {

    int result, notX, notY = 0;

    // Para lograr el objetivo en esta función, solo basta con hacer ~x ^ y
    // Como no podemos usar el operador ^, podemos aplicar la definición de XOR y negar el resultado: x XOR y = (x AND ~y) OR (~x AND y)

    notX = ~x;
    notY = ~y;

    x &= notY;
    y &= notX;

    result = ~(x | y);

    return result;
}


/* 
 * replaceByte(x,n,c) - Replace byte n in x with c
 *   Bytes numbered from 0 (LSB) to 3 (MSB)
 *   Examples: replaceByte(0x12345678,1,0xab) = 0x1234ab78
 *   You can assume 0 <= n <= 3 and 0 <= c <= 255
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 10
 *   Rating: 3
 */
int replaceByte(int x, int n, int c) {

    int mask = 0xFF << (n << 3), result = 0;    // Creo una máscara que sea del estilo: 0x00FF0000 (siendo el byte FF el que quiero reemplazar) n << 3 = n * 8

    mask =~ mask;                               // Convierto la máscara en 0xFF00FFFF (por ejemplo) para transformar en 0 el byte a reemplazar

    c = c << (n << 3);                          // Muevo el byte reemplazante a la posición deseada haciendo n << 3 = n * 8 = 8 * numero de byte a reemplazar

    x &= mask;                                  // Transformo en 0 el byte a reemplazar

    result = x | c;

    return result;
}


//4

/*
 * satAdd - adds two numbers but when positive overflow occurs, returns
 *          maximum possible value, and when negative overflow occurs,
 *          it returns minimum negative value.
 *   Examples: satAdd(0x40000000,0x40000000) = 0x7fffffff
 *             satAdd(0x80000000,0xffffffff) = 0x80000000
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 30
 *   Rating: 4
 */
int satAdd(int x, int y) {

    int TMin, TMax, sum = x + y, signX, signY, signSum, posOverflow, negOverflow, result = 0;

    TMin = 1 << 31;
    TMax = ~TMin;

    signX = x >> 31;
    signY = y >> 31;
    signSum = sum >> 31;

    // Chequeamos ambas condiciones:
    // Overflow positivo = sumandos positivos y resultado negativo
    // Overflow negativo = sumandos negativos y resultado positivo
    posOverflow = ~signX & ~signY & signSum;
    negOverflow = signX & signY & ~signSum;

    result = (posOverflow & TMax) | (negOverflow & TMin) | (~(posOverflow | negOverflow) & sum);

    return result;
}


/*
 * satMul2 - multiplies by 2, saturating to Tmin or Tmax if overflow
 *   Examples: satMul2(0x30000000) = 0x60000000
 *             satMul2(0x40000000) = 0x7FFFFFFF (saturate to TMax)
 *             satMul2(0x80000001) = 0x80000000 (saturate to TMin)
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 20
 *   Rating: 3
 */
int satMul2(int x) {

    int TMin, TMax, twoTimesX = x << 1, signX, signTwoTimesX, posOverflow, negOverflow, result = 0;

    TMin = 1 << 31;
    TMax = ~TMin;

    signX = x >> 31;
    signTwoTimesX = twoTimesX >> 31;

    // Reutilizando parte de la lógica de satAdd...
    // Chequeamos ambas condiciones:
    // Overflow positivo = multiplicando positivo y resultado negativo
    // Overflow negativo = multiplicando negativo y resultado positivo
    posOverflow = ~signX & signTwoTimesX;
    negOverflow = signX & ~signTwoTimesX;

    result = (posOverflow & TMax) | (negOverflow & TMin) | (~(posOverflow | negOverflow) & twoTimesX);

    return result;
}


/* 
 * isNonZero - Check whether x is nonzero using
 *              the legal operators except !
 *   Examples: isNonZero(3) = 1, isNonZero(0) = 0
 *   Legal ops: ~ & ^ | + << >>
 *   Max ops: 10
 *   Rating: 4 
 */
int isNonZero(int x) {

    int negatedX = ~x + 1, result = 0;

    result = x | negatedX;  // Si x no es 0, en este punto, el bit más significativo (el de signo) inevitablemente será 1

    result = result >> 31;

    // Si x no es 0, y aplicamos este shift se aplicará el shift aritmético, resultando en que tendremos:
    // Si x es 0, result = 0x00000000 si x es distinto de 0, result = 0xFFFFFFFF

    result &= 0x01;         // Aqui forzamos a que todos los bits sean 0, salvo el menos significativo, si el menos significativo es 1, significa que el número no era 0

    return result;
}


/* 
 * rotateRight - Rotate x to the right by n
 *   Can assume that 0 <= n <= 31
 *   Examples: rotateRight(0x87654321,4) = 0x18765432
 *   Legal ops: ~ & ^ | + << >> !
 *   Max ops: 25
 *   Rating: 3 
 */
int rotateRight(int x, int n) {

    int negatedN, mask, shiftLeft, shiftRight, result = 0;

    negatedN = ~n + 1;
    mask = ~(~0 << (32 + negatedN));    // mask tendrá 1 en todas las posiciones, salvo de 32 hacia 32 - n

    shiftLeft = x << (32 + negatedN);   // shifteamos a izquierda 32 - n para mover los bit a rotar a la posicion deseada
    shiftRight = x >> n;                // shifteamos a derecha n para dejar lugar para los bits a rotar

    shiftRight &= mask;                 // aplicamos la máscara para convertir en 0 los bits luego de shiftear a derecha 

    result = shiftLeft | shiftRight;    // combinamos los resultados

    return result;
}


//float

/* 
 * floatAbsVal - Return bit-level equivalent of absolute value of f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representations of
 *   single-precision floating point values.
 *   When argument is NaN, return argument..
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 10
 *   Rating: 2
 */
unsigned floatAbsVal(unsigned uf) {

    unsigned mask, absVal, exp, mantissa, isNaN;

    mask = 0x7FFFFFFF;                   // mascara para eliminar el signo
    absVal = uf & mask;                  // se calculo el absoluto borrando con la mascara, eliminando el signo
    exp = (absVal >> 23);                   // desplazo a la derecha
    mantissa = absVal & 0x7FFFFF;            // calculo la mantisa(no se porque con 0x7FFFFFF funciona, supongo que aceptara en float)
    isNaN = (exp == 0xFF && mantissa != 0);  // calculo el nan para ver si 

    if (isNaN)                              // si es nan devuelvo el atgumento
        return uf;

    return absVal;                          // se devuelve el valor absoluto
}


/* 
 * floatIsEqual - Compute f == g for floating point arguments f and g.
 *   Both the arguments are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representations of
 *   single-precision floating point values.
 *   If either argument is NaN, return 0.
 *   +0 and -0 are considered equal.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 25
 *   Rating: 2
 */
int floatIsEqual(unsigned uf, unsigned ug) {

    int true = 1, false = 0;

    // is NaN:  (has NaN mask) && (without NaN mask is != 0) 
    int NaN_Mask = 0x7F800000;
    int uf_isNaN = ((uf & NaN_Mask) == NaN_Mask) && (!(uf << 9) == 0);
    int ug_isNaN = ((ug & NaN_Mask) == NaN_Mask) && (!(ug << 9) == 0);

    // Both are zero
    if ((uf << 1 == 0) && (ug << 1 == 0))
        return true;

    // Either are NaN
    if (uf_isNaN || ug_isNaN)
        return false;

    // NO more edge cases, if equals bit by bit -> equal
    if (uf == ug)
        return true;

    return false;
}


/* 
 * floatNegate - Return bit-level equivalent of expression -f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representations of
 *   single-precision floating point values.
 *   When argument is NaN, return argument.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 10
 *   Rating: 2
 */
unsigned floatNegate(unsigned uf) {

    unsigned exponent, mantissa, isNaN;

    exponent = (uf & 0x7F800000); //obtener exp
    mantissa = (uf & 0x007FFFFF); // obtener mantisa
    isNaN = (exponent == 0x7F800000 && mantissa != 0);

    if (isNaN)
        return uf; //si es nan devuelvo el valor original

    return uf ^ 0x80000000; //devuelvo el valor negado
}


/* 
 * floatIsLess - Compute f < g for floating point arguments f and g.
 *   Both the arguments are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representations of
 *   single-precision floating point values.
 *   If either argument is NaN, return 0.
 *   +0 and -0 are considered equal.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 3
 */
int floatIsLess(unsigned uf, unsigned ug) {

    int true = 1, false = 0;

    // is NaN:  (has NaN mask) && (without NaN mask is != 0) 
    int NaN_Mask = 0x7F800000;
    int uf_isNaN = ((uf & NaN_Mask) == NaN_Mask) && (uf << 9);
    int ug_isNaN = ((ug & NaN_Mask) == NaN_Mask) && (ug << 9);

    unsigned plusInfinity  = 0x7F800000;
    unsigned minusInfinity = 0xFF800000;

    unsigned ufSign = (uf >> 31);
    int uf_isPositive = !ufSign;
    int uf_isNegative = !uf_isPositive;

    unsigned ugSign = (ug >> 31);

    unsigned uf_absValue = uf << 1;
    unsigned ug_absValue = ug << 1;

    // Both are zero
    if ((uf_absValue == 0) && (ug_absValue == 0))
        return false;

    // Either are NaN
    if (uf_isNaN || ug_isNaN)
        return false;

    // + Infinity 0 1111... 0....
    if (uf != plusInfinity && ug == plusInfinity)
        return true;

    // - Infinity 1 1111... 0....
    if (uf == minusInfinity && ug != minusInfinity)
        return true;

    // < 0 and > 0
    if (ufSign > ugSign)
        return true;

    // > 0 and < 0
    if (ufSign < ugSign)
        return false;

    // same sign (+), compare abs value
    if (uf_isPositive && (uf_absValue < ug_absValue))
        return true;

    // same sign (-), compare abs value
    if (uf_isNegative && (uf_absValue > ug_absValue))
        return true;

    return false;
}


/* 
 * floatFloat2Int - Return bit-level equivalent of expression (int) f
 *   for floating point argument f.
 *   Argument is passed as unsigned int, but
 *   it is to be interpreted as the bit-level representation of a
 *   single-precision floating point value.
 *   Anything out of range (including NaN and infinity) should return
 *   0x80000000u.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
int floatFloat2Int(unsigned uf) {

    int sign = (uf >> 31) & 0x1;
    int exponent = (0xff & (uf >> 23)) - 127;
    int mask_mant = ~((1 << 31) >> 8 );
    int mantissa = ((uf & mask_mant) | (0x1 << 23));

    if (exponent > 31)
        return (0x1 << 31); // manejo de overflow

    if (exponent > 23) //ajsuta la mantisa segun el exponente
        mantissa = mantissa << (exponent- 23);
    else
        mantissa = mantissa >> (23 - exponent);

    if (exponent < 0)// maneja underflow
        return 0;

    return sign ?(~mantissa + 1): mantissa; //aplica el signo al resultado
}


/* 
 * floatPower2 - Return bit-level equivalent of the expression 2.0^x
 *   (2.0 raised to the power x) for any 32-bit integer x.
 *
 *   The unsigned value that is returned should have the identical bit
 *   representation as the single-precision floating-point number 2.0^x.
 *   If the result is too small to be represented as a denorm, return
 *   0. If too large, return +INF.
 * 
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. Also if, while 
 *   Max ops: 30 
 *   Rating: 4
 */
unsigned floatPower2(int x) {

    int exponent, plusInfinity = 0x7F800000;

    //estos 2 IFs son para manejar los casos especiales, underflow y overflow
    if (x < -126)
        return 0;

    if (x > 127)
        return plusInfinity; 

    exponent = 127 + x; //ajustamos el exponente para el formato IEEE 754

    return exponent << 23;
}
