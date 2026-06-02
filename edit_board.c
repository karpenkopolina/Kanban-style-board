#include "edit_board.h"
#include "edit_list.h"
#include "helpers.h"

//function for editing board
void edit_board(BoardPtr *HeadBoard){
    int choice;
    while (1){
        printf("Options:\n"
        "1.Edit the name of a board\n"
        "2.Add a new board\n"
        "3.Delete a board\n"
        "4.Return to main menu\n");
        printf("Enter your choice (1-4)\n");
        while (scanf("%d", &choice) != 1 || choice < 1 || choice > 4){
            printf("Invalid input. Please try again\n");
            while (getchar() != '\n'); // clean the buffer
        }
        while (getchar() != '\n'); // clean the buffer
        switch (choice){
        case 1:
            if (!is_empty_board(*HeadBoard)) //if we have boards - edit
                edit_a_name_board(HeadBoard);
            else{
                printf("There are no boards.\n");
            }
            break;
        case 2:
            add_a_board(HeadBoard);
            break;
        case 3:
            if (!is_empty_board(*HeadBoard)){ //if we have boards - delete
                delete_board(HeadBoard);
            }
            else{
                printf("There are no boards.\n");
            }
            break;
        case 4:
            printf("You are in main menu now\n");
            return;
        }
    }
}

//function for editing board
void edit_a_name_board(BoardPtr *HeadBoard) {
    char name[MAX_LEN], answer[5];
    bool consent = true;
    while (consent){
        printf("Enter the name of the item to edit: \n");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        BoardPtr result = found_board(*HeadBoard, name); //pointer to a board(if found)
        if (result != NULL){
            char newname[MAX_LEN];
            printf("Enter new name of the item '%s' \n", name);
            fgets(newname, sizeof(newname), stdin);
            newname[strcspn(newname, "\n")] = '\0';
            strcpy(result ->name, newname); //change the name
            printf("%s was successfully edited.\n", name); //print a message
        }
        else{
            printf("%s not found.\n", name); //print a message
        }
        //ask if user wants to edit more boards
        bool  validconsent = false;
        while (!validconsent){
            printf("Would you like to edit more boards?(yes/no)\n");
            fgets(answer, sizeof(answer), stdin);
            answer[strcspn(answer, "\n")] = '\0';
            if (strcmp(answer, "yes") == 0){
                validconsent = true;
            }
            else if (strcmp(answer, "no") == 0){
                validconsent = true;
                consent = false;
            }
        }
    }
}

//function for adding board
void add_a_board(BoardPtr *HeadBoard) {
    char answer[5];
    bool consent = true;
    while (consent){
        start:
        //allocate the memory for a new board
        BoardPtr newBoard = malloc(sizeof (KanbanBoard));
        char newname[MAX_LEN];
        printf("Please enter a new board you want to add\n"); //ask for a name
        fgets(newname, sizeof(newname), stdin);
        newname[strcspn(newname, "\n")] = '\0';

        if (newBoard != NULL){ //if we have memory
            int choice;

            strcpy(newBoard->name, newname); //keep the name
            newBoard ->nextBoard = NULL; //newBoard doesn't point to next board
            newBoard ->HeadItem = NULL; //newBoard doesn't have boards

            //print menu
            printf("Options:\n"
            "1.Place at the start\n"
            "2.Place in between two boards\n"
            "3.Place at the end\n");
            while (scanf("%d", &choice) != 1 || choice < 1 || choice > 3){ //check format and boundaries
                printf("Invalid input. Please try again\n");
                while (getchar() != '\n'); // clean the buffer
            }
            while (getchar() != '\n'); // clean the buffer
            switch (choice){
            case 1:
                place_start_board(HeadBoard, &newBoard); //helper function to place at the start
                break;
            case 2:
                if (!is_empty_board(*HeadBoard)){ //if there are boards
                    place_between_board(HeadBoard, &newBoard); //helper function to place in between
                    break;
                }
                printf("There are no items , %s was placed at the start\n", newname); //else - place at the start
                place_start_board(HeadBoard, &newBoard);
                break;
            case 3:
                if (!is_empty_board(*HeadBoard)){ //if there are boards
                    place_end_board(HeadBoard, &newBoard); //helper function to place at the end
                    break;
                }
                printf("There are no items , %s was placed at the start\n", newname); //else - place at the start
                place_start_board(HeadBoard, &newBoard);
                break;
            }
            //ask if user wants to add more boards
            bool  validconsent = false;
            while (!validconsent){
                printf("Would you like to add more boards?(yes/no)\n");
                fgets(answer, sizeof(answer), stdin);
                answer[strcspn(answer, "\n")] = '\0';
                if (strcmp(answer, "yes") == 0){
                    validconsent = true;
                    goto start;
                }
                else if (strcmp(answer, "no") == 0){
                    validconsent = true;
                    consent = false;
                }
            }
        }
        else{
            printf("No memory is available. %s is not inserted", newname); //if we don't have memory
        }
    }
}

