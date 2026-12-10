#ifndef SPRITES_H
#define SPRITES_H

#include "raylib.h"

typedef enum
{
    SPRITE_PLANE_YELLOW_DOWN,   // Caccia nemico giallo rivolto in basso
    SPRITE_BOMBER_BIG,          // Bombardiere nemico grande
    BACKGROUND_0,               // Tile del mare di sfondo
    MAIN_MENU_BUTTONS,          // Blocco voci del menu principale
    MAIN_MENU_CURSOR,           // Cursore selezione voce menu
    PLAYER_SPRITE_0,            // Frame 0 animazione aereo player
    PLAYER_SPRITE_1,            // Frame 1 animazione aereo player
    PLAYER_SPRITE_2,            // Frame 2 animazione aereo player
    PLANE_HUD_ICON,             // Icona aereo nell'HUD
    PLAYER_LIFE_ICON,           // Icona singola vita nell'HUD
    PLAYER_LIFE_BAR,            // Cornice barra energia nell'HUD
    LIFE_BAR_FULL,              // Singola tacca energia nell'HUD
    SCORE_TEXT,                 // Scritta SCORE nell'HUD
    PLAYER_BULLET_SPRITE,       // Proiettile del player
    ENEMY_BULLET_SPRITE,        // Proiettile nemico
    ISLAND_0,                   // Variante isola 0
    ISLAND_1,                   // Variante isola 1
    ISLAND_2,                   // Variante isola 2
    EXPLOSION_0,                // Frame 0 animazione esplosione
    EXPLOSION_1,                // Frame 1 animazione esplosione
    EXPLOSION_2,                // Frame 2 animazione esplosione
    EXPLOSION_3,                // Frame 3 animazione esplosione
    EXPLOSION_4,                // Frame 4 animazione esplosione
    EXPLOSION_5,                // Frame 5 animazione esplosione
    SPLASH_IMAGE,               // Icona splash del main menu
    SPRITE_COUNT,               // Numero totale di sprite nell'atlas
} SpriteID;

// Tabella dei rettangoli sorgente nell'atlas per ogni SpriteID
extern const Rectangle ATLAS_RECTS[SPRITE_COUNT];

/// @brief Disegna uno sprite dall'atlas nella posizione indicata
/// @param atlas Texture atlas sorgente
/// @param id Identificativo dello sprite da disegnare
/// @param pos Posizione sullo schermo
void draw_sprite(Texture2D atlas, SpriteID id, Vector2 pos);

/// @brief Disegna uno sprite dall'atlas applicando una tinta colore
/// @param atlas Texture atlas sorgente
/// @param id Identificativo dello sprite da disegnare
/// @param pos Posizione sullo schermo
/// @param color Colore di tintura applicato allo sprite
void draw_sprite_tinted(Texture2D atlas, SpriteID id, Vector2 pos, Color color);

#endif // SPRITES_H
