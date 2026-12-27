#ifndef ENEMY_H
#define ENEMY_H

#include "gamevariables.h"

/**
 * Update enemy position (x value).
 * Ensures enemy statys inside the screen.
 @param enemy Enemy to update
 */
void enemyMove(Sprite *enemy);

// Flash sprites on screen
void enemyFlash(Sprite *enemy);

// Update bool flashing based on time elapsed
void enemyFlashUpdate(Sprite *enemy);

// Array of Jangos
extern Sprite JangoArmy[];

#endif