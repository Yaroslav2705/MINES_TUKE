#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "game.h"
#include "board.h"


/**
 * Change player's score.
 * Adds value of opened tile to the score.
 * If game is solved/failed then multiplies/divides the score by 2.
 */
void update_player_score(Game *game, int input_row, int input_column) {

    if (game->game_state == FAILED) {
        game->player->score /= 2;
    } else {
        game->player->score +=
                game->board->tiles[input_row][input_column].value;
    }
    if (game->game_state == SOLVED) {
        game->player->score *= 2;
    }
}


/**
 * Open neighbor Tile if value of the clue is 0.
 * Checks main and mixed directions of the opened Tile.
 */
void open_neighbour_tiles(Game *game, int row, int column) {
    assert(game != NULL);
    // iterates every possible direction of opened Tile
    for (int d_row = -1; d_row <= 1; d_row++) {
        for (int d_column = -1; d_column <= 1; d_column++) {
            int a_row = row + d_row;
            int a_column = column + d_column;
            if (a_row >= 0 && a_row < game->board->row_count && a_column >= 0
                && a_column < game->board->column_count) {
                open_tile(game, a_row, a_column);
            }
        }
    }
}


/**
 * Create and allocate pointers of a Board, Player and Game.
 * Sets Game state to PLAYING.
 * @return pointer to the Game
 */
Game *create_game() {
    Game *game = (Game *) calloc(1, sizeof(Game));
    Player *player = (Player *) calloc(1, sizeof(Player));
    game->player = player;
    game->player->score = 1;
    game->game_state = PLAYING;
    return game;
}

/**
 * Check the player's answer 
 * Continue or stopped the whole game
 */
bool play_game_again(char* vstup_od_hraca){
        if(strcmp(vstup_od_hraca, "n") == 0 || strcmp(vstup_od_hraca, "no") == 0){
                return false;
        }
        return true;
}


/**
 * Open selected Tile(s) according to input coordinates.
 * Checks if input coordinates are in the correct range if Game state is playing.
 * Can change Game state to solved or failed.
 */
#include <time.h>
#include <stdio.h>
void regenerate_without_mine(Game *game,int row,int col){
   int random_row,random_column;
    srand(time(NULL));
    while (1) {
        random_row = rand()%game->board->row_count;
        random_column =rand()%game->board->column_count;
        if (game->board->tiles[random_row][random_column]->is_mine == false) {
            game->board->tiles[random_row][random_column]->is_mine = true;
            break;
        }
    }
    game->board->tiles[row][col]->is_mine=false;
    set_tile_values(game->board);
    open_tile(game,row,col);
}

void open_tile(Game *game, int input_row, int input_column) {

    if (game->game_state != PLAYING
        || !is_input_data_correct(game->board, input_row, input_column)) {
        return;
    }

    if(game->player->score==1 && game->board->tiles[input_row][input_column]->is_mine){
         regenerate_without_mine(game,input_row,input_column);
         return;
    }
    if (game->board->tiles[input_row][input_column]->tile_state == CLOSED) {
        game->board->tiles[input_row][input_column]->tile_state = OPEN;

        if (game->board->tiles[input_row][input_column].is_mine) {
            game->game_state = FAILED;
            open_all_mines(game->board);
        }

        if (!game->board->tiles[input_row][input_column]->is_mine
            && game->board->tiles[input_row][input_column]->value == 0){

            open_neighbour_tiles(game, input_row, input_column);
        }
        if (is_game_solved(game->board)){
            game->game_state = SOLVED;
        }
        update_player_score(game, input_row, input_column);
    }
}

void mark_mine(Tile *tile, int mine_count, int mark_mines_count){
    if (tile->tile_state == CLOSED){
    	if ( tile->is_mine || mark_mines_count < mine_count){
			 tile->tile_state = MARKED;
		}
	}
}

void unmark_mine(Tile *tile){
	tile->tile_state = CLOSED;
}

void mark_or_unmark_mine(Game *game, int input_row, int input_column){
    
    if (game->game_state != PLAYING || !is_input_data_correct(game->board, input_row, input_column)) {
		return;
    }
    
	Tile *tile = game->board->tiles[input_row][input_column];
    int marked_mines_count = count_marked_mines(game->board);

	if ( tile->tile_state != OPEN ){
         if ( tile->tile_state == MARKED){
              unmark_mine(tile);
	     }
		 else{
              mark_mine(tile, game->board->mine_count, marked_mines_count);
		 }
	}
}


/**
 * Free pointers of the Player and Game.
 */
void destroy_game(Game *game) {
    assert(game != NULL);
    destroy_board(game->board);
    free(game->player);
    free(game);
}

