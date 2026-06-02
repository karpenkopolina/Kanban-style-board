
#ifndef UNTITLED_MAIN_H
#define UNTITLED_MAIN_H
#include <stdbool.h>
#include <stdio.h>
#define MAX_LEN 100
//struct for item
typedef struct items
{
    char name[MAX_LEN]; //name of an item
    struct kanban_board *dependent_board; //pointer to a board which item belongs to
    struct items *nextItem; //pointer to a next item
}ItemForBoard;
//struct for board
typedef struct kanban_board
{
    char name[MAX_LEN]; //name of a board
    struct items *HeadItem; // pointer to a first item in a board
    struct kanban_board *nextBoard; //pointer to the next board
}KanbanBoard;

//define Pointers to boards
typedef KanbanBoard *BoardPtr;
typedef ItemForBoard *ItemsPtr;

//initialize head and current board to NULL
extern BoardPtr BoardHead;
extern BoardPtr CurrentBoard;

void default_board(void);

#endif //UNTITLED_MAIN_H