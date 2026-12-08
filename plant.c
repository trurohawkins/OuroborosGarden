#include "plant.h"
#include "grass.h"
#include "flower.h"

int plantStats = 3;
int grassStamps[4];
int flowerStamps[8];
Plant *debugPlant = 0;

void initPlants() {
	grassStamps[0] = createStamp("\u2591", "\u2591");//("\u2261");
	grassStamps[1] = createStamp("\u2592", "\u2592");
	grassStamps[2] = createStamp("\u2593", "\u2593");
	grassStamps[3] = -1;
	flowerStamps[0] = createStamp("\u26BA", 0);
	flowerStamps[1] = createStamp("\u2021", 0);
	flowerStamps[2] = createStamp("\u2BDE", 0);//#","P");
	flowerStamps[3] = createStamp("\u2B53", 0);
	flowerStamps[4] = createStamp(0, "\u26BA");
	flowerStamps[5] = createStamp(0, "\u2021");
	//\u07D0
	flowerStamps[6] = createStamp(0, "\u2BDE");//#","P");
	flowerStamps[7] = createStamp(0, "\u2B53");
	//flowerStamps[1] = createStamp("\u26B6",0);
	//flowerStamps[2] = createStamp("\u03D8", 0);//#","P");
	//flowerStamps[2] = createStamp("\u26B5", 0);//#","P");
	//flowerStamps[3] = createStamp("\u26B9", 0);
	//flowerStamps[3] = createStamp("\u047D", 0);
	/*
	flowerStamps[0] = createStamp("\U0001683D", 0);
	flowerStamps[1] = createStamp("\U00016912", 0);
	flowerStamps[2] = createStamp("\uAA51", 0);
	flowerStamps[3] = createStamp("\U0001F73E", 0);
	*/
	//flowerStamps[3] = createStamp("\U000168E6", 0);
}

void startPlants() {
	Action *action = makeAction(0, plantStatus, 0);
	Actor *actor = makeActor(0);
	addAction(actor, action);
	addActor(actor);
	int plantEvent = scheduleEvent(getDjTrack(PLANTSND), plantsAction, 0, plantsInterval);
	setRhythmCommand(plantEvent, plantRhythm, plantRhythmLen);
}

float statusInterval = 2;
float statusCounter = 0;

int plantStatus(void *data, Action *a, float delta) {
	if (statusCounter + delta >= statusInterval) {
		World *w = getWorld();
		if (w->map == 0) {
			debugWrite("no world!!!\n");
			return 0;
		}
		int healthyPlants = 0;
		int illPlants = 0;
		for (int x = 0; x < w->x; x++) {
			for (int y = 0; y < w->y; y++) {
				Cell *c = &w->map[(y*w->x)+x];
				for (int i = 0; i < FORMS_PER_CELL; i++) {
					if (c->within[i]) {
						Form *form = c->within[i];
						Nub *nub = findNub(form, PLANTNUB);
						if (nub) {
							Plant *plant = nub->data;
							if (plant-> stage > 0) {
								float *eco = getStat(form, ECO);
								if (*eco > plant->growth / 2) {
									healthyPlants++;
								} else {
									illPlants++;
								}
							}
						}
					}
				}
			}
		}
		/*
		char buff[100];
		sprintf(buff, "healthy plants: %i, ill plants: %i\n", healthyPlants, illPlants);
		debugWrite(buff);
		*/
		if (healthyPlants + illPlants > 0) {
			if (getMute(PLANTSND)) {
				//setMuteTrack(PLANTSND, false);
			}
			if (healthyPlants >= illPlants) {
				setTrackSound(PLANTSND, 0);
			} else {
				setTrackSound(PLANTSND, 1);
			}
		} else {
			if (!getMute(PLANTSND)) {
				//setMuteTrack(PLANTSND, true);
			}
		}
		statusCounter = statusInterval - (statusCounter + delta);
	} else {
		statusCounter += delta;
	}
}

Form *makePlant() {
	Form *plant = makeForm(PLANT);//0.2, 0.7, 0.5, 1, 1);
	Nub *plantNub = growNub(plant);
	plantNub->type = PLANTNUB;
	plantNub->owned = true;
	plantNub->data = calloc(1, sizeof(Plant));
	initStats(plant, plantStats);
	addStat(plant, ECO, 0);
	// affects the output of dirt patch
	addStat(plant, ROOTS, 0);
	// affects evaporation in dirt
	addStat(plant, COVER, 0);
	return plant;
}

