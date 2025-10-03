#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <assert.h>
#include <math.h>

#include "lib.h"



void freeCards(card_t* card1, card_t* card2, card_t* card3, card_t* card4, card_t* card5) {

    cardDelete(card1);
    cardDelete(card2);
    cardDelete(card3);
    cardDelete(card4);
    cardDelete(card5);
}


void caseArray(array_t* deck) {

    int32_t num1 = 1;
    int32_t num2 = 2;
    int32_t num3 = 3;
    int32_t num4 = 4;
    int32_t num5 = 5;

    card_t* card1 = cardNew("espada", &num1);
    card_t* card2 = cardNew("basto", &num2);
    card_t* card3 = cardNew("copa", &num3);
    card_t* card4 = cardNew("oro", &num4);
    card_t* card5 = cardNew("espada", &num5);

    // Creamos un mazo con 5 cartas sobre un arreglo.
    arrayAddLast(deck, card1);
    arrayAddLast(deck, card2);
    arrayAddLast(deck, card3);
    arrayAddLast(deck, card4);
    arrayAddLast(deck, card5);

    // Se libera la memoria de las cartas, ya que al agregarlas al array se crea una copia de las mismas (ya no las necesitamos).
    freeCards(card1, card2, card3, card4, card5);

    // Imprimimos el mazo.
    printf("\n\n\n\tMazo original (ARRAY):\n");
    arrayPrint(deck, stdout);

    // Apilamos la carta 1 sobre la carta 2.
    cardAddStacked(deck -> data[0], deck -> data[1]);

    // Imprimimos nuevamente el mazo.
    printf("\n\n\n\tMazo después de apilar (ARRAY):\n");
    arrayPrint(deck, stdout);
    printf("\n\n\n\n");

    // Borramos el mazo.
    arrayDelete(deck);
}


void caseList(list_t* deck) {

    int32_t num1 = 1;
    int32_t num2 = 2;
    int32_t num3 = 3;
    int32_t num4 = 4;
    int32_t num5 = 5;

    card_t* card1 = cardNew("espada", &num1);
    card_t* card2 = cardNew("basto", &num2);
    card_t* card3 = cardNew("copa", &num3);
    card_t* card4 = cardNew("oro", &num4);
    card_t* card5 = cardNew("espada", &num5);

    // Creamos un mazo con 5 cartas sobre una lista.
    listAddLast(deck, card1);
    listAddLast(deck, card2);
    listAddLast(deck, card3);
    listAddLast(deck, card4);
    listAddLast(deck, card5);

    // Se libera la memoria de las cartas, ya que al agregarlas a la lista se crea una copia de las mismas (ya no las necesitamos).
    freeCards(card1, card2, card3, card4, card5);

    // Imprimimos el mazo.
    printf("\n\n\tMazo original (LISTA):\n");
    listPrint(deck, stdout);

    // Obtenemos las cartas 1 y 2 de la lista.
    card_t* card1List = listGet(deck, 0);
    card_t* card2List = listGet(deck, 1);
    // Apilamos la carta 1 sobre la carta 2.
    cardAddStacked(card1List, card2List);

    // Imprimimos nuevamente el mazo.
    printf("\n\n\n\tMazo después de apilar (LISTA):\n");
    listPrint(deck, stdout);
    printf("\n\n\n\n");

    // Borramos el mazo.
    listDelete(deck);
}


int main() {

    array_t* arrayDeck = arrayNew(TypeCard, 5);
    list_t* listDeck = listNew(TypeCard);

    caseArray(arrayDeck);
    caseList(listDeck);

    return 0;
}