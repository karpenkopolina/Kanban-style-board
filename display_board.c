#include "display_board.h"
#include "main.h"
void display_board(BoardPtr BoardHead)
{
    BoardPtr currentHead = BoardHead;
    if (currentHead == NULL){
        printf("Board is empty\n");
        return;
    }
    //while there are any boards - print their name and items
    while (currentHead != NULL)
    {
        printf("%s:\n", currentHead ->name);
        ItemsPtr currentItem = currentHead->HeadItem;
        while (currentItem != NULL)
        {
            printf("- %s\n", currentItem ->name);
            currentItem = currentItem->nextItem; //walk to next item
        }
        currentHead = currentHead ->nextBoard; //walk to next board
        printf("\n\n");
    }
}