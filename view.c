#include <assert.h>
#include <string.h>
#include "view.h"
#include "termcolor.h"
#include "sb.h"

Color value_colors[] = {
        COLOR_DEFAULT, COLOR_BLUE, COLOR_GREEN, COLOR_YELLOW, COLOR_BOLD_YELLOW,
        COLOR_MAGENTA, COLOR_BOLD_MAGENTA, COLOR_RED, COLOR_BOLD_RED
};

/**
 * View the column coordinates.
 */
void view_column_coordinates(StringBuilder *sb, int column_count);

/**
 * View a single tile.
 */
void view_tile(StringBuilder *sb, Tile *tile, bool is_mine_on_selected_tile);

/**
 * View the value of a tile.
 */
void view_value(StringBuilder *sb, int value);

/** 
 * Display the hall of fame.
 * @param players Array of players and their scores.
 * @param players_count The number of players in the array.
 * @return A string representation of the hall of fame.
 */
char *view_hof(Player *players, int players_count) {
    assert(players != NULL);
    StringBuilder *sb = sb_create();
    sb_appendf(sb, "%d players who played this game.\n", players_count);
    for (int index = 0; index < players_count; index++) {
        sb_appendf(sb, "%s: %d\n", players[index].name, players[index].score);
    }
    return sb_concat_free(sb);
}

/**
 * Generate the entire play field.
 * @param board The game board.
 * @param input_row The input row.
 * @param input_column The input column.
 * @return A string representation of the play field.
 */
char *view_play_field(Board *board, int input_row, int input_column) {
    assert(board != NULL);
    StringBuilder *sb = sb_create();

    view_column_coordinates(sb, board->column_count);
    int row_enumeration = 1;
    for (int row = 0; row < board->row_count; row++) {
        sb_appendf(sb, "%d  ", row_enumeration);

        for (int column = 0; column < board->column_count; column++) {

            if (row == input_row - 1 && column == input_column - 1) {
                view_tile(sb, board->tiles[row][column], true);
            } else {
                view_tile(sb, board->tiles[row][column], false);
            }
            sb_append(sb, " ");
        }
        row_enumeration++;
        sb_append(sb, "\n");
    }
    return sb_concat_free(sb);
}

/**
 * Enumerate columns beyond the play field.
 */
void view_column_coordinates(StringBuilder *sb, int column_count) {
    sb_append(sb, "   ");
    for (int e = 1; e <= column_count; e++) {
        sb_appendf(sb, "%d ", e);
    }
    sb_append(sb, "\n");
}

/**
 * Generate a single tile.
 */
void view_tile(StringBuilder *sb, Tile *tile, bool is_mine_on_selected_tile) {
    assert(tile != NULL);

    if (tile->tile_state == OPEN && tile->is_mine) {
        if (is_mine_on_selected_tile) {
            // Display a red mine only for the mine on the input coordinates
            sb_append(sb, COLOR_BOLD_RED "X" COLOR_DEFAULT);
        } else {
            sb_append(sb, "X");
        }
    }
    if (tile->tile_state == CLOSED) {
        sb_append(sb, "-");
    } else if (tile->tile_state == OPEN && !tile->is_mine) {
        view_value(sb, tile->value);
    } else if (tile->tile_state == MARKED) {
        sb_append(sb, "!");
    }
}

/**
 * View the value of a tile.
 */
void view_value(StringBuilder *sb, int value) {
    if (value != 0)
        sb_appendf(sb, "%s%d%s", value_colors[value], value, COLOR_DEFAULT);
    else
        sb_appendf(sb, "%d", value);
}

