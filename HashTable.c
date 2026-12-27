#include "Defs.h"
#include "HashTable.h"
#include "LinkedList.h"
#include "KeyValuePair.h"



//hash table with separate chaining: LL is an array of linked lists, one list of key and value pairs for each bucket
struct hashTable_s {
    CopyFunction copykeyFunc;
    FreeFunction freekeyFunc;
    PrintFunction printkeyFunc;
    EqualFunction equalkeyFunc;
    CopyFunction copyvalueFunc;
    FreeFunction freevalueFunc;
    PrintFunction printvalueFunc;
    TransformIntoNumberFunction transformIntoNumber;
    int hashNumber;
    LinkedList *LL;
};

//wrappers that let the linked list store KeyValuePair elements
static Element copyKVP(Element elem) {
    return elem;
}

static status freeKVP(Element elem) {
    if (elem == NULL) return failure;
    return destroyKeyValuePair((KeyValuePair) elem);
}

static status printKVP(Element elem) {
    if (elem == NULL) return failure;
    KeyValuePair kvp = (KeyValuePair) elem;
    if (displayKey(kvp) == failure) return failure;
    return displayValue(kvp);
}

//compares a stored pair with a key, so a pair can be found by its key alone
static bool equalKVPkey(Element kvpElem, Element keyElem) {
    if (kvpElem == NULL || keyElem == NULL) return false;
    return isEqualKey((KeyValuePair) kvpElem, keyElem);
}

hashTable createHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue, PrintFunction printValue, EqualFunction equalKey, TransformIntoNumberFunction transformIntoNumber, int hashNumber) {
    if ( copyKey == NULL || freeKey == NULL|| printKey == NULL || copyValue == NULL || freeValue == NULL || printValue == NULL || equalKey == NULL|| transformIntoNumber==NULL || hashNumber<=0) {
        return NULL;
    }
    hashTable newHT = (hashTable) malloc(sizeof(struct hashTable_s));
    if (newHT == NULL) {
        return NULL;
    }

    newHT->LL = (LinkedList *) calloc(hashNumber, sizeof(LinkedList));
    if (newHT->LL == NULL) {
        free(newHT);
        return NULL;
    }

    newHT->copykeyFunc=copyKey;
    newHT->freekeyFunc=freeKey;
    newHT->printkeyFunc=printKey;
    newHT->copyvalueFunc=copyValue;
    newHT->freevalueFunc=freeValue;
    newHT->printvalueFunc=printValue;
    newHT->equalkeyFunc=equalKey;
    newHT->transformIntoNumber=transformIntoNumber;
    newHT->hashNumber=hashNumber;

    return newHT;
}

status destroyHashTable(hashTable ht) {
    if (ht == NULL) {
        return failure;
    }
    status result = success;
    for (int i = 0; i < ht->hashNumber; i++) {
        if ( ht->LL[i] != NULL ) {
            if (destroyList(ht->LL[i])==failure) {
                result = failure; //continue, so the other buckets are still freed
            }
        }
    }

    free(ht->LL);
    free(ht);
    return result;
}

status addToHashTable(hashTable ht, Element key,Element value) {
    if (ht == NULL || value == NULL || key == NULL) {
        return failure;
    }
    if (lookupInHashTable(ht, key) != NULL) {
        return failure;//keys are unique, an existing key is not overwritten
    }
    //transformIntoNumber must return a number that is not negative
    int place=ht->transformIntoNumber(key) % ht->hashNumber;
    if (ht->LL[place] == NULL) {
        ht->LL[place] = createLinkedList(copyKVP, freeKVP, printKVP, equalKVPkey);
        if (ht->LL[place] == NULL) {
            return failure;
        }
    }
    KeyValuePair kvp=createKeyValuePair(ht->copykeyFunc,ht->freekeyFunc,ht->printkeyFunc,ht->equalkeyFunc,ht->copyvalueFunc, ht->freevalueFunc, ht->printvalueFunc,key,  value);
    if (kvp==NULL) {
        return failure;
    }
    if (appendNode(ht->LL[place],kvp)== failure) {
        destroyKeyValuePair(kvp);
        return failure;
    }
    return success;
}

Element lookupInHashTable(hashTable ht, Element key) {
    if (ht == NULL || key == NULL) {
        return NULL;
    }
    int place=ht->transformIntoNumber(key) % ht->hashNumber;
    if ( ht->LL[place] == NULL ) {
        return NULL;
    }

    KeyValuePair kvp=(KeyValuePair) searchByKeyInList(ht->LL[place],key);
    if ( kvp == NULL ) {
        return NULL;
    }
    return getValue(kvp);
}

status removeFromHashTable(hashTable ht, Element key) {
    if (NULL== lookupInHashTable(ht,key)) {
        return failure;
    }
    int place=ht->transformIntoNumber(key) % ht->hashNumber;//ht and key were already checked by lookupInHashTable

    return deleteNode(ht->LL[place],key);
}

status displayHashElements(hashTable ht) {
    if (ht == NULL) {
        return failure;
    }
    for (int i = 0; i < ht->hashNumber; i++) {
        if ( ht->LL[i] != NULL ) {
            if (displayList(ht->LL[i])==failure) {
                return failure;
            }
        }
    }
    return success;
}