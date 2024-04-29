#ifndef MINES_GAME_H
#define MINES_GAME_H
#include "hof.h"
#include "board.h"

typedef enum  {
    FAILED,
    PLAYING,
    SOLVED,
} GameState;

typedef struct {
    Board *board;          /* Struct of the play field */
    Player *player;        /* Struct of user who is playing the Game */
    GameState game_state;  /* Enum for status of the Game */
} Game;

Game *create_game();
void open_tile(Game *game, int input_row, int input_column);
void mark_or_unmark_mine( Game *game, int input_row, int input_column);
void mark_mine(Tile *tile, int mine_count, int marked_mines_count);
void unmark_mine(Tile *tile);

void destroy_game(Game *game);
bool play_game_again(char* vstup_od_hraca);

#endif //MINES_GAME_H
