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

/* ── Physics constants ────────────────────────────────────────────────────
 * ROTATION_SPEED  radians/second for continuous heading adjustment.
 * THRUST          pixels/second² of forward acceleration while Up is held. */
static const float ROTATION_SPEED = 2.5f;   /* ≈ 143 °/s  */
static const float THRUST         = 150.0f;  /* px / s²    */

void controls(void)
{
    /* ── Rotation — Left / Right smoothly spin the ship ──────────────────
     * heading=0 → nose pointing up (−Y).  Positive heading is clockwise.
     * Both keys can be checked independently (no else-if) so rotating and
     * thrusting at the same time works naturally.
     * Dt is the per-frame timestep (extern float from asteroids.h).       */
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        player.heading -= ROTATION_SPEED * Dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        player.heading += ROTATION_SPEED * Dt;

    /* ── Thrust — Up arrow adds velocity in the direction the nose points ─
     * heading=0 → sin(0)=0, −cos(0)=−1 → thrust straight up (−Y). ✓
     * Velocity accumulates across frames; friction in move_ship() ensures
     * it decays naturally when the engine is off.                          */
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
    {
        player.v.x += sinf(player.heading) * THRUST * Dt;
        player.v.y -= cosf(player.heading) * THRUST * Dt;
    }

    /* ── Hyperspace — Down arrow teleports the ship to a random location ──
     * Classic Asteroids mechanic: instant warp to a random screen position.
     * Edge-detected so one press = one jump (no continuous triggering).
     * Risk: you may reappear inside an asteroid — same as the original.   */
    if (keyPressedAndReleased(sf::Keyboard::Down))
    {
        player.p.x = 30.0f  + static_cast<float>(rand() % 420);
        player.p.y = 20.0f  + static_cast<float>(rand() % 236);
        /* Velocity is intentionally preserved so momentum carries through
         * the jump, matching the 1979 cabinet behaviour.                  */
    }

    /* ── Fire missile (edge-detected to prevent rapid-fire) ──────────────
     * Spacebar fires one missile per press-then-release cycle.            */
    if (keyPressedAndReleased(sf::Keyboard::Space))
        missile_fired = true;
}
