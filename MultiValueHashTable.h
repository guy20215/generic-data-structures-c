
#ifndef MULTIVALUEHASHTABLE_H
#define MULTIVALUEHASHTABLE_H
#include "Defs.h"

//opaque type: the struct is defined in the .c file, so users can access it only through these functions
typedef struct MultiValueHashTable *MultiValueHashTable;

// create and destroy
MultiValueHashTable createMultiValueHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue, PrintFunction printValue, EqualFunction equalKey,EqualFunction equalValue, TransformIntoNumberFunction transformIntoNumber, int hashNumber);
status destroyMultiValueHashTable(MultiValueHashTable MVHT);

//operations
status addToMultiValueHashTable(MultiValueHashTable MVHT, Element key,Element value);
//returns the table's own list and not a copy, so the caller must not destroy it
LinkedList lookupInMultiValueHashTable(MultiValueHashTable MVHT, Element key);
status removeFromMultiValueHashTable(MultiValueHashTable MVHT, Element key,Element value);
status displayMultiValueHashElementsByKey(MultiValueHashTable MVHT, Element key);

#endif