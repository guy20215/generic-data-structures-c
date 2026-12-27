#include <stdio.h>
#include "Jerry.h"
#include "Defs.h"
#include "HashTable.h"
#include "LinkedList.h"
#include "MultiValueHashTable.h"


//region callback functions for the data structures: copy, free, print, compare and hash

static Element copyKey(Element key) {
    //returns a deep copy of the key
    if (key == NULL) {
        return NULL;
    }
    char *str = (char *) key;
    char *copy = (char *) malloc(strlen(str) + 1);

    if (copy==NULL) {
        return NULL;
    }

    strcpy(copy,str);
    return copy;
}

//frees a key that was created by copyKey
static status freekeyFunc(Element key) {
    if (key == NULL) {
        return failure;
    }
    free(key);
    return success;
}

//prints the key
static status printkeyFunc(Element key) {
    if (key == NULL) {
        return failure;
    }
    printf("%s : \n", (char *)key);
    return success;
}

//compares two keys by their text
static bool equalkeyFunc(Element key1,Element key2) {
    if (key1 == NULL || key2 == NULL) {
        return false;
    }
    return strcmp((char *)key1, (char *)key2) ==0;
}

//returns the same pointer, because jerries and planets are shared and not copied
static Element copyvalueFunc(Element val) {
    return val;
}

//frees a jerry, used only by jerryLL which owns the jerries
static status freejer(Element jer) {
    if (jer == NULL) {
        return failure;
    }
    return destroy_jerry((Jerry *) jer);

}

//frees a planet, used only by planetLL which owns the planets
static status freepl(Element pl) {
    if (pl == NULL) {
        return failure;
    }
    return destroy_planet((Planet *) pl);
}

//does nothing: jerryHT and pcMVHT only point to jerries that jerryLL owns, freeing here would cause a double free
static status justfree(Element el) {
       if (el == NULL) {
        return failure;
    }
    return success;
}

//prints a jerry
static status printjer(Element jer) {
    if (jer == NULL) {
        return failure;
    }
    return print_jerry((Jerry *)jer);
}

//prints a planet
static status printpl(Element pl) {
    if (pl == NULL) {
        return failure;
    }
    return print_planet((Planet *)pl);
}

//compares two jerries by their id
static bool equaljer(Element jer1,Element jer2) {
    if (jer1 == NULL || jer2 == NULL) {
        return false;
    }
    Jerry *j1 = (Jerry *) jer1;
    Jerry *j2 = (Jerry *) jer2;
    return strcmp(j1->id,j2->id) ==0 ;
}

//checks if the planet has the given name
static bool equalpl(Element pl1,Element plname) {
    if (pl1 == NULL || plname == NULL) {
        return false;
    }
    Planet *p1 = (Planet *) pl1;
    char *name = (char *) plname;
    return strcmp(p1->name,name) == 0 ;
}

//returns the sum of the character codes, unsigned char keeps it non negative
static int TransformIntoNumberFunc(Element val) {
    if (val == NULL) {
        return 0;
    }
    int sum=0;
    char *str =(char *)val;
    for (int i =0;str[i]!='\0';i++) {
        sum=sum+(unsigned char)str[i];
    }
    return sum;
}

//endregion


static void cleandata(LinkedList plLL,LinkedList jerLL,hashTable jerHT, MultiValueHashTable pcMVHT){
    //destroys all the data structures
    //the tables are destroyed before jerryLL, because they point to the jerries that it frees
    if (pcMVHT != NULL) {
        destroyMultiValueHashTable(pcMVHT);
    }
    if (jerHT != NULL) {
        destroyHashTable(jerHT);
    }
    if (jerLL != NULL) {
        destroyList(jerLL);
    }
    if (plLL != NULL) {
        destroyList(plLL);
    }
}

static void menu_print(void) {
    //prints the main menu
    printf("Welcome Rick, what are your Jerry's needs today ? \n");
    printf("1 : Take this Jerry away from me \n");
    printf("2 : I think I remember something about my Jerry \n");
    printf("3 : Oh wait. That can't be right \n");
    printf("4 : I guess I will take back my Jerry now \n");
    printf("5 : I can't find my Jerry. Just give me a similar one \n");
    printf("6 : I lost a bet. Give me your saddest Jerry \n");
    printf("7 : Show me what you got \n");
    printf("8 : Let the Jerries play \n");
    printf("9 : I had enough. Close this place \n");

}

