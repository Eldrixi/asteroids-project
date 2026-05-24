/* Asteroids
    Sample solution for assignment
    Semester 2 -- Small Embedded Systems
    Dr Alun Moon
    Ported to Linux / SFML
*/

#include <SFML/Graphics.hpp>

#include "model.h"
#include "view.h"
#include "controller.h"
#include "asteroids.h"

/* ── Game state ──────────────────────────────────────────────────────────────
   Extern declarations for all of these live in asteroids.h so that
   model.cpp, view.cpp, and controller.cpp can share them.              */
float elapsed_time = 0.f;
int   score        = 0;
int   lives        = 5;
bool  gameOver     = false;
bool  paused       = false;

struct ship   player;
struct shield player_shield;

/* Physics timestep — updated from sf::Clock each frame, then read by
   physics() in model.cpp via the extern const float Dt declaration in
   asteroids.h.  Non-const here so this TU can write it; other TUs only
   read it through the const extern.                                    */
float Dt = 0.01f;

/* Seconds of post-hit spawn protection remaining.  Set to 2.0 after any
 * collision event; physics() ignores ship_collision() while > 0.          */
float invulnerable_timer = 0.0f;

/* SFML window at file scope so view.cpp can access it via
   'extern sf::RenderWindow window;' once that file is ported.          */
sf::RenderWindow window;

int main()
{
    window.create(sf::VideoMode(480, 272), "Asteroids");
    window.setFramerateLimit(60);

    /* ── One-time game initialisation ───────────────────────────────────── */
    initialise_missile_list();
    initialise_asteroid_list();
    player = initialise_player();

    sf::Clock clock;

    /* ── Main game loop ──────────────────────────────────────────────────── */
    while (window.isOpen())
    {
        /* Events ---------------------------------------------------------- */
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        /* Delta time ------------------------------------------------------- */
        Dt = clock.restart().asSeconds();
        /* Cap at 50 ms: prevents the physics spiral-of-death if the window
           is dragged, minimised, or the OS steals focus for a long slice.  */
        if (Dt > 0.05f) Dt = 0.05f;

        /* Update ---------------------------------------------------------- */
        controls();  /* poll input, update player velocity / missile_fired  */
        physics();   /* move entities, detect collisions — reads global Dt  */

        if (lives > 0 && !paused && !gameOver)
        {
            elapsed_time += Dt;
            score = static_cast<int>(elapsed_time);
        }

        /* Render ---------------------------------------------------------- */
        draw();
    }

    return 0;
}
