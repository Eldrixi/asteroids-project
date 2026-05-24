/* Controller */

/* C libraries */
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

/* SFML — provides sf::Keyboard::isKeyPressed() */
#include <SFML/Graphics.hpp>

/* asteroids */
#include "model.h"
#include "asteroids.h"

/* ── Edge-detection helper ────────────────────────────────────────────────────
 * Mirrors the original jsPrsdAndRlsd() logic, adapted for keyboard:
 *
 *   Original hardware: pin reads 0 while held, returns to 1 on release.
 *   Keyboard:          isKeyPressed() is true while held, false on release.
 *
 * Returns true exactly once per press-then-release cycle.
 * Used for one-shot actions (fire missile) to prevent rapid-fire.
 *
 * savedState[] plays the same role as the original static savedState[4]:
 * it remembers whether the key was pressed on the previous frame.         */
static bool keyPressedAndReleased(sf::Keyboard::Key key)
{
    /* One bool per key code; zero-initialised (no keys pressed) at startup. */
    static bool savedState[sf::Keyboard::KeyCount] = {};

    bool currentlyPressed = sf::Keyboard::isKeyPressed(key);

    /* True only on the held→released edge (mirrors original: savedState==0 && state==1). */
    bool result = savedState[key] && !currentlyPressed;

    savedState[key] = currentlyPressed;
    return result;
}

bool missile_fired = false;

void controls(void)
{
    /* ── Directional controls ─────────────────────────────────────────────
     * Hardware audit mapping — desktop keyboard bridged to original logic:
     *
     *   Arrow Left  → JUP logic  → Turn Left   player.v.x = -25.0
     *   Arrow Down  → JRT logic  →              player.v.y = +25.0
     *   Arrow Right → JLT logic  → Turn Right  player.v.x = +25.0
     *   Arrow Up    → JDN logic  → Thrust       player.v.y = -25.0
     *
     * Direct polling (no edge detection) so the ship responds continuously
     * while a key is held, matching expected game feel.                    */
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    {
        /* Arrow Left → JUP: Turn Left */
        player.v.x = -25.0;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
    {
        /* Arrow Down → JRT */
        player.v.y = 25.0;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    {
        /* Arrow Right → JLT: Turn Right */
        player.v.x = 25.0;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
    {
        /* Arrow Up → JDN: Thrust */
        player.v.y = -25.0;
    }

    /* ── Fire missile (edge-detected to prevent rapid-fire) ──────────────
     * Spacebar → JCR logic: fires one missile per press-then-release cycle.
     * savedState[] inside keyPressedAndReleased() enforces the debounce.   */
    if (keyPressedAndReleased(sf::Keyboard::Space))
    {
        missile_fired = true;
    }
}
