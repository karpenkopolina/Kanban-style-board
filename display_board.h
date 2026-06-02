#ifndef UNTITLED_DISPLAY_BOARD_H
#define UNTITLED_DISPLAY_BOARD_H
#include "main.h"
#include <string.h>
#include <stdlib.h>

//define prototypes
void insertBoard (BoardPtr *Head, BoardPtr *CurrentBoard, char data[]);
void insertItem(BoardPtr *CurrentBoard , char data[]);
void display_board(BoardPtr BoardHead);


#endif //UNTITLED_DISPLAY_BOARD_H