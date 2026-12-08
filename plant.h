#pragma once
#include "GM.h"

typedef struct {
	int life;//counter
	int beat;//how often we do growing operations
	int cycle;//how much before we grow to next stage

	int stage;
	int lifeTime;// how many stages until death

	float growth;
	float pull;
	float loss;

	int type;//used for multiple sprites
} Plant;


void initPlants();
void startPlants();
Plant *getPlant(Form *p);
void plantsAction(void *);
int plantStatus(void *data, Action *a, float delta);
Form *makePlant();
bool lifeCycle(Form *plant);
bool grow(Form *plant);
void plantDie(void *plant);

int inspectPlant(Nub *nub, char *buff, int capacity);
bool checkPlant(int x, int y, int plantType);
void setDebugPlant(Plant *plant);
