#include "lib.h"

funcCmp_t *getCompareFunction(type_t t)
{
    switch (t)
    {
    case TypeInt:
        return (funcCmp_t *)&intCmp;
        break;
    case TypeString:
        return (funcCmp_t *)&strCmp;
        break;
    case TypeCard:
        return (funcCmp_t *)&cardCmp;
        break;
    default:
        break;
    }
    return 0;
}
funcClone_t *getCloneFunction(type_t t)
{
    switch (t)
    {
    case TypeInt:
        return (funcClone_t *)&intClone;
        break;
    case TypeString:
        return (funcClone_t *)&strClone;
        break;
    case TypeCard:
        return (funcClone_t *)&cardClone;
        break;
    default:
        break;
    }
    return 0;
}
funcDelete_t *getDeleteFunction(type_t t)
{
    switch (t)
    {
    case TypeInt:
        return (funcDelete_t *)&intDelete;
        break;
    case TypeString:
        return (funcDelete_t *)&strDelete;
        break;
    case TypeCard:
        return (funcDelete_t *)&cardDelete;
        break;
    default:
        break;
    }
    return 0;
}
funcPrint_t *getPrintFunction(type_t t)
{
    switch (t)
    {
    case TypeInt:
        return (funcPrint_t *)&intPrint;
        break;
    case TypeString:
        return (funcPrint_t *)&strPrint;
        break;
    case TypeCard:
        return (funcPrint_t *)&cardPrint;
        break;
    default:
        break;
    }
    return 0;
}



/** Int **/

int32_t intCmp(int32_t *a, int32_t *b) {

    if (*a == *b)
        return 0;

    else if (*a < *b)
        return 1;

    else
        return -1;
}


void intDelete(int32_t *a) {

    free(a);
}


void intPrint(int32_t *a, FILE *pFile) {

    fprintf(pFile, "%d", *a);
}


int32_t *intClone(int32_t *a) {

    int32_t* clon = (int32_t*) malloc(sizeof(int32_t));

    *clon = *a;

    return clon;
}



/** Lista **/


// CUSTOM
listElem_t *listGetNode(list_t *l, uint8_t i) {

    if (i == 0)
        return l -> first;

    listElem_t *actual = l -> first;
    uint8_t index = 0;

    while (index < i) {
        actual = actual -> next;
        index++;
    }

    return actual;
}


list_t *listNew(type_t t) {

    list_t* lista = (list_t*) malloc(sizeof(list_t));

    lista -> type = t;
    lista -> size = 0;
    lista -> first = NULL;
    lista -> last = NULL;

    return lista;
}


uint8_t listGetSize(list_t *l) {

    return l -> size;
}


void *listGet(list_t *l, uint8_t i) {

    if (l -> size == 0 || i > l -> size -1)
        return NULL;

    return listGetNode(l, i) -> data;
}


void listAddFirst(list_t *l, void *data) {

    listElem_t *node = malloc(sizeof(listElem_t));
    node -> data = getCloneFunction(l -> type)(data);
    node -> prev = NULL;

    if (l -> size == 0) {
        node -> next = NULL;
    }
    else {
        node -> next = l -> first;
        l -> first -> prev = node;
    }

    l -> first = node;
    if (l -> size == 0) {
        l -> last = node;
    }

    l -> size++;
}


void listAddLast(list_t *l, void *data) {

    listElem_t *node = (listElem_t*)malloc(sizeof(listElem_t));
    node -> data = getCloneFunction(l -> type)(data);
    node -> next = NULL;

    if (l -> size == 0) {
        node -> prev = NULL;
        l -> first = node;
        l -> last = node;
    }

    else { 
        node->prev = l -> last;
        l -> last -> next = node;
        l -> last = node;
    }

    l -> size++;
}


list_t* listClone(list_t* l) {

    list_t* clonList = listNew(l -> type); 
    listElem_t* currentElem = l -> first;
    while (currentElem != NULL) {
        listAddLast(clonList, currentElem -> data);
        currentElem = currentElem -> next;
    }

    return clonList;
}


void *listRemove(list_t *l, uint8_t i) {

    if (l -> size == 0 || i > l -> size - 1)
        return NULL;

    listElem_t *node = listGetNode(l, i);
    void *removed_data = node -> data;

    if (l -> size == 1) {
        l -> first = NULL;
        l -> last = NULL;
    }

    // Remove first
    else if (i == 0) {
        listElem_t *new_first = node -> next;
        l -> first = new_first;
        new_first -> prev = NULL;

    }
    // Remove last
    else if (i == l -> size - 1) {
        listElem_t *new_last = node -> prev;
        new_last -> next = NULL;
        l -> last = new_last;

    }
    // Remove middle
    else {
        node -> prev->next = node -> next;
        node -> next -> prev = node -> prev;
    }

    free(node);
    l -> size--;

    return removed_data;
}


void listSwap(list_t *l, uint8_t i, uint8_t j) {

    if (l -> size < 2 || i == j || i > l -> size - 1 || j > l -> size - 1)
        return;

    listElem_t *elem_i = listGetNode(l, i);
    listElem_t *elem_j = listGetNode(l, j);
    void* aux = elem_i -> data;

    elem_i -> data = elem_j -> data;
    elem_j -> data = aux;
}


void listDelete(list_t *l) {

    funcDelete_t* deleteFunc = getDeleteFunction(l->type);

    listElem_t* current = l -> first;
    while (current) {
        listElem_t* next = current -> next;
        deleteFunc(current -> data);
        free(current);
        current = next;
    }

    free(l);
}


void listPrint(list_t *l, FILE *pFile) {

    fprintf(pFile, "[");

    listElem_t *current = l -> first;
    while (current != NULL) {
        getPrintFunction(l -> type)(current -> data, pFile);

        if (current -> next != NULL)
            fprintf(pFile, ",");

        current = current -> next;
    }

    fprintf(pFile, "]");
}



/** Game **/

game_t *gameNew(void *cardDeck, funcGet_t *funcGet, funcRemove_t *funcRemove, funcSize_t *funcSize, funcPrint_t *funcPrint, funcDelete_t *funcDelete)
{
    game_t *game = (game_t *)malloc(sizeof(game_t));
    game->cardDeck = cardDeck;
    game->funcGet = funcGet;
    game->funcRemove = funcRemove;
    game->funcSize = funcSize;
    game->funcPrint = funcPrint;
    game->funcDelete = funcDelete;
    return game;
}
int gamePlayStep(game_t *g)
{
    int applied = 0;
    uint8_t i = 0;
    while (applied == 0 && i + 2 < g->funcSize(g->cardDeck))
    {
        card_t *a = g->funcGet(g->cardDeck, i);
        card_t *b = g->funcGet(g->cardDeck, i + 1);
        card_t *c = g->funcGet(g->cardDeck, i + 2);
        if (strCmp(cardGetSuit(a), cardGetSuit(c)) == 0 || intCmp(cardGetNumber(a), cardGetNumber(c)) == 0)
        {
            card_t *removed = g->funcRemove(g->cardDeck, i);
            cardAddStacked(b, removed);
            cardDelete(removed);
            applied = 1;
        }
        i++;
    }
    return applied;
}
uint8_t gameGetCardDeckSize(game_t *g)
{
    return g->funcSize(g->cardDeck);
}
void gameDelete(game_t *g)
{
    g->funcDelete(g->cardDeck);
    free(g);
}
void gamePrint(game_t *g, FILE *pFile)
{
    g->funcPrint(g->cardDeck, pFile);
}
