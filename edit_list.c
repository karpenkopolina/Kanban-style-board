#include "edit_list.h"
#include "helpers.h"
#include "main.h"

//function for editing list
void edit_list (BoardPtr *BoardHead) {
    char NameToEdit[MAX_LEN], answer[5];
    bool consent = true;
    while (consent){
        printf("Enter the name of the list to edit:\n");
        fgets(NameToEdit, sizeof(NameToEdit), stdin);
        NameToEdit[strcspn(NameToEdit, "\n")] = '\0';

        BoardPtr result = found_board(*BoardHead, NameToEdit); //pointer to a board(if found)
        if (result != NULL){
            int choice;
            while (1){
                printf("Options:\n"
                "1.Edit an item\n"
                "2.Add a new item\n"
                "3.Delete an item\n"
                "4.Return to main menu\n");
                printf("Enter your choice (1-4)\n");
                while (scanf("%d", &choice) != 1 || choice < 1 || choice > 4){
                    printf("Invalid input. Please try again\n");
                    while (getchar() != '\n'); // clean the buffer
                }
                while (getchar() != '\n'); // clean the buffer
                //call functions based on user's input
                switch (choice){
                case 1:
                    if (!is_empty_item(result-> HeadItem)) //if we have items - edit
                        edit_an_item(&result->HeadItem);
                    else{
                        printf("There are no items.\n");
                    }
                    break;
                case 2:
                    add_an_item(&result);
                    break;
                case 3:
                    if (!is_empty_item(result->HeadItem)){ //if we have items - delete
                        delete_item(&result);
                    }
                    else{
                        printf("There are no items.\n");
                    }
                    break;
                case 4:
                    return;
                }
            }
        }
        //if we didn't find board
        else{
            printf("Can't find list.Try again\n");
        }
        bool  validconsent = false;
        while (!validconsent){
            printf("Would you like to edit more lists?(yes/no)\n");
            fgets(answer, sizeof(answer), stdin);
            answer[strcspn(answer, "\n")] = '\0';
            if (strcmp(answer, "yes") == 0){
                validconsent = true;
                if (is_empty_board(*BoardHead)){
                    printf("There are no lists to edit.\n");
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

//function for editing an item
void edit_an_item(ItemsPtr *CurrentItem) {
    char name[MAX_LEN], answer[5];
    bool consent = true;
    while (consent){
        printf("Enter the name of the item to edit: \n");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        ItemsPtr result = found_item(*CurrentItem, name); //pointer to a board(if found)
        if (result != NULL){
            char newname[MAX_LEN];
            printf("Enter new name of the item '%s' \n", name);
            fgets(newname, sizeof(newname), stdin);
            newname[strcspn(newname, "\n")] = '\0';
            strcpy(result->name, newname); //change the name
            printf("%s was successfully edited.\n", name); //print a message
        }
        else{
            printf("Can't find item.Try again\n");
        }
        bool  validconsent = false;
        while (!validconsent){
            printf("Would you like to edit more items?(yes/no)\n");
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

//function to add a new item
void add_an_item(BoardPtr *CurrentBoard) {
    char answer[5];
    bool consent = true;
    while (consent){
        start:
        //allocate the memory for a new item
        ItemsPtr newItem = malloc(sizeof (ItemForBoard));
        char new_item[MAX_LEN];
        printf("Please enter a new item you want to add\n"); //ask for a name
        fgets(new_item, sizeof(new_item), stdin);
        new_item[strcspn(new_item, "\n")] = '\0';

        if (newItem != NULL){ //if we have memory
            int choice;

            strcpy(newItem->name, new_item); //keep the name
            newItem->dependent_board = *CurrentBoard; //newItem has a current board as a dependent board
            newItem -> nextItem = NULL; //newItem doesn't point to next Item

            //print menu
            printf("Options:\n"
            "1.Place at the start\n"
            "2.Place in between two items\n"
            "3.Place at the end\n");
            while (scanf("%d", &choice) != 1 || choice < 1 || choice > 3){ //check format and boundaries
                printf("Invalid input. Please try again\n");
                while (getchar() != '\n'); // clean the buffer
            }
            while (getchar() != '\n'); // clean the buffer
            switch (choice){
            case 1:
                place_start(CurrentBoard, &newItem); //helper function to place at the start
                break;
            case 2:
                if (!is_empty_item((*CurrentBoard)->HeadItem)){ //if there are items
                    place_between(CurrentBoard, &newItem); //helper function to place in between
                    break;
                }
                printf("There are no items , %s was placed at the start\n", new_item); //else - place at the start
                place_start(CurrentBoard, &newItem);
                break;
            case 3:
                if (!is_empty_item((*CurrentBoard)->HeadItem)){ //if there are items
                    place_end(CurrentBoard, &newItem); //helper function to place at the end
                    break;
                }
                printf("There are no items , %s was placed at the start\n", new_item); //else - place at the start
                place_start(CurrentBoard, &newItem);
            }
            bool  validconsent = false;
            while (!validconsent){
                printf("Would you like to edit more items?(yes/no)\n");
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
            printf("No memory is available. %s is not inserted", new_item); //if we don't have memory
        }
    }
}

//helper function to place at the start
void place_start(BoardPtr *BoardHead, ItemsPtr *New_Item){
    ItemsPtr HeadPtrOld = (*BoardHead)->HeadItem; //create an old head item
    (*New_Item)->nextItem = HeadPtrOld; //new item points to old header
    (*BoardHead)->HeadItem = *New_Item; //new header is a new item
    printf("%s was successfully added.\n", *New_Item);
}

//helper function to place in between
void place_between(BoardPtr *BoardHead, ItemsPtr *New_Item) {
    char ItemToPlaceAfter[MAX_LEN];
    printf("Enter an item you want to place after:\n"); //get a placement
    fgets(ItemToPlaceAfter, sizeof(ItemToPlaceAfter), stdin);
    ItemToPlaceAfter[strcspn(ItemToPlaceAfter, "\n")] = '\0';

    bool found = false;
    while (!found){ //while item is not found - go inside the loop
        ItemsPtr result = found_item((*BoardHead)->HeadItem, ItemToPlaceAfter); //pointer to an item(if found)
        if (result!= NULL){
            found = true;
            (*New_Item)->nextItem = result->nextItem; //new item's next item is current's item next item
            result->nextItem = *New_Item; // place new item
            printf("%s was successfully added.\n", *New_Item);
        }
        else{
            printf("Can't find item.Try again\n");
            fgets(ItemToPlaceAfter, sizeof(ItemToPlaceAfter), stdin);
            ItemToPlaceAfter[strcspn(ItemToPlaceAfter, "\n")] = '\0';
        }
    }
}

//helper function to place at the end
void place_end(BoardPtr *BoardHead, ItemsPtr *New_Item){
        ItemsPtr currentItem = (*BoardHead)->HeadItem;
        ItemsPtr previousItem = NULL;
        while (currentItem != NULL){ //go to the end of list
            previousItem = currentItem;
            currentItem = currentItem ->nextItem;
        }
        previousItem ->nextItem = *New_Item; //place new item
        printf("%s was successfully added.\n", *New_Item);
}

//function for deleting item
void delete_item(BoardPtr *BoardHead) {
    char name[MAX_LEN], answer[5];
    bool consent = true;
    while (consent){
        // ask user to enter the name of the item
        printf("Enter the name of an item you want to delete:\n");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        bool found_item = false;
        while (!found_item){
            if (strcmp((*BoardHead)->HeadItem->name, name) == 0){  // check if the first item is the one to delete
                found_item = true;
                ItemsPtr temp = (*BoardHead)->HeadItem; //store the item
                (*BoardHead)->HeadItem = (*BoardHead)->HeadItem->nextItem; // move head to the next item
                free(temp); //free memory
                printf("%s was succesfully deleted\n", name);
            }
            else{
                ItemsPtr currentItem = (*BoardHead)->HeadItem->nextItem;
                ItemsPtr previousItem = (*BoardHead)->HeadItem;
                while (currentItem != NULL && strcmp(currentItem->name, name) != 0){
                    //go through the list to find the item
                    previousItem = currentItem;
                    currentItem = currentItem -> nextItem;
                }
                if (currentItem != NULL){
                    found_item = true;
                    ItemsPtr temp = currentItem; //store the item
                    previousItem->nextItem = currentItem->nextItem; // connect previous item to next item (skip current)
                    free(temp); //free memory
                    printf("%s was successfully deleted\n", name);
                }
                if (!found_item){ // keep asking until item is found
                    printf("Can't find item.Try again\n");
                    fgets(name, sizeof(name), stdin);
                    name[strcspn(name, "\n")] = '\0';
                }
            }
        }
        bool  validconsent = false;
        //ask if user wants to delete more items
        while (!validconsent){
            printf("Would you like to edit more items?(yes/no)\n");
            fgets(answer, sizeof(answer), stdin);
            answer[strcspn(answer, "\n")] = '\0';
            if ((strcmp(answer, "yes") == 0)){
                validconsent = true;
                if (is_empty_item((*BoardHead)->HeadItem)){
                    printf("There are no items to delete.\n");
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