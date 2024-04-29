#include "greatest.h"
#include "../board.h"
#include "../game.h"


TEST verify_with_high_coordinates() {
    Board *board = create_board(10, 10, 5);
    ASSERT_FALSE(is_input_data_correct(board, 6, 11));
    PASS();
}

TEST verify_with_low_coordinates() {
    Board *board = create_board(10, 10, 5);
    ASSERT_FALSE(is_input_data_correct(board, -1, 4));
    PASS();
}

TEST verify_with_correct_coordinates() {
    Board *board = create_board(10, 10, 5);
    ASSERT(is_input_data_correct(board, 0, 9));
    PASS();
}

TEST is_game_solved_at_the_start() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;

    bool is_solved = is_game_solved(game->board);
    ASSERT_FALSE(is_solved);
    destroy_game(game);
    PASS();
}

TEST is_game_solved_if_solved() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;

    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            if (!game->board->tiles[row][column].is_mine) {
                open_tile(game, row, column);
            }
        }
    }
    ASSERT(is_game_solved(game->board));
    destroy_game(game);
    PASS();
}

TEST open_mines_after_win() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;

    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            if (!game->board->tiles[row][column].is_mine) {
                open_tile(game, row, column);
            }
        }
    }
    open_all_mines(game->board);
    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            if (game->board->tiles[row][column].is_mine) {
                ASSERT_EQ(MARKED, game->board->tiles[row][column].tile_state);
            }
        }
    }
    destroy_game(game);
    PASS();
}

TEST game_state_check() {
    // Create a game
    Game *game = create_game();
    // Create a board for the game with known mine and non-mine positions
    Board *board = create_board(3, 3, 3);
    // Set known mine positions
    board->tiles[0][0].is_mine = true;  // Top left corner
    board->tiles[1][1].is_mine = true;  // Center
    board->tiles[2][2].is_mine = true;  // Bottom right corner

    // Set the created board for the game
    game->board = board;

    // Open tiles in the game
    open_tile(game, 0, 1);  // Open the tile in the top center
    open_tile(game, 1, 0);  /// Open the tile in the left center

    // Check the game state after opening tiles
    ASSERT_EQ(OPEN, game->board->tiles[0][1].tile_state);  // Expect the tile in the top center to be open
    ASSERT_EQ(OPEN, game->board->tiles[1][0].tile_state);  // Expect the tile in the left center to be open
    ASSERT_EQ(CLOSED, game->board->tiles[0][0].tile_state);  // Expect the tile in the top left corner to remain closed
    
    // Free memory
    destroy_game(game);
    PASS();
}

TEST game_auto_solve_check() {
    // Create a game
    Game *game = create_game();
    // Create a board for the game with known mine and non-mine positions
    Board *board = create_board(3, 3, 3);
    // Set known mine positions
    board->tiles[0][0].is_mine = true;  // Top left corner
    board->tiles[1][1].is_mine = true;  // Center
    board->tiles[2][2].is_mine = true;  // Bottom right corner

    // Set the created board for the game
    game->board = board;

    // Open all tiles except those with mines
    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            if (!game->board->tiles[row][column].is_mine) {
                open_tile(game, row, column);
            }
        }
    }

    // Check if the game is automatically solved
    ASSERT(is_game_solved(game->board));

    // Free memory
    destroy_game(game);
    PASS();
}

TEST count_marked_mine(){
    Game *game = create_game();
    Board *board = create_board(10, 10, 10);
    game->board = board;
	int tmp = 0;
	for (int i = 0; i < 10; i++) {
	    for (int j = 0; j < 10; j++) {
             if (i % 2 == 0 && j % 2 == 0 && tmp < 10) { 
                 board->tiles[i][j]->tile_state = MARKED; 
				 tmp++;
			 }
		}
	}

	int count = count_marked_mines(game->board);
	ASSERT_EQ(10, count);

	destroy_game(game);
	PASS();

}

TEST count_marked_mine_with_am_empty_field(){
    Game *game = create_game();
    Board *board = create_board(0, 0, 0);
    game->board = board;
        
		int count = count_marked_mines(game->board);
        ASSERT_EQ(0, count);

        destroy_game(game);
        PASS();
}

TEST count_marked_mine_after_command_mark_unmark_mine(){
    Game *game = create_game();
    Board *board = create_board(10, 10, 10);
    game->board = board;

	int count = count_marked_mines(game->board);
	ASSERT_EQ(0, count);
	 
    board->tiles[2][2]->tile_state = MARKED; 
	int count2 = count_marked_mines(game->board);
	ASSERT_EQ(1, count2);

    board->tiles[3][3]->tile_state = MARKED; 
	int count3 = count_marked_mines(game->board);
	ASSERT_EQ(2, count3);

    board->tiles[3][3]->tile_state = CLOSED; 
	int count4 = count_marked_mines(game->board);
	ASSERT_EQ(1, count4);

    board->tiles[2][2]->tile_state = CLOSED; 
	int count5 = count_marked_mines(game->board);
	ASSERT_EQ(0, count5);


	destroy_game(game);
	PASS();
}

SUITE (test_board) {
    RUN_TEST(verify_with_high_coordinates);
    RUN_TEST(verify_with_low_coordinates);
    RUN_TEST(verify_with_correct_coordinates);
    RUN_TEST(is_game_solved_at_the_start);
    RUN_TEST(is_game_solved_if_solved);
    RUN_TEST(open_mines_after_win);
    RUN_TEST(game_state_check);
    RUN_TEST(game_auto_solve_check);
	RUN_TEST(count_marked_mine);
    RUN_TEST(count_marked_mine_with_am_empty_field);
    RUN_TEST(count_marked_mine_after_command_mark_unmark_mine);
}

