#ifndef JERRY_H
#define JERRY_H

#include "Defs.h"


//PC = physical characteristic
typedef struct {double x;double y;double z;char *name;} Planet;

typedef struct {Planet *planet;char *name;} Origin ;

typedef struct {double val;char *name;} PC ;

typedef struct {int count;PC **pc;} PhysicalCharacteristics ;

typedef struct {char *id;int happiness;Origin *origin;PhysicalCharacteristics *physical_characteristics;} Jerry ;

//operations
bool check_jerry_for_pc(Jerry *jerry, const char *pc_name);

status add_pc_jerry(Jerry *jerry, PC *pc);

status delete_pc_jerry(Jerry *jerry, const char *pc_name);

status print_jerry(Jerry *jerry);

status print_planet(Planet *planet);

//create
Planet* create_planet(double x, double y, double z,const  char *name);
Origin* create_origin(Planet *planet,const char *name);
PC* create_pc(double val,const char *name);
Jerry* create_jerry(const char *id, int happiness, Origin *origin);

//destroy
status destroy_planet(Planet *planet);
status destroy_pc(PC *pc);
status destroy_origin(Origin *origin);//does not destroy the planet, it is shared between jerries
status destroy_jerry(Jerry *jerry);


#endif