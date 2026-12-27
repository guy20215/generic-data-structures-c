#include <stdio.h>
#include "Jerry.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>


static char *copy_string(const char *src) {
    //returns a new copy of the string, or NULL if the allocation fails
    if (src == NULL) return NULL;
    char *dst = malloc(strlen(src) + 1);
    if (dst == NULL) return NULL;
    strcpy(dst, src);
    return dst;
}

static double roundd(double num) {
    //rounds to 2 decimal places, 1e-7 fixes values like 1.005 that are stored slightly below their real value
    double d=floor(num*100.0 +0.5+1e-7)/100.0;
    if (d==0) {
        d=0.0;
    }
    return d;
}

Planet* create_planet(double x, double y, double z,const  char *name) {
    //creates a planet with its own copy of the name
    if (name==NULL) {
        return NULL;
    }
    Planet *new_Planet = (Planet *)malloc(sizeof(Planet));
    if (new_Planet == NULL) {
        return NULL;
    }
    new_Planet->name = copy_string(name);
    if (new_Planet->name == NULL) {
        free(new_Planet);
        return NULL;
    }
    new_Planet->x = x;
    new_Planet->y = y;
    new_Planet->z = z;
    return new_Planet;
}

Origin* create_origin(Planet *planet,const  char *name) {
    //creates an origin with its own copy of the name, the planet is only referenced
    if (name==NULL|| planet==NULL) {
        return NULL;
    }
    Origin *new_Origin = (Origin *)malloc(sizeof(Origin));
    if (new_Origin == NULL) {
        return NULL;
    }
    new_Origin->name = copy_string(name);
    if (new_Origin->name == NULL) {
        free(new_Origin);
        return NULL;
    }
    new_Origin->planet = planet;
    return new_Origin;
}

PC* create_pc(double val,const char *name) {
    //creates a physical characteristic with its own copy of the name
    if (name==NULL) {
        return NULL;
    }
    PC *new_PC = (PC *)malloc(sizeof(PC));
    if (new_PC == NULL) {
        return NULL;
    }
    new_PC->name = copy_string(name);
    if (new_PC->name == NULL) {
        free(new_PC);
        return NULL;
    }
    new_PC->val = val;
    return new_PC;

}

static PhysicalCharacteristics* create_physical_characteristics(void) {
    //creates an empty array of physical characteristics
    PhysicalCharacteristics *new_physical_characteristics = (PhysicalCharacteristics *)malloc(sizeof(PhysicalCharacteristics));
    if (new_physical_characteristics == NULL) {
        return NULL;
    }
    new_physical_characteristics->pc = NULL;
    new_physical_characteristics->count = 0;
    return new_physical_characteristics;
}

Jerry* create_jerry(const char *id, int happiness, Origin *origin) {
    //creates a jerry without characteristics, the jerry takes ownership of the origin
    if (id==NULL||origin==NULL) {
        return NULL;
    }
    Jerry *new_jerry = (Jerry *)malloc(sizeof(Jerry));
    if (new_jerry == NULL) {
        return NULL;
    }
    new_jerry->id = copy_string(id);
    if (new_jerry->id == NULL) {
        free(new_jerry);
        return NULL;
    }
    new_jerry->physical_characteristics = create_physical_characteristics();
    if (new_jerry->physical_characteristics == NULL) {
        free(new_jerry->id);
        free(new_jerry);
        return NULL;
    }
    new_jerry->happiness = happiness;
    new_jerry->origin = origin;


    return new_jerry;
}

static int check_pc_index(Jerry *jerry, const char *pc_name) {
    //returns the index of the characteristic, or -1 if the jerry does not have it
    if (jerry == NULL || jerry->physical_characteristics ==NULL || pc_name == NULL || jerry->physical_characteristics->count == 0) {
        return -1;
    }
    for (int i = 0; i < jerry->physical_characteristics->count; i++) {
        if (strcmp(jerry->physical_characteristics->pc[i]->name ,pc_name) == 0) {
            return i;
        }
    }
    return -1;
}

bool check_jerry_for_pc(Jerry *jerry, const char *pc_name) {
    //checks if the jerry has a characteristic with this name
    int index =check_pc_index(jerry,pc_name);
    if (index ==-1)
        return false;
    return true;
}

