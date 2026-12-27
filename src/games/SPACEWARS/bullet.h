#ifndef BULLET_H
#define BULLET_H

#include <stdint.h>
#include "enemy.h"

// Bullet object
typedef struct Bullet
{
    int16_t x;

    int16_t y;

    int8_t speed;

    bool active;
    
} Bullet;

extern Bullet bullet;

void spawnBullet(void);

// Draws bullet on screen
void drawBullet(Bullet *bullet);

// Moves bullet through space
void moveBullet(Bullet *bullet);

// Returns true when bullet collides with enemy
bool collideBullet(Bullet *bullet, Sprite *enemy);

#endif