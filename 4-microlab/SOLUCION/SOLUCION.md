# Taller de Microarquitectura (Grupo 17)




# Secuenciales



## Análisis de regZ



### 1) ¿Cuáles son y qué representa cada entrada y cada salida del componente? ¿Cuáles entradas deben ser consideradas como de control?


* <b>clk</b>: es la señal de clock
* <b>Reg_in</b>: es el bit de entrada que quiero escribir en el flip-flop D.
* <b>w</b>: es una entrada de control "WriteEnable" del registro.
* <b>en_out</b>: es la entrada de control "EnableOutput" del registro. La señal activa (o no) el buffer para que deje pasar el bit de salida del registro.
* <b>Reg_debug</b>: permite ver el valor de salida del registro.
* <b>Reg_output</b>: es el bit que se encuentra almacenado en el flip-flop.

Las entradas consideradas como de control son:
* w.
* en_out.


### COMENTARIOS


* "clk" y "w" tienen que estar en 1 a la vez para que se permita la escritura del bit.

* Si el bit de "Reg_in" cambia de valor, este no se va a ver reflejado en el flip-flop hasta que se complete un ciclo de reloj (1 -> 0 -> 1).



## Análisis de regBank



### 2) Escribir una secuencia de activación y desactivación de entradas para que el registro R1 pase a tener el valor 1.


* Paso 0: clock en 0
* Paso 1: enviamos un bit 1 en cualquier orden a los siguientes pines (El orden de activación no importa, porque solo importa que estén los 3 pines en 1 cuando llegue el siguiente ciclo del reloj):
    * input_bit
    * en_input_bit
    * w (del registro R1)
* Paso 2: poner el bit de clock en 1 ---> se escribe el bit 1 en R1.
* Paso 3: poner el clock en 0.
* Paso 4: poner el bit de write de R1 (w) en 0 para impedir escritura accidental.


![grafico](./Secuenciales/secuenciales_2.png)


### 3) Dar una secuencia de activaciones que inicialmente ponga un valor 1 en R0, luego que este valor se transfiera a R1, luego que el valor de R2 pase a R0 y finalmente el valor de R1 a R2.


* Paso 0: clock en 0


#### Para poner un bit 1 en R0:


* Paso 1: mandamos un bit 1 a input_bit, en_input_bit, w (R0).
* Paso 2: clock en 1  -->  se escribe el 1 en R0.
* Paso 3: clock en 0.
* Paso 4: mandamos un bit 0 a input_bit, en_input_bit, w (R0).


#### Para transferir el valor de R0 a R1:


* Paso 5: mandar un bit 1 a: w (R1), en_out (R0).
* Paso 6: clock en 1  -->  se escribe el valor de R0 en R1.
* Paso 7: clock en 0.
* Paso 8: mandar un bit 0 a: w (R1), en_out (R0).


#### Para transferir el valor de R2 a R0:


* Paso 9: mandar un bit 1 a: w (R0), en_out (R2).
* Paso 10: clock en 1  -->  se escribe el valor de R2 en R0.
* Paso 11: clock en 0.
* Paso 12: mandar un bit 0 a: w (R0), en_out (R2).


#### Para transferir el valor de R1 a R2:


* Paso 13: mandar un bit 1 a: w (R2), en_out (R1).
* Paso 14: clock en 1  -->  se escribe el valor de R1 en R2.
* Paso 15: clock en 0.
* Paso 16: mandar un bit 0 a: w (R2), en_out (R1).


![grafico](./Secuenciales/secuenciales_3.png)




# OrgaSmall



## 1. Análisis


### Recorrer la máquina y la hoja de datos, estudiar el funcionamiento de los circuitos indicados y responder las siguientes preguntas:


#### ¿Cuál es el tamaño de la memoria?


* La memoria es de 256 palabras de 8 bits.


#### ¿Qué tamaño tiene el PC?


* El tamaño del PC es de 8 bits o 1 byte (no perder de vista que es un registro).


#### Observando el formato de instrucción y los CodOp de la hoja de datos: ¿Cuántas instrucciones nuevas se podrían agregar respetando el formato de instrucción indicado?


* Se pueden agregar 10 instrucciones nuevas, considerando que cada instrucción tiene su propio código de operación y hay 32 disponibles. Ya se usaron el fetch (00000) y 21 instrucciones más (00001 a 01000, 10000 a 11011, 11111).


### Mirando los módulos indicados de hardware:


#### PC (Contador de Programa): ¿Qué función cumple la señal inc?


