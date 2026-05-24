/* Game state */

extern float elapsed_time; /* time this ship has been active */
extern int   score;        /* total score so far */
extern int   lives;        /* lives remaining */
extern bool paused;				 /* whether or not the game is paused */
extern bool gameOver;
extern bool missile_fired;
extern int numberOfMissiles;
extern int numberOfAsteroids;

extern struct ship player;
extern struct shield player_shield;

extern struct rock *asteroids; /* array of rocks / pointer to linked-list */
extern struct missile *shots;  /* array of missiles / pointer to linked-list */


extern float Dt; /* Time step for physics, updated each frame from sf::Clock */

/* Invulnerability timer — counts down after each hit/respawn so a single
 * asteroid overlap cannot drain multiple lives in consecutive frames.
 * Defined in asteroids.cpp; read/written by physics() in model.cpp.       */
extern float invulnerable_timer;
