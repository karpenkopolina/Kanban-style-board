#include "helpers.h"
//helper to check if item is empty
bool is_empty_item(ItemsPtr HeadItem) {
    return HeadItem == NULL;
}

//helper to check if board is empty
bool is_empty_board(BoardPtr Head) {
    return Head == NULL;
}
//function to find board
BoardPtr found_board(BoardPtr Head, char name[]) {
    BoardPtr currentBoard = Head; //initialize current board to the first board

    while (currentBoard != NULL){ //while we have items
        if (strcmp(currentBoard ->name, name) == 0){ //compare names
           return currentBoard; //if found return that board
        }
        currentBoard = currentBoard -> nextBoard; //walk to the next board
    }
    return NULL;
}
//function to find the item
ItemsPtr found_item(ItemsPtr HeadItem, char name[]){
    ItemsPtr currentItem = HeadItem; //initialize current Item to the first Item
    while (currentItem != NULL){ //while we have items
        if (strcmp( currentItem ->name, name) == 0){ //compare names
            return  currentItem; //if found return that item
        }
         currentItem = currentItem -> nextItem; //walk to the next item
    }
    return NULL;
}
//function to free the board
void free_boards(BoardPtr *Head) {
    BoardPtr currentBoard = *Head;

    while (currentBoard != NULL) {
        // free all items inside board
        ItemsPtr currentItem = currentBoard->HeadItem;
        while (currentItem != NULL) {
            ItemsPtr tempItem = currentItem;
            currentItem = currentItem->nextItem;
            free(tempItem);
        }
        // free the board
        BoardPtr tempBoard = currentBoard;
        currentBoard = currentBoard->nextBoard;
        free(tempBoard);
    }
    *Head = NULL;
}
void print_ascii(void){
    printf("...................................................\n");
    printf("...................................................\n");
    printf("...................................................\n");
    printf("...................................................\n");
    printf("...................................................\n");
    printf("...................................................\n");
    printf("........................=@*..@@=@@.................\n");
    printf("....................@===#@@=@======@@@@@...........\n");
    printf("................@===@===+@@@=@#=-@=@*-@===@@.......\n");
    printf("............@===@===========@@===@==@@=====+==@=...\n");
    printf("........@@@====@@==@==@===@@@=@==@=@+.@===@====....\n");
    printf("........@@@=@==@======@@@@=======@....@@::@==@.....\n");
    printf("......@@===@==@==@===@===@=======@@................\n");
    printf("..-===@==============@@@@===@=====@==@....@........\n");
    printf(".....@@@@@=======@==@===@===@=@==@@@====@@.........\n");
    printf("......===@==@===@===@==@=====@=@.....===@..........\n");
    printf("........:===@===@@@@=====@=@=@@.......@............\n");
    printf(".........*%%@===@===@===@@@==.......................\n");
    printf("...........@===@==*@======.@.......@.%%...@=........\n");
    printf("...............====@=====....:...%%@.....@.%%.@@.....\n");
    printf("...............===@====.@......@..@..@..@.%%..@@....\n");
    printf("..................===@@............................\n");
    printf("..................@#....................@....@.....\n");
    printf("...................@...............................\n");
    printf("..................................-.+.#%%...........\n");
    printf("...................................................\n");
    printf("...................................................\n");
    printf("...................................................\n");
}