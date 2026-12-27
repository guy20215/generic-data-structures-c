TARGET = JerryBoree

#the file that we execute in the terminal, it include all of the .o files and the main, this is the lunker part
#running this will run the main

#it has to be first bc it automatically runs the first func in the make file, after that the order is not important
JerryBoree: LinkedList.o KeyValuePair.o HashTable.o MultiValueHashTable.o Jerry.o JerryBoreeMain.o
	gcc LinkedList.o KeyValuePair.o HashTable.o MultiValueHashTable.o Jerry.o JerryBoreeMain.o -o JerryBoree -lm

LinkedList.o: LinkedList.c Defs.h LinkedList.h
	gcc -c LinkedList.c

KeyValuePair.o: KeyValuePair.c Defs.h KeyValuePair.h
	gcc -c KeyValuePair.c

# -c means only compiling and not linking in order to link them in the end together
HashTable.o: HashTable.c Defs.h KeyValuePair.h LinkedList.h HashTable.h
	gcc -c HashTable.c

#after the : are the files that we use in that file so MVHT uses all of those .h files and their functions
MultiValueHashTable.o: MultiValueHashTable.c Defs.h LinkedList.h HashTable.h MultiValueHashTable.h
	gcc -c MultiValueHashTable.c

Jerry.o: Jerry.c Defs.h Jerry.h
	gcc -c Jerry.c

JerryBoreeMain.o: JerryBoreeMain.c Defs.h Jerry.h LinkedList.h HashTable.h MultiValueHashTable.h
	gcc -c JerryBoreeMain.c

clean:
	rm -f *.o JerryBoree

#-c (compile only) just compile the file and not link them, file like jerry cant like by themselfes they need main
#-o (output) means sets the name of the output file, without will be a.out
#-lm (link math) linkthe math func in the linking, is mandatory when using math like pow ans sqrt
#rm -f (force) connected to the clean does that without permission
#-g (debug info) adds info in the compiled files, for valgrind for example to know where is the data leak
#-wall (warning all) activte all of the warnings of the compiler to catch bugs in the compilation
#-std (standard) to compile gcc with a official version, if not said uses the diff vertion



#JerryBoree: LinkedList.o KeyValuePair.o HashTable.o MultiValueHashTable.o Jerry.o JerryBoreeMain.o
#	gcc LinkedList.o KeyValuePair.o HashTable.o MultiValueHashTable.o Jerry.o JerryBoreeMain.o -o JerryBoree -lm
#
#LinkedList.o: LinkedList.c Defs.h LinkedList.h
#	gcc -c LinkedList.c
#
#KeyValuePair.o: KeyValuePair.c Defs.h KeyValuePair.h
#	gcc -c KeyValuePair.c
#
#HashTable.o: HashTable.c Defs.h KeyValuePair.h LinkedList.h HashTable.h
#	gcc -c HashTable.c
#
#MultiValueHashTable.o: MultiValueHashTable.c Defs.h LinkedList.h HashTable.h MultiValueHashTable.h
#	gcc -c MultiValueHashTable.c
#
#Jerry.o: Jerry.c Defs.h Jerry.h
#	gcc -c Jerry.c
#
#JerryBoreeMain.o: JerryBoreeMain.c Defs.h Jerry.h LinkedList.h HashTable.h MultiValueHashTable.h
#	gcc -c JerryBoreeMain.c
#
#clean:
#	rm -f *.o JerryBoree