status add_pc_jerry(Jerry *jerry, PC *pc) {
    //adds the characteristic to the end of the array, on success the jerry takes ownership of it
    if (jerry == NULL || jerry->physical_characteristics ==NULL || pc == NULL) {
        return failure;
    }
    //each characteristic can appear only once
    if (check_jerry_for_pc(jerry,pc->name)==true) {
        return failure;
    }
    else {
        PC **temp = realloc(jerry->physical_characteristics->pc, (jerry->physical_characteristics->count + 1) * sizeof(PC *));
        if (temp == NULL) {
            return failure;
        }

        jerry->physical_characteristics->pc = temp;
        jerry->physical_characteristics->pc[jerry->physical_characteristics->count] = pc;
        jerry->physical_characteristics->count++;
    }
    return success;
}

status delete_pc_jerry(Jerry *jerry, const char *pc_name) {
    //removes the characteristic and keeps the order of the others
    int index = check_pc_index(jerry,pc_name);
    if (index == -1) {
        return failure;
    }
    destroy_pc(jerry->physical_characteristics->pc[index]);

    for (int i =index;i<jerry->physical_characteristics->count-1;i++) {
        jerry->physical_characteristics->pc[i] = jerry->physical_characteristics->pc[i+1];
    }

    jerry->physical_characteristics->count--;

    if (jerry->physical_characteristics->count == 0) {
        free(jerry->physical_characteristics->pc);
        jerry->physical_characteristics->pc = NULL;
    }
    else {
        PC **temp = realloc(jerry->physical_characteristics->pc, (jerry->physical_characteristics->count) * sizeof(PC *));
        if (temp == NULL) {
            return failure;
        }
        jerry->physical_characteristics->pc = temp;
    }

    return success;
}

status print_planet(Planet *planet) {
    //prints the planet's name and coordinates
    if (planet == NULL) {
        return failure;
    }
    printf("Planet : %s (%.2f,%.2f,%.2f) \n",planet->name, roundd(planet->x), roundd(planet->y), roundd(planet->z));
    return success;
}

status print_jerry(Jerry *jerry) {
    //prints the jerry with its origin, planet and characteristics
    if (jerry == NULL || jerry->origin == NULL) {
        return failure;
    }
    printf("Jerry , ID - %s : \n", jerry->id);
    printf("Happiness level : %d \n", jerry->happiness);
    printf("Origin : %s \n", jerry->origin->name);
    if (print_planet(jerry->origin->planet)==failure) {
        return failure;
    }
    if (jerry->physical_characteristics == NULL||jerry->physical_characteristics->count == 0) {
        return success;
    }
    printf("Jerry's physical Characteristics available : \n");
    printf("\t");
    for (int i = 0; i < jerry->physical_characteristics->count; i++){
        printf("%s : %.2f", jerry->physical_characteristics->pc[i]->name, roundd(jerry->physical_characteristics->pc[i]->val));
        if (i< jerry->physical_characteristics->count-1) {
            printf(" , ");
        }
    }
    printf(" \n");
    return success;
}

status destroy_planet(Planet *planet) {
    //frees the planet and its name
    if (planet == NULL) {
        return failure;
    }
    free(planet->name);
    free(planet);
    return success;
}

status destroy_pc(PC *pc) {
    //frees the characteristic and its name
    if (pc == NULL) {
        return failure;
    }
    free(pc->name);
    free(pc);
    return success;
}

status destroy_origin(Origin *origin) {
    //frees the origin and its name, but not the planet
    if (origin == NULL) {
        return failure;
    }
    free(origin->name);
    free(origin);
    return success;
}

status destroy_jerry(Jerry *jerry) {
    //frees the jerry with its characteristics and origin
    if (jerry == NULL) {
        return failure;
    }
    if (jerry->physical_characteristics != NULL) {
        for (int i = 0; i < jerry->physical_characteristics->count; i++) {
            destroy_pc(jerry->physical_characteristics->pc[i]);
        }
        free(jerry->physical_characteristics->pc);
        free(jerry->physical_characteristics);
    }
    free(jerry->id);
    destroy_origin(jerry->origin);
    free(jerry);
    return success;
}