void plantsAction(void *) {
	//debugWrite("plant action\n");
	World *w = getWorld();
	linkedList *dead = 0;
	for (int x = 0; x < w->x; x++) {
		for (int y = 0; y < w->y; y++) {
			Cell *c = &w->map[(y*w->x)+x];
			for (int i = 0; i < FORMS_PER_CELL; i++) {
				if (c->within[i]) {
					Form *plant = c->within[i];
					if (findNub(plant, PLANTNUB)) {// && plant->id != 2 && plant->id != 3) 
						if (!lifeCycle(plant)) {
							plantDie(plant);
						}
					}
				}
			}
		}
	}
	checkPlants();
}

Plant *getPlant(Form *p) {
	if (!p) {
		return 0;
	}
	Nub *plantNub = findNub(p, PLANTNUB);
	if (!plantNub) {
		return 0;
	}
	return plantNub->data;
}

bool lifeCycle(Form *plant) {
	Plant *data = getPlant(plant);
	if (!data) {
		return true;
	}
	bool gotDebug = data == debugPlant;
	data->life++;
	if (data->life % data->beat == 0) {
		// plant loses some eco
		float *eco = getStat(plant, ECO);
		if (gotDebug) {debugPrintf("plant beat %p\n", plant);}
		if (gotDebug) {debugPrintf("    starting eco %f\n", *eco);}
		//if they lose too much they die
		//if (stage < lifeTime && *eco - loss >= 0) 
		if (gotDebug) {debugPrintf("   eco loss %f\n", data->loss);}
		if (*eco - data->loss >= 0) {
			*eco -= data->loss;
		} else {
			// seeds dont die but do lose water
			if (data->stage > 0) {
				return false;
			} else {
				*eco = 0;
			}
		}
		int x = plant->pos[0];
		int y = plant->pos[1];
		Form *soil = checkSoil(x, y);
		float *soilEco = getStat(soil, ECO);
		if ((soilEco && equal(*soilEco, 0)) || !soilEco) {
			if (gotDebug) {debugPrintf("	soilEco %p: %f\n", soilEco, *soilEco);}
			//return true;
		}
		if (gotDebug) {debugPrintf("     pull: %f\n", data->pull);}
		//pulling eco from the surrounding ground
		float pull = min(data->pull, data->growth - *eco);
		if (gotDebug) {debugPrintf("     pull == %f\n", pull);}
		float gather = pullEco(x, y, pull);
		if (gather > 0) {
			if (gotDebug) {debugPrintf("   eco gather %f\n", gather);}
			*eco = clampF(*eco + gather, 0, 1);
		}
		if (gotDebug) {debugPrintf("     final eco: %f\n", *eco);}
		// if they gather enough eco they grow
		// if they are old enough
		if (gotDebug) {debugPrintf("    growth: %f. life: %d >= cycle %d\n", data->growth, data->life, data->cycle);}
		if (*eco >= data->growth && data->life >= data->cycle) {
			if (!checkStat(x, y, BLOCK)) {
				if (gotDebug) {debugPrintf(    "GROW\n");}
				if (grow(plant)) {
					data->life = 0;
					if (data->stage == 1) {
						plantCount(1);
					}
				} else {
					return false;
				}
				if  (data->stage > data->lifeTime) {
					return false;
				}
			}
		}
	}
	return true;
}

bool grow(Form *plant) {
	if (plant->id == GRASS) {
		return growGrass(plant);
	} else if (plant->id == FLOWER) {
		return growFlower(plant);
	}
}

void plantDie(void *plant) {
	Form *p = plant;
	Plant *data = getPlant(plant);
	if  (data->stage < data->lifeTime) {
		Form *flo = makeFloaty(0);
		placeForm(flo, p->pos[0], p->pos[1]);

	}
	removeForm(plant, p->pos[0], p->pos[1]);
	freeForm(plant);
	plantCount(-1);
}

int inspectPlant(Nub *nub, char *buff, int capacity) {
	if (nub) {
		Plant *p = nub->data;
		return snprintf(buff, capacity, "Plant\n  life: %i stage: %i\n  growth: %.3f\n  pull: %.3f\n  loss: %.3f\n", p->life, p->stage, p->growth, p->pull, p->loss);
	}
	return 0;
}

bool checkPlant(int x, int y, int plantType) {
	Cell *c = getCell(x, y);
	bool plant = false;
	bool dirt = false;
	bool water = false;
	if (c) {
		for (int i = 0; i < FORMS_PER_CELL; i++) {
			if (c->within[i]) {
				if (c->within[i]->id == plantType) {
					plant = true;
				}
				if (c->within[i]->id == DIRT) {
					dirt = true;
				}
				if (c->within[i]->id == WATER) {
					water = true;
				}
			}
		}
	}
	return dirt && !plant && !water;

}

void setDebugPlant(Plant *plant) {
	debugPlant = plant;
}


#include "grass.c"
#include "flower.c"
