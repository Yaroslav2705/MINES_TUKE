#include "greatest.h"
#include "../board.h"
#include "../game.h"

TEST open_mine() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;
    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            if(game->board->tiles[row][column]->is_mine){
                open_tile(game, row, column);
            }
        }
    }
    ASSERT_EQ(FAILED, game->game_state);
    destroy_game(game);
    PASS();
}
TEST open_tile_with_bad_coordinates() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;
    open_tile(game, -1, -1);
    open_tile(game, game->board->row_count, game->board->column_count);

    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
                    ASSERT_EQ(CLOSED, game->board->tiles[row][column]->tile_state);
        }
    }
    destroy_game(game);
    PASS();
}

TEST open_first_bomb() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;
    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
           if(game->board->tiles[row][column]->is_mine){
               open_tile(game,row,column);
               ASSERT_NEQ(FAILED,game->game_state);
               destroy_game(game);
               PASS();
           }
        }
    }
    destroy_game(game);
    PASS();
}

TEST count_score_after_move() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 70);
    game->board = board;
    bool is_closed_tile_open = false;
    int score = 1;
    while (!is_closed_tile_open) {
        int row = rand() % game->board->row_count;
        int column = rand() % game->board->column_count;
        if (!game->board->tiles[row][column]->is_mine) {
            open_tile(game, row, column);
            score += game->board->tiles[row][column]->value;
            ASSERT_EQ(score, game->player->score);
            is_closed_tile_open = true;
        }
    }

    destroy_game(game);
    PASS();
}

TEST count_score_when_game_failed() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 30);
    game->board = board;
    game->player->score = 30;
    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            if (game->board->tiles[row][column]->is_mine) {
                open_tile(game, row, column);
                ASSERT_EQ(15, game->player->score);
                break;
            }
        }
    }

    destroy_game(game);
    PASS();
}

TEST continue_the_game_if_the_answer_is_y(){
    char* answer = calloc(1, sizeof(char) * 10);	
    bool expected = true;
    sprintf(answer, "%s", "y");

    ASSERT_EQ(expected, play_game_again(answer));

    free(answer);
    PASS();
}


TEST continue_the_game_if_the_answer_is_ye(){
    char* answer = calloc(1, sizeof(char) * 10);
    bool expected = true;
    sprintf(answer, "%s", "ye");

    ASSERT_EQ(expected, play_game_again(answer));

    free(answer);
    PASS();
}

TEST continue_the_game_if_the_answer_is_yes(){
    char* answer = calloc(1, sizeof(char) * 10);
    bool expected = true;
    sprintf(answer, "%s", "yes");

    ASSERT_EQ(expected, play_game_again(answer));

    free(answer);
    PASS();
}

TEST stop_the_game_if_the_answer_is_n(){
    char* answer = calloc(1, sizeof(char) * 10);
    bool expected = false;
    sprintf(answer, "%s", "n");

    ASSERT_EQ(expected, play_game_again(answer));
    
    free(answer);
    PASS();
}

TEST stop_the_game_if_the_answer_is_no(){
    char* answer = calloc(1, sizeof(char) * 10);
    bool expected = false;
    sprintf(answer, "%s", "no");

    ASSERT_EQ(expected, play_game_again(answer));

    free(answer);
    PASS();
}



TEST mark_unmark_mine_place(){
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;
    
    board->tiles[0][1]->tile_state = CLOSED;
	mark_or_unmark_mine(game, 0, 1);
    ASSERT_EQ(MARKED, board->tiles[0][1]->tile_state);

    board->tiles[0][2]->tile_state = MARKED;
	mark_or_unmark_mine(game, 0, 2);
    ASSERT_EQ(CLOSED, board->tiles[0][2]->tile_state);

    destroy_game(game);
    PASS();
}

SUITE (test_game) {
    RUN_TEST(open_mine);
    RUN_TEST(open_tile_with_bad_coordinates);
    RUN_TEST(count_score_after_move);
    RUN_TEST(count_score_when_game_failed);
    RUN_TEST(continue_the_game_if_the_answer_is_y);
    RUN_TEST(continue_the_game_if_the_answer_is_ye);
    RUN_TEST(continue_the_game_if_the_answer_is_yes);
    RUN_TEST(stop_the_game_if_the_answer_is_n);
    RUN_TEST(stop_the_game_if_the_answer_is_no);
    RUN_TEST(mark_unmark_mine_place);
    RUN_TEST(open_first_bomb);
}
