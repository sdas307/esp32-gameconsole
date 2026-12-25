#include <Adafruit_GFX.h>
#include "hardware.h"
#include "input/input.h"
#include "gamevariables.h"
#include "spaceship.h"
#include "enemy.h"
#include "bullet.h"
#include "mainmenu.h"
#include "hiscore.h"

void SpaceWarsInit(void)
{
    spaceship.sprite.x = (SCREEN_WIDTH / 2) - SPACESHIP_WIDTH;
    spaceship.sprite.y = (SCREEN_HEIGHT - SPACESHIP_HEIGHT) - 4;
    spaceship.speed = 2;
}

void SpaceWarsUpdate(void)
{
    switch (spaceWarsGameState)
    {
    case SPACEWARS_PLAY:

        drawScreenBoundary();

        // 1. Update spaceship
        spaceshipMove(&spaceship);

        // 2. Update enemies
        for (int i = 0; i < 4; i++)
        {
            enemyFlashUpdate(&JangoArmy[i]);

            drawSprite(&JangoArmy[i]);
            enemyMove(&JangoArmy[i]);
        }

        // 3. Update bullet
        if (!bullet.active)
            spawnBullet();

        if (bullet.active)
            moveBullet(&bullet);

        // 4. Detect collisions
        if (bullet.active)
        {
            for (int i = 0; i < 4; i++)
            {
                if (collideBullet(&bullet, &JangoArmy[i]))
                {
                    enemyFlash(&JangoArmy[i]);
                    spaceWarsScore += 10;
                    break;
                }
            }
        }

        // 5. Render everything
        drawSprite(&spaceship.sprite);

        for (int i = 0; i < 4; i++)
        {
            drawSprite(&JangoArmy[i]);
        }

        if (bullet.active)
            drawBullet(&bullet);

        break;

    case SPACEWARS_HI_SCORE:
        break;

    default:
        break;
    }

    // Roughly 60fps
    delay(16);
}