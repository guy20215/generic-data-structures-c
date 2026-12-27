#include "Defs.h"
#include "HashTable.h"
#include "LinkedList.h"
#include "MultiValueHashTable.h"

//maps each key to a linked list of values, on top of a regular hash table
struct MultiValueHashTable {
    CopyFunction copykeyFunc;
    FreeFunction freekeyFunc;
    PrintFunction printkeyFunc;
    EqualFunction equalkeyFunc;
    CopyFunction copyvalueFunc;
    FreeFunction freevalueFunc;
    PrintFunction printvalueFunc;
    EqualFunction equalValueFunc;
    hashTable HT;
};

//copy function for the hash table: takes ownership of the list instead of copying it
//elem points to the caller's list variable, which becomes NULL once the table owns the list
static Element moveListWrapper(Element elem) {
    if (elem == NULL) {
        return NULL;
    }
    LinkedList *source = (LinkedList *) elem;
    LinkedList moved = *source;
    *source = NULL;
    return moved;
}

//frees the list of values that is stored under a key
static status freelisthere(Element elem) {
    if (elem == NULL) {
        return failure;
    }
    return destroyList((LinkedList) elem);
}

//prints the list of values that is stored under a key
static status printlisthere(Element elem) {
    if (elem == NULL) {
        return failure;
    }
    return displayList((LinkedList) elem);
}

//creates an empty table, returns NULL if an argument is invalid or an allocation fails
MultiValueHashTable createMultiValueHashTable(CopyFunction copykeyFunc, FreeFunction freekeyFunc, PrintFunction printkeyFunc,
    CopyFunction copyvalueFunc, FreeFunction freevalueFunc, PrintFunction printvalueFunc, EqualFunction equalKeyFunc,EqualFunction equalValueFunc,
    TransformIntoNumberFunction transformIntoNumber, int hashNumber) {
    if ( copykeyFunc == NULL || freekeyFunc == NULL|| printkeyFunc == NULL || copyvalueFunc == NULL || freevalueFunc == NULL || printvalueFunc == NULL || equalKeyFunc == NULL|| equalValueFunc == NULL|| transformIntoNumber==NULL || hashNumber<=0) {
        return NULL;
    }

    MultiValueHashTable newMVHT = (MultiValueHashTable) malloc(sizeof(struct MultiValueHashTable));
    if (newMVHT == NULL) {
        return NULL;
    }

    hashTable newHT = createHashTable( copykeyFunc, freekeyFunc, printkeyFunc,
        moveListWrapper, freelisthere,printlisthere, equalKeyFunc,
        transformIntoNumber, hashNumber);
    if ( newHT == NULL ) {
        free(newMVHT);
        return NULL;
    }

    newMVHT->HT = newHT;
    newMVHT->copykeyFunc=copykeyFunc;
    newMVHT->freekeyFunc = freekeyFunc;
    newMVHT->printkeyFunc = printkeyFunc;
    newMVHT->equalkeyFunc = equalKeyFunc;
    newMVHT->copyvalueFunc = copyvalueFunc;
    newMVHT->freevalueFunc = freevalueFunc;
    newMVHT->printvalueFunc = printvalueFunc;
    newMVHT->equalValueFunc= equalValueFunc;
    return newMVHT;
}

//destroys the table with all of its keys and lists
status destroyMultiValueHashTable(MultiValueHashTable MVHT) {
    if ( MVHT == NULL ) {
        return failure;
    }
    status result = destroyHashTable(MVHT->HT);
    free(MVHT);
    return result;
}

//returns the key's list of values, or NULL if the key does not exist
LinkedList lookupInMultiValueHashTable(MultiValueHashTable MVHT, Element key) {
    if ( MVHT == NULL || key == NULL  ) {
        return NULL;
    }
    LinkedList val_LL = (LinkedList) lookupInHashTable(MVHT->HT, key);
    if (val_LL == NULL) {
        return NULL;
    }
    return val_LL;
}

//adds the value to the end of the key's list, a new key gets a new list
status addToMultiValueHashTable(MultiValueHashTable MVHT, Element key,Element value) {
    if ( MVHT == NULL || key == NULL || value == NULL ) {
        return failure;
    }

    LinkedList val_LL=lookupInMultiValueHashTable( MVHT, key);

    if (val_LL == NULL) {
        LinkedList new_val_LL = createLinkedList(MVHT->copyvalueFunc, MVHT->freevalueFunc,MVHT->printvalueFunc, MVHT->equalValueFunc);
        if (new_val_LL == NULL) {
            return failure;
        }
        if (appendNode(new_val_LL,value) == failure) {
            destroyList(new_val_LL);
            return failure;
        }
        if (addToHashTable(MVHT->HT,key, &new_val_LL) == failure) {
            if (new_val_LL != NULL) {
                destroyList(new_val_LL); //the table did not take the list, so it is freed here
            }
            return failure;
        }
    }

    else  {
        return appendNode(val_LL, value);

    }
    return success;
}

//removes the value from the key's list, and removes the key if its list is now empty
status removeFromMultiValueHashTable(MultiValueHashTable MVHT, Element key,Element value) {
    if ( MVHT == NULL || key == NULL || value == NULL ) {
        return failure;
    }
    LinkedList val_LL=lookupInMultiValueHashTable( MVHT, key);
    if (val_LL == NULL) {
        return failure;
    }

    if (deleteNode(val_LL,value) == failure) {
        return failure;
    }
    if (getLengthList(val_LL)==0) {
        if (removeFromHashTable(MVHT->HT,key) == failure) {
            return failure;
        }
    }
    return success;
}

//prints the key and then all of its values, from first to last
status displayMultiValueHashElementsByKey(MultiValueHashTable MVHT, Element key) {
    if ( MVHT == NULL || key == NULL ) {
        return failure;
    }
    LinkedList val_LL=lookupInMultiValueHashTable( MVHT, key);
    if (val_LL == NULL) {
        return failure;
    }
    if (MVHT->printkeyFunc(key)==failure) {
        return failure;
    }
    if (displayList(val_LL)==failure) {
        return failure;
    }
    return success;
}