* La señal "inc" es un bit de control que permite habilitar el incremento del valor cargado en el módulo counter. Si esta señal se encuentra en 1 cuando suba el clock, el valor almacenado en el counter se va a sumar en 1.


#### ALU (Unidad Aritmético Lógica): ¿Qué función cumple la señal opW?


* La señal opW sirve para indicar si la operación tiene que modificar los flags o no. Si este bit se encuentra en 1, habilita el "write enable" de los flip-flops de los flags C, Z y N, y despues c / u tendrá el bit en 0 o 1 según corresponda.


#### microOrgaSmall (DataPath): ¿Para qué sirve la señal DE_enOutImm? ¿Qué parte del circuito indica que registro se va a leer y escribir?


* La señal DE_enOutImm sirve para habilitar la entrada al bus de un valor inmediato. Si se manda una señal en 1 desde la UC, deja pasar los bits que vienen desde la señal valueM del modulo Decode. Esta señal representa la dirección de memoria desde la cual se quiere leer o escribir un dato.

Hay 4 señales que manejan la entrada y salida de datos desde los registros, y que se manejan desde la unidad de control:
* RB_enIn habilita el ingreso de datos a un registro.
* RB_selectIndexIn indica si se elige el número de registro a escribir desde el valor proveniente de la señal X o Y. Si este bit vale 0, se toma el valor de X, y si vale 1 se toma el valor de Y.
* RB_enOut habilita la salida de datos desde un registro.
* RB_selectIndexOut indica si se elige el número de registro a leer desde el valor proveniente de la señal X o Y. Si este bit vale 0, se toma el valor de X, y si vale 1 se toma el valor de Y.


#### ControlUnit (Unidad de control): ¿Cómo se resuelven los saltos condicionales? Describir el mecanismo.


* Se carga la microinstrucción actual en el microPC. Al mismo tiempo ya se calculan las microinstrucciones actual + 1 y actual + 2 y se quedan esperando en el multiplexor de arriba. A su vez, se manda la señal de la microinstrucción actual al multiplexor de abajo.
* Se manda el bit 1 a la señal jc_microOp, jz_microOp o jn_microOp, según corresponda. Estas señales se AND-ifican con los bits de Flags, y si el flag correspondiente tiene un bit 1, entonces el AND devuelve 1, y si alguno de los tres ANDs de flags devuelve 1, el OR de flags devuelve 1, el cual va al multiplexor de arriba.
* Se habilita el flag load_microOp para que se pueda cargar una nueva microinstrucción, que dependiendo del bit de flag será actual + 1 o actual + 2.
* Las señales jc_microOp, jz_microOp y jn_microOp se mandan a un OR más abajo que se prende en 1 si se pidió verificar algun flag. Este bit se manda como señal de control al multiplexor de abajo.
* En el multiplexor de arriba, cuando recibimos las dos señales del microPC, si el bit de control recibido desde el OR de flags vale 1 (es decir, uno de los tres flags está activado), se deja pasar la señal que viene desde el sumador con constante 2, es decir, se suma 2 a la microinstrucción actual y esta nueva señal (actual + 2 -> cargar inmediato en memoria) se manda al multiplexor de abajo. Si la señal de control vale 0, se deja pasar el actual + 1 (microinstrucción de reset del microPC).
* Desde el multiplexor de abajo se manda la nueva microinstrucción al microPC si la "señal de control de verificar flags o no" vale 1, y se manda 000 si la señal de control vale 0.



## 2. Ensamblar y correr


### Antes de correr el programa, identificar el comportamiento esperado.


* El comportamiento esperado es que se produzca dos veces la instrucción ADD, debido a que la primera suma dará carry. La condición del salto condicional en este caso se cumplirá. Después de eso, en la segunda iteración se hará la suma nuevamente, pero en este caso no dará carry, por lo que se continuará con la ejecución del programa.
    * <b>JMP seguir</b> salta hacia la etiqueta seguir (o sea, básicamente hace que el flujo del programa se mueva a la próxima dirección).
    * <b>SET R0, 0xFF</b> coloca el valor inmediato 0xFF en el registro R0.
    * <b>SET R1, 0x11</b> coloca el valor inmediato 0x11 en el registro R1.
    * <b>ADD R0, R1</b> Suma los registros R0 (0xFF) y R1 (0x11), el resultado se almacena en el registro R0. La suma resultante es 0x10 con un carry de 1.
    * Como se produjo carry en la instrucción de ADD, entonces el JC va a ejecutar el salto correspondiente, lo que va a resultar que volvamos a la etiqueta "siguiente" y hagamos la suma nuevamente.
    * <b>ADD R0, R1</b> suma los registros R0 (que ahora contiene el valor 0x10) y R1 (0x11), el resultado se almacena en el registro R0. La suma resultante es 0x21 con un carry de 0.
    * Como no se produjo carry en la instrucción de ADD, entonces el JC no va a ejecutar el salto condicional, lo que implica que nos movamos a la siguiente instrucción.
    * <b>JMP halt</b> es un ciclo infinito, esto se repite durante el resto de la ejecución del programa.
    * Finalmente entonces, durante todo el resto del programa el registro R0 tendrá el valor almacenado 0x21, el registro R1 va a seguir teniendo el mismo valor inicial 0x11.


