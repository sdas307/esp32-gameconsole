#include "bullet.h"
#include "spaceship.h"
#include "gamevariables.h"
#include "hardware.h"

Bullet bullet = {.active = false};

void spawnBullet(void)
{
    bullet.x = (spaceship.sprite.x + (spaceship.sprite.width/2));
    bullet.y = spaceship.sprite.y;
    bullet.speed = 3;
    bullet.active = true;
}

void drawBullet(Bullet *bullet)
{
    display.fillRect(bullet->x, bullet->y, 1, 2, WHITE);
}

void moveBullet(Bullet *bullet)
{
    bullet->y -= bullet->speed;

    if (bullet->y <= 0)
        bullet->active = false;
}

bool collideBullet(Bullet *bullet, Sprite *enemy)
{
    if(!bullet->active)
        return false;

    
    bool collision =    bullet->x < enemy->x + enemy->width &&
                        bullet->x + 1 > enemy->x &&
                        bullet->y < enemy->y + enemy->height &&
                        bullet->y + 2 > enemy->y;
    
    if(collision)
    {
        bullet->active = false;
        return true;
    }

    return false;
}