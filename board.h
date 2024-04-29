#ifndef MINES_BOARD_H
#define MINES_BOARD_H

#include <stdbool.h>

typedef enum {
    CLOSED,  // Tile is closed and has not been interacted with
    OPEN,    // Tile is open and its value is visible
    MARKED   // Tile is marked by the player as a potential mine
} TileState;

typedef struct {
    bool is_mine;       // Indicates whether the tile contains a mine
    TileState tile_state;  // Represents the current state of the tile
    int value;          // Number of neighbor tiles with mines, or -1 if the tile contains a mine
} Tile;

typedef struct {
    int row_count;         // Number of rows in the board
    int column_count;      // Number of columns in the board
    int mine_count;        // Number of mines in the board
    Tile **tiles;          // One-dimensional array of pointers to Tile
} Board;

Board *create_board(int row_count, int column_count, int mine_count);
void destroy_board(Board *board);
bool is_game_solved(Board *board);
bool is_input_data_correct(Board *board, int input_row, int input_column);
void open_all_mines(Board *board);
void set_tile_values(Board *board);
int count_marked_mines(Board *board);

#endif //MINES_BOARD_H