static void info_menu(void) {
    //prints the info menu
    printf("What information do you want to know ? \n");
    printf("1 : All Jerries \n");
    printf("2 : All Jerries by physical characteristics \n");
    printf("3 : All known planets \n");
}

static void fun_menu(void) {
    //prints the activities menu
    printf("What activity do you want the Jerries to partake in ? \n");
    printf("1 : Interact with fake Beth \n");
    printf("2 : Play golf \n");
    printf("3 : Adjust the picture settings on the TV \n");
}

static int memory_problem(FILE *file, LinkedList plLL,LinkedList jerLL,hashTable jerHT, MultiValueHashTable pcMVHT){
    //reports a memory problem, frees everything and returns the exit code
    printf("A memory problem has been detected in the program \n");
    if (file!=NULL) {
        fclose(file);
    }
    cleandata( plLL, jerLL, jerHT, pcMVHT);
    return 1;
}

static int file_problem(FILE *file, LinkedList plLL,LinkedList jerLL,hashTable jerHT, MultiValueHashTable pcMVHT){
    //reports an invalid configuration file, frees everything and returns the exit code
    printf("The configuration file is not valid \n");
    if (file!=NULL) {
        fclose(file);
    }
    cleandata( plLL, jerLL, jerHT, pcMVHT);
    return 1;
}

