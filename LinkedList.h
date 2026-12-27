
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Defs.h"

//opaque type: the struct is defined in the .c file, so users can access it only through these functions
typedef struct LinkedList *LinkedList;


// create and destroy
LinkedList createLinkedList(CopyFunction copyFunc, FreeFunction freeFunc, PrintFunction printFunc,EqualFunction equalFunc);
status destroyList(LinkedList linked_list);

//operations
status appendNode(LinkedList linked_list,Element nodedata);
status deleteNode(LinkedList linked_list,Element nodedata);
status displayList(LinkedList linked_list);
Element getDataByIndex(LinkedList linked_list, int index);
int getLengthList(LinkedList linked_list);
//part_elem is what equalFunc compares each element with, for example only its key
Element searchByKeyInList(LinkedList linked_list,Element part_elem);




#endif