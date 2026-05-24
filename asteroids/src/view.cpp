/* Asteroids view — SFML port
 *
 * All legacy mbed / Adafruit-GFX rendering has been replaced with SFML
 * primitives drawn into the global sf::RenderWindow declared in asteroids.cpp.
 *
 * Font loading:
 *   Text is rendered with the font at "assets/font.ttf" (relative to the
 *   working directory when the binary is run).  If the file is absent the
 *   font_loaded flag stays false and every text-drawing path is skipped
 *   silently — the game continues to run without crashing.
 */

#include <SFML/Graphics.hpp>

#include <cstdio>   /* std::snprintf */

#include "asteroids.h"
#include "model.h"
#include "utils.h"

/* ── Global SFML window (defined in asteroids.cpp) ──────────────────────── */
extern sf::RenderWindow window;

/* ── Background colour ──────────────────────────────────────────────────── */
static const sf::Color background(0, 51, 102); /* Midnight Blue */

/* ── Font — loaded once, re-used every frame ─────────────────────────────
 *
 *  font_loaded  stays false when "assets/font.ttf" cannot be opened.
 *  All callers check the flag before constructing sf::Text objects so that
 *  a missing font file never causes undefined behaviour or a crash.        */
static sf::Font font;
static bool     font_loaded = false;

static void ensure_font()
{
    static bool tried = false;
    if (!tried) {
        tried       = true;
        font_loaded = font.loadFromFile("assets/font.ttf");
        /* Intentionally silent on failure: the game is still fully playable
         * without on-screen text. */
    }
}


/* ── Double-buffer stubs ─────────────────────────────────────────────────
 *
 * The hardware implementation manipulated LPC_LCD->UPBASE and a raw
 * uint16_t* framebuffer.  SFML maintains its own back-buffer; these entry
 * points are kept so that any external caller that still references them
 * continues to link, but they have nothing to do.                         */
void init_DBuffer(void) {}
void swap_DBuffer(void) {}


/* ─────────────────────────────────────────────────────────────────────────
 * draw_sidebar
 *
 * Horizontal separator bar + three text labels across the top of the window.
 * The bar is always drawn (it needs no font).  The text labels are skipped
 * gracefully when the font file could not be loaded.
 * ───────────────────────────────────────────────────────────────────────── */
void draw_sidebar(int score, float elapsed_time, int lives)
{
    ensure_font();

    /* Separator bar — replaces graphics->fillRect(0, 10, 480, 1, WHITE) */
    sf::RectangleShape bar(sf::Vector2f(480.f, 1.f));
    bar.setPosition(0.f, 10.f);
    bar.setFillColor(sf::Color::White);
    window.draw(bar);

    if (!font_loaded) return; /* no font — skip all text, don't crash */

    char buf[64];
    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(10);
    text.setFillColor(sf::Color::White);

    /* Lives — top left  (mirrors setCursor(2,2) + printf) */
    std::snprintf(buf, sizeof(buf), "Lives Remaining: %d", lives);
    text.setString(buf);
    text.setPosition(2.f, 0.f);
    window.draw(text);

    /* Time elapsed — top centre  (mirrors setCursor(199,2) + printf) */
    std::snprintf(buf, sizeof(buf), "Time Elapsed: %.1f", elapsed_time);
    text.setString(buf);
    text.setPosition(199.f, 0.f);
    window.draw(text);

    /* Score — top right  (mirrors setCursor(400,2) + printf) */
    std::snprintf(buf, sizeof(buf), "Score: %d", score);
    text.setString(buf);
    text.setPosition(400.f, 0.f);
    window.draw(text);
}


/* ─────────────────────────────────────────────────────────────────────────
 * drawmissiles
 *
 * Each missile is a filled red dot of radius 1.
 * Replaces: graphics->fillCircle(list->p.x, list->p.y, 1, RED)
 * ───────────────────────────────────────────────────────────────────────── */
void drawmissiles(struct missile *list)
{
    while (list)
    {
        sf::CircleShape dot(1.f);
        dot.setFillColor(sf::Color::Red);
        /* sf::CircleShape origin is the top-left of its bounding box,
         * so subtract the radius to centre it on the missile position. */
        dot.setPosition(list->p.x - 1.f, list->p.y - 1.f);
        window.draw(dot);
        list = list->next;
    }
}


