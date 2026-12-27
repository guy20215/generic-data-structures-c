#include "Defs.h"
#include "KeyValuePair.h"

//a pair of generic key and value, with the functions that handle them
struct KeyValuePair {
    Element key;
    Element value;
    CopyFunction copykeyFunc;
    FreeFunction freekeyFunc;
    PrintFunction printkeyFunc;
    EqualFunction equalkeyFunc;
    CopyFunction copyvalueFunc;
    FreeFunction freevalueFunc;
    PrintFunction printvalueFunc;
};

//creates a pair from copies of the key and the value, returns NULL if an argument is NULL or a copy fails
KeyValuePair createKeyValuePair(CopyFunction copykeyFunc, FreeFunction freekeyFunc, PrintFunction printkeyFunc,EqualFunction equalkeyFunc,CopyFunction copyvalueFunc, FreeFunction freevalueFunc, PrintFunction printvalueFunc, Element key, Element value) {
    if ( key == NULL || value == NULL|| copykeyFunc == NULL || freekeyFunc == NULL || printkeyFunc == NULL || equalkeyFunc == NULL || copyvalueFunc == NULL || freevalueFunc == NULL || printvalueFunc == NULL ) {
        return NULL;
    }
    KeyValuePair newKVP = (KeyValuePair) malloc(sizeof(struct KeyValuePair));
    if (newKVP == NULL) {
        return NULL;
    }

    newKVP->copykeyFunc=copykeyFunc;
    newKVP->freekeyFunc=freekeyFunc;
    newKVP->printkeyFunc=printkeyFunc;
    newKVP->equalkeyFunc=equalkeyFunc;
    newKVP->copyvalueFunc=copyvalueFunc;
    newKVP->freevalueFunc=freevalueFunc;
    newKVP->printvalueFunc=printvalueFunc;
    newKVP->key = copykeyFunc(key);
    //the copy functions may allocate memory, so their result is checked
    if (newKVP->key == NULL) {
        free(newKVP);
        return NULL;
    }
    newKVP->value = copyvalueFunc(value);
    if (newKVP->value == NULL) {
        freekeyFunc(newKVP->key);
        free(newKVP);
        return NULL;
    }
    return newKVP;
}

status destroyKeyValuePair(KeyValuePair kvp) {
    if (kvp == NULL) {
        return failure;
    }
    kvp->freekeyFunc(kvp->key);
    kvp->freevalueFunc(kvp->value);
    free(kvp);
    return success;
}

status displayValue(KeyValuePair kvp) {
    if (kvp == NULL) {
        return failure;
    }
    return kvp->printvalueFunc(kvp->value);
}

status displayKey(KeyValuePair kvp) {
    if (kvp == NULL) {
        return failure;
    }
    return kvp->printkeyFunc(kvp->key);
}

Element getValue(KeyValuePair kvp) {
    if (kvp == NULL) {
        return NULL;
    }
    return kvp->value;
}

Element getKey(KeyValuePair kvp) {
    if (kvp == NULL) {
        return NULL;
    }
    return kvp->key;
}

bool isEqualKey(KeyValuePair kvp1,Element key2) {
    if (kvp1 == NULL || key2 == NULL) {
        return false;
    }
    return kvp1->equalkeyFunc(kvp1->key,key2);
}