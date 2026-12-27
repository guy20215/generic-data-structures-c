
#include "LinkedList.h"
#include "Defs.h"

typedef struct Node *Node;


struct Node {
    Element element;
    Node next;
};

static Node createNode(Element element, Node next) {
    Node newn = (Node) malloc(sizeof(struct  Node));
    if (newn == NULL) {
        return NULL;
    }
    newn->element = element;
    newn->next = next;
    return newn;

    }

struct LinkedList {
    int length;
    CopyFunction copyFunc;
    FreeFunction freeFunc;
    PrintFunction printFunc;
    EqualFunction equalFunc;
    Node head;
    Node last;
    //the last node that getDataByIndex returned and its index, so reading the list in order does not start from the head each time
    Node last_visited;
    int last_visited_ind;
};

LinkedList createLinkedList(CopyFunction copyFunc, FreeFunction freeFunc, PrintFunction printFunc,EqualFunction equalFunc) {
    if (copyFunc == NULL || freeFunc == NULL || printFunc == NULL || equalFunc == NULL) {
        return NULL;
    }

    LinkedList newLL = (LinkedList) malloc(sizeof(struct LinkedList));
    if (newLL == NULL) {
        return NULL;
    }

    newLL->length = 0;
    newLL->copyFunc = copyFunc;
    newLL->freeFunc = freeFunc;
    newLL->printFunc = printFunc;
    newLL->equalFunc = equalFunc;
    newLL->head = NULL;
    newLL->last = NULL;
    newLL->last_visited=NULL;
    newLL->last_visited_ind=0;
    return newLL;

}

status destroyList(LinkedList linked_list) {
    if (linked_list == NULL) {
        return failure;
    }
    Node current = linked_list->head;
    while (current != NULL) {
        Node nextn = current->next;
        linked_list->freeFunc(current->element);
        free(current);
        current = nextn;
    }
    free(linked_list);
    return success;
}

status appendNode(LinkedList linked_list,Element nodedata) {
    if (linked_list == NULL || nodedata == NULL) {
        return failure;
    }
    Element elemcopy = linked_list->copyFunc(nodedata);
    if (elemcopy == NULL) {
        return failure;
    }
    Node new_node=createNode(elemcopy, NULL);
    if (new_node == NULL) {
        //a shallow copy still belongs to the caller, so only a deep copy is freed
        if (elemcopy != nodedata) {
            linked_list->freeFunc(elemcopy);
        }
        return failure;
    }
    if (linked_list->length == 0) {
        linked_list->head = new_node;
        linked_list->last = new_node;
        linked_list->length++;
    }
    else {
        linked_list->last->next = new_node;
        linked_list->last = new_node;
        linked_list->length++;
    }
    return success;
}

status deleteNode(LinkedList linked_list,Element nodedata) {
    if (linked_list == NULL || nodedata == NULL) {
        return failure;
    }
    if (linked_list->head == NULL) {
        return failure;
    }
    Node current = linked_list->head;
    Node lastn = linked_list->head;

    if (linked_list->length == 1 && linked_list->equalFunc(current->element, nodedata)) {
        linked_list->freeFunc(linked_list->head->element);
        free(linked_list->head);
        linked_list->head = NULL;
        linked_list->last = NULL;
        linked_list->length--;
        linked_list->last_visited=NULL;
        return success;
    }
    while (current != NULL) {
        if (linked_list->equalFunc(current->element, nodedata)) {
            if (current->next == NULL) {
                lastn->next = NULL;
                linked_list->last = lastn;
            }
            else if (linked_list->equalFunc(linked_list->head->element, nodedata)) {
                linked_list->head = current->next;
            }
            else {
                lastn->next = current->next;
            }
            linked_list->freeFunc(current->element);
            free(current);
            linked_list->length--;
            linked_list->last_visited=NULL;
            return success;
        }
        lastn = current;
        current = current->next;
    }
    return failure;
}

status displayList(LinkedList linked_list) {
    if (linked_list == NULL) {
        return failure;
    }
    Node current = linked_list->head;
    while (current != NULL) {
        if (linked_list->printFunc(current->element)==failure) {
            return failure;
        }
        current = current->next;
    }
    return success;
}

Element getDataByIndex(LinkedList linked_list, int index) {
    if (linked_list == NULL || index >linked_list->length || index < 1) {
        return NULL;
    }
    Node current = linked_list->head;
    int i=1;
    if (linked_list->last_visited!=NULL && linked_list->last_visited_ind <=index) {
        current=linked_list->last_visited;
        i=linked_list->last_visited_ind;
    }
    while (i<index) {
        current=current->next;
        i++;
    }
    linked_list->last_visited=current;
    linked_list->last_visited_ind=index;
    return current->element;
}

int getLengthList(LinkedList linked_list) {
    if (linked_list == NULL) {
        return -1;
    }
    return linked_list->length;
}

Element searchByKeyInList(LinkedList linked_list,Element part_elem) {
    if (linked_list == NULL || part_elem == NULL) {
        return NULL;
    }
    Node current = linked_list->head;
    while (current != NULL) {
        if (linked_list->equalFunc(current->element, part_elem)) {
            return current->element;
        }
        current = current->next;
    }
    return NULL;
}