### ¿Qué lugar ocupará cada instrucción en la memoria? Detallar por qué valor se reemplazarán las etiquetas.


* La instrucción <b>JMP seguir</b> ocupará los bytes 00 y 01.
* La instrucción <b>SET R0, 0xFF</b> ocupará los bytes 02 y 03.
* La instrucción <b>SET R1, 0x11</b> ocupará los bytes 04 y 05.
* La instrucción <b>ADD R0, R1</b> ocupará los bytes 06 y 07.
* La instrucción <b>JC siguiente</b> ocupará los bytes 08 y 09.
* La instrucción <b>JMP halt</b> ocupará los bytes 0A y 0B.
* La etiqueta <b>seguir</b> se va a reemplazar por la dirección de memoria 02 en la cual se encuentra el valor F8.
* La etiqueta <b>siguiente</b> se va a reemplazar por la dirección de memoria 06 en la cual se encuentra el valor 08.
* La etiqueta <b>halt</b> se va a reemplazar por la dirección de memoria 0A en la cual se encuentra el valor A0.


### Ejecutar y controlar ¿cuántos ciclos de clock son necesarios para que este código llegue a la instrucción JMP halt?


* Para <b>JMP seguir</b> se utilizan 6 clocks.
* Para <b>SET R0, 0xFF</b> se utilizan 6 clocks.
* Para <b>SET R1, 0x11</b> se utilizan 6 clocks.
* Para <b>ADD R0, R1</b> se utilizan 9 clocks.
* Para <b>JC siguiente</b> (primera iteración) se utilizan 7 clocks.
* Para <b>ADD R0, R1</b> se utilizan 9 clocks.
* Para <b>JC siguiente</b> (segunda iteración) se utilizan 6 clocks.
* Para el último fetch (el que trae la instrucción <b>JMP halt</b>) se utilizan 5 clocks.
    * TOTAL: 54 clocks.


### ¿Cuántas microinstrucciones son necesarias para realizar el ADD? ¿Cuántas para el salto?


Para el ADD Se necesitan 10 microinstrucciones:
* 5 para el FETCH + DECODE.
* 5 para el EXECUTE.

PARA EL JMP se necesitan 7 microinstrucciones:
* 5 para el FETCH + DECODE.
* 2 para el EXECUTE.

Para el JC Se pueden necesitar 7 u 8 microinstrucciones dependiendo si se cumplió o no la condición de carry:
* 5 para el FETCH + DECODE.
* 2 para el EXECUTE (si no hubo carry).
* 3 para el EXECUTE (si hubo carry).



## 3. Ampliando la máquina


### Sin agregar circuitos nuevos, agregar la instrucción SIG, que dado un registro aumenta su valor en 1. Esta operación no modifica los flags. Utilizar como código de operación el 0x09.
* En este caso, se generó un archivo testSIG.asm el cual prueba la funcionalidad pedida.
* Inicialmente, se carga en el registro R0 el valor 0xFA.
* Luego se hacen 6 operaciones SIG sucesivas, pasando por los valores 0xFB, 0xFC, 0xFD, 0xFE, 0xFF y 0x00. Notar que, en ningún caso anterior se encenderá ninguna flag de la ALU.


### Implementar un circuito que dados dos números $A_{7-0}$ y $B_{7-0}$ los combine de forma tal que el resultado sea $B_{1} A_{6} B_{3} A_{4} B_{5} A_{2} B_{7} A_{0}$, siendo el MSB $B_{1}$. Agregar la instrucción `MIX` que aplique dicha operación entre dos registros, asignándole un código de operación a elección.
* En este caso, se generó un archivo testMIX.asm el cual prueba la funcionalidad pedida.
* Inicialmente, se carga en el registro R0 el valor 0x55 y en el registro R1 el valor 0xAA.
    * 0x55 en binario = 0101 0101 = A.
    * 0xAA en binario = 1010 1010 = B.
