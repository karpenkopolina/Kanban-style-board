#include "load_from_file.h"
#include "display_board.h"
#include "helpers.h"
#include "main.h"

//function for uploading from file
void load_from_file(void) {
    char name[30];
    printf("Enter filename:\n");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    FILE *fptr;
    if ((fptr = fopen(name, "r")) == NULL){
        //if name is not found - print error
        printf("Error:could not open file %s\n", name);
        return;
    }
    free_boards(&BoardHead); // call function for resetting all boards
    CurrentBoard = NULL; //current board is null
    char line[MAX_LEN + 3];
    while (fgets(line, sizeof(line), fptr) != NULL){
        line[strcspn(line, "\n")] = '\0'; // remove newline
        //based on index at the beginning call different function and insert
        if (line[0] == 'B'){
            prepare_string(line);
            insertBoard(&BoardHead, &CurrentBoard, line);
        }
        else if (line[0] == 'I'){
            prepare_string(line);
            insertItem(&CurrentBoard, line);
        }
    }
    fclose(fptr); // close the file
    printf("Success!Board %s was uploaded!\n", name);
}

//function for removing first two indexes
void prepare_string(char line[]) {
    int i = 0;
    if (line[0] == '\0' || line[1] == '\0') {
        line[0] = '\0';
        return;
    }
    while (line[i + 2] != '\0') {
        line[i] = line[i + 2];
        i++;
    }
    line[i] = '\0';
}