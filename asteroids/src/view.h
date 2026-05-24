/* Asteroids View */
#pragma once

#include "model.h" /* ship, shield, missile, asteroids */

/* ── Double-buffer stubs (no-ops in the SFML build) ─────────────────────── */
void init_DBuffer(void);
void swap_DBuffer(void);

/* ── Per-entity draw helpers ─────────────────────────────────────────────── */
void drawmissiles(struct missile *list);
void drawrocks(struct asteroids *list);
void drawshield(shield player_shield);
void drawship(ship player);

/* ── Top-level render functions ──────────────────────────────────────────── */
void draw_sidebar(int score, float elapsed_time, int lives);
void draw(void);