int main(int argc, char *argv[]) {

    if (argc !=3) {
        //expects two arguments: the number of planets and the path of the configuration file
        return 1;
    }

    int numberOfPlanets=atoi(argv[1]);
    char *configurationFile=argv[2];

    //jerryLL and planetLL own the objects, the tables give fast access by id and by characteristic
    //101 buckets: a prime number helps to spread the keys evenly, and the size fits a small daycare
    hashTable jerryHT=createHashTable(copyKey,freekeyFunc, printkeyFunc, copyvalueFunc, justfree, printjer, equalkeyFunc, TransformIntoNumberFunc, 101);
    LinkedList jerryLL=createLinkedList(copyvalueFunc, freejer, printjer, equaljer);
    LinkedList planetLL=createLinkedList(copyvalueFunc, freepl, printpl, equalpl);
    MultiValueHashTable pcMVHT=createMultiValueHashTable(copyKey,freekeyFunc, printkeyFunc, copyvalueFunc, justfree, printjer, equalkeyFunc,equaljer, TransformIntoNumberFunc, 101);

    if (jerryHT==NULL || jerryLL==NULL || planetLL == NULL || pcMVHT ==NULL) {
        return memory_problem(NULL,planetLL,jerryLL,jerryHT, pcMVHT);
    }

    //reads the planets and the jerries from the configuration file
    FILE *file =fopen(configurationFile,"r");
    if (file==NULL) {
        cleandata( planetLL, jerryLL, jerryHT, pcMVHT);
        return 1;
    }
    //the configuration file is assumed to be valid, so only basic checks are done
    char line[303];
    //up to 300 characters, \r\n and \0

    //skips the "Planets" title
    fgets(line, sizeof(line), file);
    //each line is one planet: name,x,y,z
    for (int i = 0; i < numberOfPlanets; i++) {
        if (fgets(line, sizeof(line), file)==NULL) {
            return file_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
        }
        line [strcspn(line, "\r\n")]='\0';
        char *planet_name= strtok(line,",");
        char *x_str = strtok(NULL,",");
        char *y_str = strtok(NULL,",");
        char *z_str = strtok(NULL,",");
        if (planet_name==NULL || x_str==NULL || y_str==NULL || z_str==NULL) {
            return file_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
        }
        double x = atof(x_str);
        double y = atof(y_str);
        double z = atof(z_str);
        Planet *pl1 =create_planet(x,y,z,planet_name);
        if (pl1==NULL) {
            return memory_problem(file,planetLL,jerryLL,jerryHT, pcMVHT);
        }
        if (appendNode(planetLL,pl1) == failure) {
            destroy_planet(pl1);
            return memory_problem(file,planetLL,jerryLL,jerryHT, pcMVHT);
        }
    }


    //skips the "Jerries" title
    fgets(line, sizeof(line), file);
    //the last jerry that was read, the characteristics after it belong to it
    Jerry *cur_jer =NULL;
    while (fgets(line,sizeof(line),file) != NULL) {
        //removes the end of the line
        line[strcspn(line, "\r\n")]='\0';
        //a line that starts with a tab is a characteristic: name:value
        if (line[0] == '\t') {
            char *name_pc= strtok(line+1,":");
            double val = atof(strtok(NULL,":"));
            PC *pc = create_pc(val,name_pc);
            if (pc==NULL) {
                return memory_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
            }
            if (add_pc_jerry(cur_jer,pc)== failure) {
                destroy_pc(pc);
                return memory_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
            }


            if (addToMultiValueHashTable(pcMVHT, pc->name,cur_jer)== failure) {
                return memory_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
            }
        }
        else {
            //any other line is a new jerry: id,dimension,planet,happiness
            char *id= strtok(line,",");
            char *dimension_name = strtok(NULL,",");
            char *planet_name = strtok(NULL,",");
            int happiness = atoi(strtok(NULL,","));

            Planet *planet=searchByKeyInList(planetLL,planet_name);
            if (planet==NULL) {
                return file_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
            }

            Origin *origin= create_origin(planet, dimension_name);
            if (origin==NULL) {
                return memory_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
            }

            Jerry *jer1 = create_jerry(id,happiness,origin);
            if (jer1==NULL) {
                destroy_origin(origin);
                return memory_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
            }

            if (appendNode(jerryLL,jer1)==failure) {
                destroy_jerry(jer1);
                return memory_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
            }
            if (addToHashTable(jerryHT,jer1->id,jer1)==failure) {
                return memory_problem(file,planetLL,jerryLL,jerryHT,pcMVHT);
            }
            cur_jer=jer1;
        }

    }
    fclose(file);


    //up to 300 characters and \0
    char input[301];
    int ind=1;
    //shows the menu until the user chooses to exit or the input ends
    while (ind==1) {
        menu_print();
        if (scanf("%300s", input) != 1) {
            break;
            //end of input, continue to the normal cleanup
        }

        if (strlen(input) !=1 || input[0]<'1' || input[0]>'9') {
            //the choice must be a single digit between 1 and 9
            printf("Rick this option is not known to the daycare ! \n");
            continue;
        }

        switch (input[0]) {
            //add a new jerry
            case '1':{
                printf("What is your Jerry's ID ? \n");
                char id_jerry_add[301];
                scanf("%300s",id_jerry_add);
                if (lookupInHashTable(jerryHT,id_jerry_add)!=NULL) {
                    printf("Rick did you forgot ? you already left him here ! \n");
                    continue;
                }
                printf("What planet is your Jerry from ? \n");
                char planet_of_jerry[301];
                scanf("%300s",planet_of_jerry);
                Planet *p=searchByKeyInList(planetLL,planet_of_jerry);
                if (p == NULL) {
                    printf("%s is not a known planet ! \n", planet_of_jerry);
                    continue;
                }
                printf("What is your Jerry's dimension ? \n");
                char dimension_of_jerry[301];
                scanf("%300s",dimension_of_jerry);
                Origin *origin= create_origin(p,dimension_of_jerry);
                if (origin==NULL) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }

                printf("How happy is your Jerry now ? \n");
                char happy_of_jerry[301];
                scanf("%300s",happy_of_jerry);

                Jerry *new_one = create_jerry(id_jerry_add, atoi(happy_of_jerry), origin);
                if (new_one==NULL) {
                    destroy_origin(origin);
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (appendNode(jerryLL,new_one)==failure) {
                    destroy_jerry(new_one);
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (addToHashTable(jerryHT,id_jerry_add,new_one)==failure) {
                    deleteNode(jerryLL,new_one);
                    //the result is not checked, the program already exits with an error
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }

                if (print_jerry(new_one)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                break;
            }

            //add a characteristic to a jerry
            case '2': {
                printf("What is your Jerry's ID ? \n");
                char id_jerry_add_pc[301];
                scanf("%300s",id_jerry_add_pc);
                Jerry *jer_add_pc = lookupInHashTable(jerryHT,id_jerry_add_pc);
                if (lookupInHashTable(jerryHT,id_jerry_add_pc)==NULL) {
                    printf("Rick this Jerry is not in the daycare ! \n");
                    continue;
                }

                printf("What physical characteristic can you add to Jerry - %s ? \n",id_jerry_add_pc);
                char name_add_pc[301];
                scanf("%300s",name_add_pc);
                if (check_jerry_for_pc(jer_add_pc,name_add_pc)==true) {
                    printf("The information about his %s already available to the daycare ! \n",name_add_pc);
                    continue;
                }


                printf("What is the value of his %s ? \n",name_add_pc);
                char value_add_pc[301];
                scanf("%300s",value_add_pc);
                PC *pc =create_pc(atof(value_add_pc),name_add_pc);
                if (pc==NULL) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (add_pc_jerry(jer_add_pc,pc)==failure) {
                    destroy_pc(pc);
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (addToMultiValueHashTable(pcMVHT,pc->name,jer_add_pc)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                //prints all the jerries that have this characteristic
                if (displayMultiValueHashElementsByKey(pcMVHT,name_add_pc)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                break;
            }

            //remove a characteristic from a jerry
            case '3': {
                printf("What is your Jerry's ID ? \n");
                char id_jerry_remove_pc[301];
                scanf("%300s",id_jerry_remove_pc);
                Jerry *jer_remove_pc = lookupInHashTable(jerryHT,id_jerry_remove_pc);
                if (lookupInHashTable(jerryHT,id_jerry_remove_pc)==NULL) {
                    printf("Rick this Jerry is not in the daycare ! \n");
                    continue;
                }

                printf("What physical characteristic do you want to remove from Jerry - %s ? \n",id_jerry_remove_pc);
                char name_remove_pc[301];
                scanf("%300s",name_remove_pc);
                if (check_jerry_for_pc(jer_remove_pc,name_remove_pc)==false) {
                    printf("The information about his %s not available to the daycare ! \n",name_remove_pc);
                    continue;
                }

                if (removeFromMultiValueHashTable(pcMVHT, name_remove_pc,jer_remove_pc)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (delete_pc_jerry(jer_remove_pc, name_remove_pc)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (print_jerry(jer_remove_pc)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                break;
            }

            //take back a jerry by id
            case '4': {
                printf("What is your Jerry's ID ? \n");
                char id_jerry_remove[301];
                scanf("%300s",id_jerry_remove);
                Jerry *jer_remove = lookupInHashTable(jerryHT,id_jerry_remove);
                if (jer_remove==NULL) {
                    printf("Rick this Jerry is not in the daycare ! \n");
                    continue;
                }
                for (int i =0; i<jer_remove->physical_characteristics->count; i++) {
                    if (removeFromMultiValueHashTable(pcMVHT,jer_remove->physical_characteristics->pc[i]->name,jer_remove)==failure) {
                        return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                    }
                }
                if (removeFromHashTable(jerryHT, id_jerry_remove)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (deleteNode(jerryLL,jer_remove)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
                break;
            }

            //take the jerry with the closest value of a characteristic
            case '5': {
                printf("What do you remember about your Jerry ? \n");
                char pc_jerry_name[301];
                scanf("%300s",pc_jerry_name);
                LinkedList LL=lookupInMultiValueHashTable(pcMVHT, pc_jerry_name);
                if (LL==NULL) {
                    printf("Rick we can not help you - we do not know any Jerry's %s ! \n",pc_jerry_name);
                    continue;
                }
                printf("What do you remember about the value of his %s ? \n",pc_jerry_name);
                char pc_jerry_val[301];
                scanf("%300s",pc_jerry_val);
                double val_to_comp=atof(pc_jerry_val);

                //the first jerry wins a tie
                Jerry *jer_remove_pc =NULL;
                double best_diff=0;
                for (int i =1; i<=getLengthList(LL);i++) {
                    Jerry *cur_jer = (Jerry *) getDataByIndex(LL,i);
                    for (int k=0; k<cur_jer->physical_characteristics->count; k++) {
                        if (strcmp(cur_jer->physical_characteristics->pc[k]->name,pc_jerry_name)==0) {
                            double diff =cur_jer->physical_characteristics->pc[k]->val-val_to_comp;
                            if (diff<0) {
                                diff=-diff;
                            }
                            if (jer_remove_pc==NULL|| diff<best_diff) {
                                jer_remove_pc=cur_jer;
                                best_diff=diff;
                            }
                        }
                    }
                }

                printf("Rick this is the most suitable Jerry we found : \n");
                //prints the chosen jerry and then removes him from all the data structures
                if (print_jerry(jer_remove_pc)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                for (int i =0; i<jer_remove_pc->physical_characteristics->count; i++) {
                    if (removeFromMultiValueHashTable(pcMVHT,jer_remove_pc->physical_characteristics->pc[i]->name,jer_remove_pc)==failure) {
                        return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                    }
                }
                if (removeFromHashTable(jerryHT, jer_remove_pc->id)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (deleteNode(jerryLL,jer_remove_pc)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
                break;
            }

            //take the saddest jerry
            case '6': {
                int len =getLengthList(jerryLL);
                if (len ==0) {
                    printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                    continue;
                }
                //the first jerry wins a tie
                Jerry *sad_jer =NULL;
                for (int i=1; i<=len;i++) {
                    Jerry *cur_jer = (Jerry *) getDataByIndex(jerryLL,i);
                    if (sad_jer==NULL || cur_jer->happiness<sad_jer->happiness) {
                        sad_jer=cur_jer;
                    }
                }
                printf("Rick this is the most suitable Jerry we found : \n");
                if (print_jerry(sad_jer)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                for (int i =0; i<sad_jer->physical_characteristics->count; i++) {
                    if (removeFromMultiValueHashTable(pcMVHT,sad_jer->physical_characteristics->pc[i]->name,sad_jer)==failure) {
                        return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                    }
                }
                if (removeFromHashTable(jerryHT, sad_jer->id)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                if (deleteNode(jerryLL,sad_jer)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
                break;
            }

            //print information
            case '7': {
                info_menu();
                char info_choice[301];
                scanf("%300s",info_choice);
                if (strlen(info_choice)!=1) {
                    printf("Rick this option is not known to the daycare ! \n");
                    continue;
                }

                switch (info_choice[0]) {

                    case '1':{
                        if (getLengthList(jerryLL)==0) {
                            printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                            break;
                        }
                        if (displayList(jerryLL)==failure) {
                            return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                        }
                        break;
                    }
                    case '2': {
                        printf("What physical characteristics ? \n");
                        char pc_name[301];
                        scanf("%300s",pc_name);
                        if (lookupInMultiValueHashTable(pcMVHT,pc_name)==NULL) {
                            printf("Rick we can not help you - we do not know any Jerry's %s ! \n",pc_name);
                            break;
                        }
                        if (displayMultiValueHashElementsByKey(pcMVHT,pc_name)==failure) {
                            return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                        }
                        break;
                    }
                    case '3': {
                        if (displayList(planetLL)==failure) {
                            return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                        }
                        break;
                    }
                    default: {
                        printf("Rick this option is not known to the daycare ! \n");
                        break;
                    }

                }
                break;
            }

            //do an activity with all the jerries
            case '8': {
                int len =getLengthList(jerryLL);
                if (len ==0) {
                    printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                    continue;
                }
                fun_menu();
                char fun_choice[301];
                scanf("%300s",fun_choice);
                if (strlen(fun_choice) !=1) {
                    printf("Rick this option is not known to the daycare ! \n");
                    continue;
                }

                switch (fun_choice[0]) {
                    //fake Beth: +15 if the happiness is at least 20, otherwise -5
                    case '1':
                        for (int i=1; i<=len;i++) {
                            Jerry *cur_jer = (Jerry *) getDataByIndex(jerryLL,i);
                            if (cur_jer->happiness>=20) {
                                cur_jer->happiness+=15;
                            }
                            else {
                                cur_jer->happiness-=5;
                            }
                        }
                        break;

                    //golf: +10 if the happiness is at least 50, otherwise -10
                    case '2':
                        for (int i=1; i<=len;i++) {
                            Jerry *cur_jer = (Jerry *) getDataByIndex(jerryLL,i);
                            if (cur_jer->happiness>=50) {
                                cur_jer->happiness+=10;
                            }
                            else {
                                cur_jer->happiness-=10;
                            }
                        }
                        break;

                    case '3':
                        //TV: +20 to everyone
                        for (int i=1; i<=len;i++) {
                            Jerry *cur_jer = (Jerry *) getDataByIndex(jerryLL,i);
                            cur_jer->happiness+=20;
                        }
                        break;

                    default:
                        printf("Rick this option is not known to the daycare ! \n");
                        continue;
                }

                //keeps the happiness between 0 and 100
                for (int i=1; i<=len;i++) {
                    Jerry *cur_jer = (Jerry *) getDataByIndex(jerryLL,i);
                    if (cur_jer->happiness>100) {
                        cur_jer->happiness=100;
                    }
                    if (cur_jer->happiness<0) {
                        cur_jer->happiness=0;
                    }
                }

                printf("The activity is now over ! \n");
                if (displayList(jerryLL)==failure) {
                    return memory_problem(NULL,planetLL,jerryLL,jerryHT,pcMVHT);
                }
                break;
            }

            //exit
            case '9':
                ind=0;
                break;

        }


    }


    cleandata( planetLL, jerryLL, jerryHT, pcMVHT);
    printf("The daycare is now clean and close ! \n");
    return 0;
}