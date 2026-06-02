#ifndef UNTITLED_EDIT_BOARD_H
#define UNTITLED_EDIT_BOARD_H
#include "main.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
void edit_board(BoardPtr *HeadBoard);
void edit_a_name_board(BoardPtr *HeadBoard);
void add_a_board(BoardPtr *HeadBoard);
void place_start_board(BoardPtr *HeadBoard, BoardPtr *New_Board);
void place_between_board(BoardPtr *HeadBoard, BoardPtr *New_Board);
void place_end_board(BoardPtr *HeadBoard, BoardPtr *New_Board);
void delete_board(BoardPtr *HeadBoard);
#endif //UNTITLED_EDIT_BOARD_H