//function for placing at the start
void place_start_board(BoardPtr *HeadBoard, BoardPtr *New_Board) {
    BoardPtr HeadPtrOld = *HeadBoard; //create an old head board
    (*New_Board)->nextBoard = HeadPtrOld; //new board points to old head
    *HeadBoard = *New_Board; //new head is a new board
    printf("%s was successfully added.\n", *New_Board);
}

//function for placing in between
void place_between_board(BoardPtr *HeadBoard, BoardPtr *New_Board) {
    char ItemToPlaceAfter[MAX_LEN];
    printf("Enter an item you want to place after:\n"); //get a placement
    fgets(ItemToPlaceAfter, sizeof(ItemToPlaceAfter), stdin);
    ItemToPlaceAfter[strcspn(ItemToPlaceAfter, "\n")] = '\0';

    bool found = false;
    while (!found){
        BoardPtr result = found_board(*HeadBoard, ItemToPlaceAfter); //pointer to a board(if found)
        if (result != NULL){
            (*New_Board)->nextBoard = result->nextBoard; //new board's next board is current's board next board
            result->nextBoard = *New_Board; // place new board
            printf("%s was successfully added.\n", *New_Board);
            found = true;
        }
        else {
            printf("Can't find item.Try again\n");
            fgets(ItemToPlaceAfter, sizeof(ItemToPlaceAfter), stdin);
            ItemToPlaceAfter[strcspn(ItemToPlaceAfter, "\n")] = '\0';
        }
    }
}

//function for placing at the end
void place_end_board(BoardPtr *HeadBoard, BoardPtr *New_Board) {
    BoardPtr currentBoard = *HeadBoard;
    BoardPtr previousBoard = NULL;
    while (currentBoard != NULL){ //go to the end of list
        previousBoard = currentBoard;
        currentBoard = currentBoard ->nextBoard;
    }
    previousBoard ->nextBoard = *New_Board; //place new board
    printf("%s was successfully added.\n", *New_Board);
}

//function for deleting board
void delete_board(BoardPtr *BoardHead) {
    char name[MAX_LEN] ,answer[5];
    bool consent = true;
    while (consent){
        // ask user to enter the name of the board
        printf("Enter the name of a board you want to delete:\n");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        bool board_found = false;
        while (!board_found){
            if (strcmp((*BoardHead)->name, name) == 0){
                //if first board is the one we want to delete - change the first board
                board_found = true;
                BoardPtr temp = *BoardHead; //store the board
                *BoardHead = (*BoardHead)->nextBoard;
                ItemsPtr item = temp->HeadItem;
                while (item != NULL){
                    ItemsPtr itemtemp = item;
                    item = item->nextItem;
                    free(itemtemp);
                }
                free(temp); //free memory
                printf("%s was successfully deleted\n", name);
            }
            else{
                BoardPtr currentBoard = (*BoardHead)->nextBoard;
                BoardPtr previousBoard = *BoardHead;
                while (currentBoard != NULL && strcmp(currentBoard ->name, name) != 0){ //go through the list
                    previousBoard = currentBoard;
                    currentBoard = currentBoard -> nextBoard;
                }
                if (currentBoard != NULL){
                    board_found = true;
                    BoardPtr temp = currentBoard; //store the board
                    ItemsPtr current = currentBoard->HeadItem;
                    //free memory for all items
                    while (current != NULL) {
                        ItemsPtr itemtemp = current;
                        current = current->nextItem;
                        free(itemtemp); //free memory
                    }
                    previousBoard->nextBoard = currentBoard->nextBoard; // connect previous board to next board (skip current)
                    free(temp); //free memory
                    printf("%s was successfully deleted\n", name);
                }
                if (!board_found){ // keep asking until board is found
                    printf("Can't find board.Try again\n");
                    fgets(name, sizeof(name), stdin);
                    name[strcspn(name, "\n")] = '\0';
                }
            }
        }
        //ask if user wants to delete more boards
        bool  validconsent = false;
        while (!validconsent){
            printf("Would you like to delete more boards?(yes/no)\n");
            fgets(answer, sizeof(answer), stdin);
            answer[strcspn(answer, "\n")] = '\0';
            if ((strcmp(answer, "yes") == 0)){
                validconsent = true;
                if (is_empty_board(*BoardHead)){
                    printf("There are no boards to delete.\n");
                    consent = false;
                }
            }
            else if (strcmp(answer, "no") == 0){
                validconsent = true;
                consent = false;
            }
        }
    }
}