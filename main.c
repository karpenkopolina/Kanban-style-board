#include <stdio.h>
#include "display_board.h"
#include "main.h"
#include "helpers.h"
#include "edit_board.h"
#include "edit_list.h"
#include "save_board.h"
#include "load_from_file.h"

BoardPtr BoardHead = NULL;
BoardPtr CurrentBoard = NULL;

int main(void){
    default_board();
    int choice;
    while (1){
    //display menu
    printf("Menu:\n"
           "1.Display Board\n"
           "2.Load board from a file\n"
           "3.Edit list\n"
           "4.Edit board\n"
           "5.Save board to a file\n"
           "6.Quit\n");
        printf("Enter your choice (1-6)\n");
        while (scanf("%d", &choice) != 1 || choice < 1 || choice > 6){
            printf("Invalid input. Please try again\n");
        }
        while (getchar() != '\n');
        //call functions
        switch (choice)
        {
        case 1:
            display_board(BoardHead);
            break;
        case 2:
            load_from_file();
            break;
        case 3:
            if (!is_empty_board(BoardHead)){
                edit_list(&BoardHead);
            }
            else{
                printf("Board is empty.\n");
            }
            break;
        case 4:
            edit_board(&BoardHead);
            break;
        case 5:
            saveBoardToFile();
            break;
        case 6:
            print_ascii();
            return 0;
        }
    }
}