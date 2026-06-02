#ifndef UNTITLED_HELPERS_H
#define UNTITLED_HELPERS_H
#include "main.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
//for checking board status
bool is_empty_board(BoardPtr Head);
bool is_empty_item(ItemsPtr HeadItem);
BoardPtr found_board(BoardPtr Head, char name[]);
ItemsPtr found_item(ItemsPtr HeadItem, char name[]);
void free_boards(BoardPtr *Head);
void print_ascii(void);
#endif //UNTITLED_NULLS_H