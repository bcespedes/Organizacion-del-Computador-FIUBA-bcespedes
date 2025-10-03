# Respuesta del item 3.3 (ALU de 4 bits)

Es importante notar que en la ALU que construimos durante este taller se utiliza la representación de números conocida como "complemento a 2". Es por ello que para obtener números negativos se deben realizar dos operaciones **EN EL ORDEN QUE SE INDICA:** primero un NOT bit a bit, y luego a ese resultado sumarle 1.

Esto se puede ver mejor con un ejemplo:

 - Supongamos que tenemos el número de 4 bits **0001** (1 en binario).

## Primer paso: NOT bit a bit

 - Al realizar el NOT sobre el número anteriormente indicado, el resultado es: **1110**

## Segundo paso: Sumar 1 al resultado

 - Al sumarle 1 al número anterior, el resultado es: **1111** (este número representa al -1 en binario complemento a dos)

## Observaciones

Observaciones importantes sobre esta forma de representar números binarios:

 - El rango de números representables es asimétrico, es decir, siempre podremos representar 1 número negativo más que un positivo. En el caso de 4 bits podremos representar del número 7 (**0111**) al -8 (**1000**)
 - El número más a la izquierda de una tira de bits, también llamado bit más significativo, o por su sigla en inglés **MSB** es el que va a indicar el signo del número, si el mismo es 1, el número es negativo, sino, positivo (o 0 en el caso de que todos los bits sean 0).
