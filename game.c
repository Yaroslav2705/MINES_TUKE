#include <stdlib.h>
#include <assert.h>
#include "game.h"

void update_player_score(Game *game, int input_row, int input_column) {
    if (game->game_state == FAILED) {
        game->player->score /= 2;
    } else {
        
        Tile *tile = game->board->tiles[input_row * game->board->column_count + input_column];
        game->player->score += tile->value;
    }
    if (game->game_state == SOLVED) {
        game->player->score *= 2;
    }
}

void open_neighbour_tiles(Game *game, int row, int column) {
    assert(game != NULL);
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

Game *create_game() {
    Game *game = (Game *) calloc(1, sizeof(Game));
    Player *player = (Player *) calloc(1, sizeof(Player));
    game->player = player;
    game->player->score = 1;
    game->game_state = PLAYING;
    game->board = create_board(DEFAULT_ROW_COUNT, DEFAULT_COLUMN_COUNT, DEFAULT_MINE_COUNT); 
    return game;
}

void open_tile(Game *game, int input_row, int input_column) {
    if (game->game_state != PLAYING
        || !is_input_data_correct(game->board, input_row, input_column)) {
        return;
    }

    Tile *tile = game->board->tiles[input_row * game->board->column_count + input_column]; 
    if (tile->tile_state == CLOSED) {
        tile->tile_state = OPEN;

        if (tile->is_mine) {
            game->game_state = FAILED;
            open_all_mines(game->board);
        }

        if (!tile->is_mine && tile->value == 0) {
            open_neighbour_tiles(game, input_row, input_column);
        }
        if (is_game_solved(game->board)) {
            game->game_state = SOLVED;
        }
        update_player_score(game, input_row, input_column);
    }
}

void destroy_game(Game *game) {
    assert(game != NULL);
    destroy_board(game->board);
    free(game->player);
    free(game);
}

