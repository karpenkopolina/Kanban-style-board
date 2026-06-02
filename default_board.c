#include "display_board.h"
#include "main.h"

void default_board(void) {
    insertBoard(&BoardHead, &CurrentBoard, "Monday");
    insertItem(&CurrentBoard, "Squats");
    insertItem(&CurrentBoard, "Lunges");
    insertItem(&CurrentBoard, "Deadlift");
    insertBoard(&BoardHead, &CurrentBoard, "Wednesday");
    insertItem(&CurrentBoard, "Pull-ups");
    insertItem(&CurrentBoard, "Push-ups");
    insertItem(&CurrentBoard, "Sit-ups");
    insertBoard(&BoardHead, &CurrentBoard, "Friday");
    insertItem(&CurrentBoard, "Running");
    insertItem(&CurrentBoard, "Plank");
    insertItem(&CurrentBoard, "Cycling");
}
//function for inserting Board
void insertBoard (BoardPtr *Head, BoardPtr *CurrentBoard, char data[]){
    BoardPtr newBoard = malloc(sizeof(KanbanBoard)); //create board

    if (newBoard != NULL){ //is space available?
        strcpy(newBoard->name, data); //store data
        newBoard -> nextBoard = NULL; //newBoard doesn't have next board

        BoardPtr currentBoard = *Head;
        BoardPtr previousBoard = NULL;

        //loop to find the last added board
        while (currentBoard != NULL){
            previousBoard = currentBoard; //walk to...
            currentBoard = currentBoard ->nextBoard; //...next board
        }

        //insert new board at beginning
        if (previousBoard == NULL){
            newBoard ->nextBoard = *Head;
            *Head = newBoard;
            *CurrentBoard = newBoard;
            (*CurrentBoard) -> HeadItem = NULL; //initialise ItemPtr to NULL for every new board
        }
        else{
            previousBoard->nextBoard = newBoard;
            *CurrentBoard = newBoard;
            (*CurrentBoard) -> HeadItem = NULL; //initialise ItemPtr to NULL for every new board
        }
    }
    else{
        printf("%s is not inserted. No memory available\n\n", data);
    }
}
//function for inserting item
void insertItem(BoardPtr *CurrentBoard , char data[]){
    ItemsPtr newItem = malloc(sizeof(ItemForBoard)); //create item
    if (newItem != NULL){ //is space available?
        strcpy(newItem->name, data); //store data
        newItem->dependent_board = *CurrentBoard; //item is dependent on current board
        newItem -> nextItem = NULL; //newItem doesn't have next Item

        ItemsPtr currentItem = (*CurrentBoard)->HeadItem;
        ItemsPtr previousItem = NULL;

        //loop to find the last added item
        while (currentItem != NULL){
            previousItem = currentItem; //walt to...
            currentItem = currentItem ->nextItem; //...next item
        }

        //insert new item at the beginning
        if (previousItem == NULL){
            (*CurrentBoard) ->HeadItem = newItem; //HeadItem is newItem now
            newItem ->nextItem = currentItem;
        }
        else{
            previousItem->nextItem = newItem;
        }
    }
    else{
        printf("%s is not inserted.No memory available\n\n", data);
    }
}