/* ─────────────────────────────────────────────────────────────────────────
 * drawrocks
 *
 * Each asteroid is a filled white circle whose radius is rock::size.
 * Replaces: graphics->fillCircle(list->r.p.x, list->r.p.y, list->r.size, WHITE)
 * ───────────────────────────────────────────────────────────────────────── */
void drawrocks(struct asteroids *list)
{
    while (list)
    {
        float r = static_cast<float>(list->r.size);
        sf::CircleShape circle(r);
        circle.setFillColor(sf::Color::White);
        circle.setPosition(list->r.p.x - r, list->r.p.y - r);
        window.draw(circle);
        list = list->next;
    }
}


/* ─────────────────────────────────────────────────────────────────────────
 * drawshield
 *
 * An outline (no fill) circle whose stroke colour reflects shield quality:
 *   quality 3 → green, 2 → yellow, 1 → red, 0 → nothing drawn.
 *
 * Replaces: graphics->drawCircle(..., player_shield.colour)
 * ───────────────────────────────────────────────────────────────────────── */
void drawshield(shield player_shield)
{
    if (player_shield.quality == 0) return; /* shield depleted — nothing to draw */

    sf::Color colour;
    switch (player_shield.quality)
    {
        case 3:  colour = sf::Color::Green;  break;
        case 2:  colour = sf::Color::Yellow; break;
        case 1:  colour = sf::Color::Red;    break;
        default: return; /* unrecognised quality — skip silently */
    }

    float r = static_cast<float>(player_shield.size);
    sf::CircleShape ring(r);
    ring.setFillColor(sf::Color::Transparent); /* outline only */
    ring.setOutlineColor(colour);
    ring.setOutlineThickness(1.f);
    ring.setPosition(player_shield.s.x - r, player_shield.s.y - r);
    window.draw(ring);
}


/* ─────────────────────────────────────────────────────────────────────────
 * drawship
 *
 * The ship is a filled+outlined white triangle.
 *   apex  = player.p            (nose)
 *   left  = (player.p.x - 5, player.p.y + 15)
 *   right = (player.p.x + 5, player.p.y + 15)
 *
 * Replaces: graphics->drawTriangle(...) + graphics->fillTriangle(...)
 * ───────────────────────────────────────────────────────────────────────── */
void drawship(ship player)
{
    /* Base corners match the original calculations:
     *   player.p0.x = player.p.x - 5;   player.p0.y = player.p.y + 15;
     *   player.p2.x = player.p.x + 5;   player.p2.y = player.p.y + 15;  */
    const float p0x = player.p.x - 5.f,  p0y = player.p.y + 15.f;
    const float px  = player.p.x,         py  = player.p.y;
    const float p2x = player.p.x + 5.f,  p2y = player.p.y + 15.f;

    sf::ConvexShape tri;
    tri.setPointCount(3);
    tri.setPoint(0, sf::Vector2f(p0x, p0y)); /* bottom-left  */
    tri.setPoint(1, sf::Vector2f(px,  py )); /* apex / nose  */
    tri.setPoint(2, sf::Vector2f(p2x, p2y)); /* bottom-right */
    tri.setFillColor(sf::Color::White);
    tri.setOutlineColor(sf::Color::White);
    tri.setOutlineThickness(1.f);
    window.draw(tri);
}


/* ─────────────────────────────────────────────────────────────────────────
 * draw  — master render function, called once per frame from main()
 *
 * window.clear()   replaces graphics->fillScreen(background)
 * window.display() replaces swap_DBuffer()
 * ───────────────────────────────────────────────────────────────────────── */
void draw(void)
{
    window.clear(background);

    if (!gameOver)
    {
        draw_sidebar(score, elapsed_time, lives);
        drawmissiles(active);
        drawrocks(active_asteroid);
        drawshield(player_shield);
        drawship(player);
    }
    else if (paused)
    {
        ensure_font();
        if (font_loaded)
        {
            sf::Text text("Paused", font, 16);
            text.setFillColor(sf::Color::White);
            text.setPosition(240.f, 140.f);
            window.draw(text);
        }
    }
    else /* gameOver && !paused */
    {
        ensure_font();
        if (font_loaded)
        {
            sf::Text text("Game Over", font, 16);
            text.setFillColor(sf::Color::White);
            text.setPosition(210.f, 120.f);
            window.draw(text);
        }
    }

    window.display(); /* swap back-buffer → screen; replaces swap_DBuffer() */
}
