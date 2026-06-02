#include "main.h"
#include <stdio.h>
#include <string.h>
#include "save_board.h"

void saveBoardToFile() {
    char name[30];
    printf("Enter filename:\n");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    // This open a text file called name in "w" mode
    FILE *file = fopen(name, "w");

    if (file == NULL) {
        printf("Error: Could not open file for saving.\n");
        return;
    }

    // Start at the very first board
    BoardPtr currentBoard = BoardHead;

    // Keep looping as long as the current board actually exists
    while (currentBoard != NULL) {

        // Write the Board Name to the file
        fprintf(file, "B:%s\n", currentBoard->name);

        // Reset back to the first item, and write the item names to the file
        ItemsPtr currentItem = currentBoard->HeadItem;
        while (currentItem != NULL) {
            fprintf(file, "I:%s\n", currentItem->name);
            currentItem = currentItem->nextItem; // Move to the next item
        }

        //  Move to the next board in the linked list
        currentBoard = currentBoard->nextBoard;
    }

    fclose(file);
    printf("Success! Board saved to %s\n", name);
}