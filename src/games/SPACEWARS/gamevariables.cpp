#include "gamevariables.h"
#include "hardware.h"
#include "input/input.h"
#include "../../assets/games/spacewars/spacewars_sprites.h"

SPACEWARS_GAME_STATE spaceWarsGameState;

float bottomPadding = SCREEN_HEIGHT - 4; // At Spaceship's y=0

int16_t spaceWarsgameSpeed = 5;
unsigned long spaceWarsLastUpdate = 0;

uint16_t spaceWarsScore = 0;
char spaceWarsScoreText[10];

static unsigned long lastFlash = 0;
static bool visible = true;

void drawScreenBoundary(void)
{
    display.drawRect(0, 0, 128, 64, WHITE);
}

bool isSpriteVisible()
{
    return ((millis() / 300) % 2 == 0);
}

void drawSprite(const Sprite *sprite)
{
    // If sprite is flasing -> flashSprite() handles
    // If sprite is not visible, simply return
    if (sprite->flashing && !isSpriteVisible())
        return;

    display.drawBitmap(sprite->x, sprite->y, sprite->sprites[sprite->spriteIndex], sprite->width, sprite->height, WHITE);
}

void flashSprite(const Sprite *sprite)
{
    if (!visible)
        return;

    display.drawBitmap(sprite->x, sprite->y, sprite->sprites[sprite->spriteIndex], sprite->width, sprite->height, WHITE);

    display.display();
}

void spriteUpdate(Sprite *sprite, uint16_t duration)
{
    if (sprite->spriteCount > 1)
    {
        unsigned long currentTime = millis();

        if ((currentTime - sprite->lastFrameTime) >= duration)
        {
            sprite->spriteIndex++;
            sprite->lastFrameTime = currentTime;
        }

        if (sprite->spriteIndex >= sprite->spriteCount)
            sprite->spriteIndex = 0;
    }
}