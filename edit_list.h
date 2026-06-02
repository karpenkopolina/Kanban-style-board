#ifndef UNTITLED_EDIT_LIST_H
#define UNTITLED_EDIT_LIST_H
#include "main.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
//define function prototypes
void edit_list (BoardPtr *BoardHead);
void edit_an_item(ItemsPtr *CurrentItem);
void add_an_item(BoardPtr *CurrentBoard);
void place_start(BoardPtr *BoardHead, ItemsPtr *New_Item);
void place_between(BoardPtr *BoardHead, ItemsPtr *New_Item);
void place_end(BoardPtr *BoardHead, ItemsPtr *New_Item);
void delete_item(BoardPtr *BoardHead);

#endif //UNTITLED_EDIT_LIST_H