* Luego se hace la operación MIX, los bits seleccionados son:
    * $B_{1} = 1, A_{6} = 1, B_{3} = 1, A_{4} = 1, B_{5} = 1, A_{2} = 1, B_{7} = 1, A_{0}$ = 1. Por lo tanto el resultado es 0xFF (en binario 1111 1111).
* Para esta instrucción, se agregó una nueva operación en la ALU también llamada MIX. Además, se agrego el circuito MIX_COMP el cual recibe los valores de A y B y realiza la operación manipulando los bits de cada número por separado según corresponda.


## Opcionales


### Sin agregar circuitos nuevos, agregar la instrucción NEG que obtenga el inverso aditivo de un número sin modificar los flags. Nota: el inverso aditivo de un número se puede obtener como xor(XX, 0xFF) + 0x01. Utilizar como código de operación el 0x0A.


* En este caso, se generó un archivo testNEG.asm el cual prueba la funcionalidad pedida.
* Inicialmente, se carga en el registro R0 el valor 0x01.
* Luego se hace la operación NEG la cual realiza dos operaciones:
    * 0x01 (R0) XOR 0xFF = 0xFE.
    * 0xFE + 0x01 = 0xFF (inverso aditivo de 0x01).


### Modificar las instrucciones JC, JZ, JN y JMP para que tomen como parámetro un registro.


* En este caso, se generaron cuatro archivos testJCR.asm, testJZR.asm, testJNR.asm, testJMPR.asm los cuales prueban la funcionalidad pedida.
    * JCR
        * Inicialmente se carga en el registro R0 el valor de show (0x0A). En el registro R1 se carga el valor 0xFF. En el registro R2 se carga el valor 0x01. Luego se salta a testjump.
        * En testjump, se realiza la suma 0xFF + 0x01 que arroja como resultado 0x00 con un carry de 1. Debido a este carry, en JCR se cumple la condición para el salto condicional, por lo que saltaremos a 0x0A (show).
        * En show, cargamos en el registro R7 el valor 0x42 para mostrar que llegamos a dicha instrucción, luego saltamos a halt.
        * En halt tendremos un ciclo infinito, esto se repite durante el resto de la ejecución del programa.
    * JZR
        * Inicialmente se carga en el registro R0 el valor de show (0x0A). En el registro R1 se carga el valor 0xFF. En el registro R2 se carga el valor 0x01. Luego se salta a testjump.
        * En testjump, se realiza la suma 0xFF + 0x01 que arroja como resultado 0x00, el cual enciende el flag de cero. Debido a que el número es cero, en JZR se cumple la condición para el salto condicional, por lo que saltaremos a 0x0A (show).
        * En show, cargamos en el registro R7 el valor 0x42 para mostrar que llegamos a dicha instrucción, luego saltamos a halt.
        * En halt tendremos un ciclo infinito, esto se repite durante el resto de la ejecución del programa.
    * JNR
        * Inicialmente se carga en el registro R0 el valor de show (0x0A). En el registro R1 se carga el valor 0xFE. En el registro R2 se carga el valor 0x01. Luego se salta a testjump.
        * En testjump, se realiza la suma 0xFE + 0x01 que arroja como resultado 0xFF, el cual enciende el flag de negativo. Debido a que el número es negativo, en JNR se cumple la condición para el salto condicional, por lo que saltaremos a 0x0A (show).
        * En show, cargamos en el registro R7 el valor 0x42 para mostrar que llegamos a dicha instrucción, luego saltamos a halt.
        * En halt tendremos un ciclo infinito, esto se repite durante el resto de la ejecución del programa.
    * JMPR
        * Inicialmente se carga en el registro R0 el valor de show (0x02).
        * En testjump saltaremos a 0x02 (show).
        * En show, cargamos en el registro R7 el valor 0x42 para mostrar que llegamos a dicha instrucción, luego saltamos a halt.
        * En halt tendremos un ciclo infinito, esto se repite durante el resto de la ejecución del programa.


### Agregar instrucciones que permitan leer y escribir los flags. Describir las modificaciones realizadas sobre el circuito.


