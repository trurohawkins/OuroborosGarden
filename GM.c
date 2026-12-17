#include "GM.h"

GameMaster GM  = {
	.level = 0,
	.curPlants = 0,
	.plantGoal = 400,
};

void testLevel() {
	debugWrite("test lvele func\n");
}

void makeMenus() {
	Player *god = addPlayer(&GM);
	god->ignorePause = true;
	addKeyControl(god, 'W', pressUp);
	addKeyControl(god, 129, pressUp);
	addKeyControl(god, 'A', pressLeft);
	addKeyControl(god, 130, pressLeft);
	addKeyControl(god, 'S', pressDown);
	addKeyControl(god, 131, pressDown);
	addKeyControl(god, 'D', pressRight);
	addKeyControl(god, 132, pressRight);
	addKeyControl(god, ' ', pressSpace);
	addKeyControl(god, '\x0D', pressSpace);
	addKeyControl(god, '\x1B', pauseGame);

	addKeyControl(god, 'P', pressEditorToggle);
	addKeyControl(god, 'C', pressEditorMake);
	addKeyControl(god, 'F', pressEditorRecipe);
	addKeyControl(god, 'R', pressEditorInspect);
	addKeyControl(god, 'X', pressEditorRemove);
	addKeyControl(god, 'M', pressEditorSave);

	Menu *startMenu = makeMenu(1, 2, 12, 5);
	setMenuSpacing(startMenu, 20, 10);
	Button *play = getButton(startMenu, 0, 1);
	nameButton(play, "play");
	play->func = &makeGarden;

	Button *exit = getButton(startMenu, 0, 0);
	nameButton(exit, "exit");
	exit->func = &exitCoreLoop;
	selectButton(startMenu, 0, 1);
	startMenu->pos[0] = 0.48f;
	startMenu->pos[1] = 0.48f;

	GM.startMenu = startMenu;

	Menu *pauseMenu = makeMenu(1, 3, 12, 5);
	setMenuSpacing(pauseMenu, 20, 10);
	play = getButton(pauseMenu, 0, 2);
	nameButton(play, "resume");
	play->func = &resumeGame;

	Button *restart = getButton(pauseMenu, 0, 1);
	nameButton(restart, "restart");
	restart->func = &restartGame;

	exit = getButton(pauseMenu, 0, 0);
	nameButton(exit, "exit");
	exit->func = &returnToMenu;

	pauseMenu->pos[0] = 0.48f; 
	pauseMenu->pos[1] = 0.3f;

	GM.pauseMenu = pauseMenu;
	GM.curMenu = startMenu;

	GM.winScreen = makeMenu(1, 1, 20, 20);
	Button *win = getButton(GM.winScreen, 0, 0);
	nameButton(win, "YOU WIN!!!");
	win->func = &loadNewLevel;
	GM.winScreen->pos[0] = 0.5;
	GM.winScreen->pos[1] = 0.5;

	makeDebugger(0.15, 0.5);
	//setDebugger(true);
	initLevels(1);
	//makeLevel("level00.bin", islandLevel);
	//makeLevel("desert.bin", islandLevel);
	makeLevel("islandNoEco01.bin", islandLevel);
	//makeLevel("test.bin", 0);
	//makeDebugger(0.5, 0.5);
	//setDebugger(true);
	/*
	//makeLevel("void.bin", 0);
	makeLevel("level00.bin", baseGardenLevel);
	makeLevel("glitchLVL.bin", baseGardenLevel);
	makeLevel("island.bin", islandLevel);
	makeLevel("lvl02.bin", baseGardenLevel);
	makeLevel("lvl01.bin", baseGardenLevel);
	*/
	GM.editor = makeEditor();
}

void renderGM() {
	if (GM.curMenu) {
		addMenu(GM.curMenu);
	}
}

void plantCount(int amnt) {
	GM.curPlants += amnt;
}

void checkPlants() {
	if (GM.won) {
		return;
	}
	if (GM.curPlants >= GM.plantGoal) {
		GM.won = true;
		// win next level!!!
		GM.level++;
		GM.curMenu = GM.winScreen;
	}
}

void loadNewLevel() {
	endGarden();
	endLevel();
	makeGarden();
	GM.curPlants = 0;
	GM.won = 0;
}

void pressUp(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor->on) {
			moveCursor(GM->editor, 0);
		} else if (GM->curMenu) {
			menuMoveCursor(GM->curMenu, 0);
		}
	}
}

void pressLeft(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor->on) {
			moveCursor(GM->editor, 1);
		} else if (GM->curMenu) {
			menuMoveCursor(GM->curMenu, 1);
		}
	}
}

void pressDown(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor->on) {
			moveCursor(GM->editor, 2);
		} else if (GM->curMenu) {
			menuMoveCursor(GM->curMenu, 2);
		}
	}
}

void pressRight(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor->on) {
			moveCursor(GM->editor, 3);
		} else if (GM->curMenu) {
			menuMoveCursor(GM->curMenu, 3);
		}
	}
}

void pressSpace(void *gm, float val) {
	if (val == 1) {
		GameMaster *GM = gm;
		if (GM->curMenu) {
			pressButton(GM->curMenu);
		} else {
			toggleGamePause();
		}
	}
}

void pauseGame(void *gm, float val) {
	if (val == 1) {
		GameMaster *GM = gm;
		if (GM->curMenu == GM->startMenu) {
			exitCoreLoop();
		} else if (GM->curMenu == NULL) {
			if (!GM->editor->on) {
				toggleGamePause();
				GM->curMenu = GM->pauseMenu;
			} else {
				setEditMode(GM->editor, false);
			}
		} else if (GM->curMenu != GM->winScreen) {
			resumeGame();
		}
		screenChanged(0, 0);
	}
}

void resumeGame() {
	toggleGamePause();
	GM.curMenu = NULL;
	screenChanged(0, 0);
}

void restartGame() {
	toggleGamePause();
	loadNewLevel();
}

void returnToMenu() {
	endGarden();
	endLevel();
	toggleGamePause();
	setLevel(-1);
	GM.curPlants = 0;
	GM.curMenu = GM.startMenu;
	screenChanged(0, 0);
}

void freeMenus() {
	deleteMenu(GM.pauseMenu);
	deleteMenu(GM.startMenu);
}

void pressEditorToggle(void *gm, float val) {
	if (val == 1) {
		GameMaster *GM = gm;
		if (GM->editor && GM->curMenu == NULL) {
			setEditMode(GM->editor, !GM->editor->on);
		}
	}
}

void pressEditorMake(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor && GM->editor->on) {
			editorSpawnForm(GM->editor);
		}
	}
}

void pressEditorRecipe(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor && GM->editor->on) {
			switchRecipe(GM->editor);
		}
	}
}

void pressEditorInspect(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor && GM->editor->on) {
			switchInspect(GM->editor);
		}
	}
}

void pressEditorRemove(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor && GM->editor->on) {
			removeInspected(GM->editor);
		}
	}
}

void pressEditorSave(void *gm, float val) {
	if (val == 1) { 
		GameMaster *GM = gm;
		if (GM->editor && GM->editor->on) {
			if (GM->editor->on) {
				writeWorld("level00.bin");
			}
		}
	}
}


