#ifndef KEYVALUEPAIR_H
#define KEYVALUEPAIR_H

#include "Defs.h"

//opaque type: the struct is defined in the .c file, so users can access it only through these functions
typedef struct KeyValuePair *KeyValuePair;

// create and destroy
KeyValuePair createKeyValuePair(CopyFunction copykeyFunc, FreeFunction freekeyFunc, PrintFunction printkeyFunc,EqualFunction equalkeyFunc,
CopyFunction copyvalueFunc, FreeFunction freevalueFunc, PrintFunction printvalueFunc, Element key, Element value);
status destroyKeyValuePair(KeyValuePair KVP);

//operations
status displayValue(KeyValuePair KVP);
status displayKey(KeyValuePair KVP);
Element getValue(KeyValuePair KVP);
Element getKey(KeyValuePair KVP);
bool isEqualKey(KeyValuePair KVP1,Element KVP2);








#endif