* En este caso, se generaron dos archivos testREADFL.asm, testSETFL.asm los cuales prueban la funcionalidad pedida.
    * READFL
        * Inicialmente se carga en el registro R0 el valor 0xFF. En el registro R1 se carga el valor 0x01.
        * Luego, se suman los valores de R0 con R1, el resultado es 0x00, los flags de carry y cero se encenderán.
        * La instrucción READFL va a escribir el valor 0x03 (00000011) en el registro R2 (el por qué se escribe este valor se explica más detalladamente en la sección de ACLARACIONES más abajo).
        * En halt tendremos un ciclo infinito, esto se repite durante el resto de la ejecución del programa.
    * SETFL
        * Inicialmente se carga en el registro R0 el valor 0x07 (000000111). En el registro R1 se carga el valor 0x05 (000000101). En el registro R2 se carga el valor 0x08 (00001000). En el registro R3 se carga el valor 0x09 (00001001).
        * Tenemos 4 instrucciones SETFL consecutivas, la primera va a hacer que se enciendan los 3 flags en simultáneo.
        * La segunda instrucción SETFL va a hacer que se enciendan los flags N y C.
        * La tercera instrucción SETFL va a hacer que no se encienda ningún flag.
        * La cuarta instrucción SETFL va a hacer que se encienda el flag de C.
        * (El por qué se encienden esos flags se explica más detalladamente en la sección de ACLARACIONES más abajo).
        * En halt tendremos un ciclo infinito, esto se repite durante el resto de la ejecución del programa.
    * ACLARACIONES
        * En una tira de 8 bits, los flags se representan de la siguiente forma: BBBBB<b>UVW</b>. Los bits representados con la letra B se ignorarán. El bit representado con la letra U se corresponde al flag N. El bit representado con la letra V se corresponde al flag Z. El bit representado con la letra W se corresponde al flag C.
        * Ejemplo 1: 00000<b>110</b>, se encienden los flags N y Z.
        * Ejemplo 2: 11110<b>000</b> no se enciende ningún flag.
        * Ejemplo 3: 00100<b>010</b>, se enciende el flag Z.
        * Ejemplo 4: 00000<b>001</b>, se enciende el flag C.
    * Modificaciones realizadas sobre el circuito
        * En la ControlUnit se agregaron dos pines nuevos: FL_enOut y FL_enIn.
        * En la ALU se agregó un circuito READFL_COMP el cual recibe una tira de 3 bits (los flags de la ALU) y los convierte al formato de 8 bits, rellenando con 0 las primeras 5 posiciones del byte. Se creó una nueva operación en la ALU denominada READFL.
        * En la ALU se agregó otro circuito el cual se utiliza para escribir los flags en base a un registro. Inicialmente, se obtiene el valor de A y se introduce en 8 flip-flops D (otro registro), con su correspondiente enableIn y enableOut. El enableOut del registro, a su vez se usará en los multiplexors detallados en el siguiente item.
        * Por cada bit de flag (C, Z y N) tenemos un multiplexor. Por cada uno de ellos, en caso de que el enableOut para escribir los flags manualmente esté en 0, se dejará pasar el flag normalmente. En caso de que el enableOut sea 1, se dejará pasar el flag que queremos escribir en su lugar.
        * Por último, en microOrgaSmall se conectaron FL_enOut y FL_enIn en la ControlUnit y en la ALU según corresponda (debido a un error de visualización en Logisim, las conexiones se ven un poco extrañas).


## COMENTARIOS


Como se ha ampliado el OrgaSmall, el nuevo set de instrucciones es:

| CodOp     | Inst. |
|-----------|-------|
| 00000     | fetch |
| 00001     | ADD   |
| 00010     | ADC   |
| 00011     | SUB   |
| 00100     | AND   |
| 00101     | OR    |
| 00110     | XOR   |
| 00111     | CMP   |
| 01000     | MOV   |
| 01001     | SIG   |
| 01010     | NEG   |
| 01011     | MIX   |
| 01100     | JCR   |
| 01101     | JZR   |
| 01110     | JNR   |
| 01111     | JMPR  |
| 10000     | STR   |
| 10001     | LOAD  |
| 10010     | STR*  |
| 10011     | LOAD* |
| 10100     | JMP   |
| 10101     | JC    |
| 10110     | JZ    |
| 10111     | JN    |
| 11000     | INC   |
| 11001     | DEC   |
| 11010     | SHR   |
| 11011     | SHL   |
| 11100     | READFL|
| 11101     | SETFL |
| 11110     | -     |
| 11111     | SET   |