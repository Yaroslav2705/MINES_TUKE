#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "ui.h"
#include "board.h"

int main() {
    char* odpoved;
    int iteration_count = 0;
    do{
        if(iteration_count > 0){
                free(odpoved);
        }
        Game *game = create_game();
        Board *board = create_board(9, 9, 9);
        game->board = board;
        read_player_name(game);
        play_game(game);
        destroy_game(game);
        odpoved = dialog_with_player_in_the_end();
        iteration_count++;
    }while(play_game_again(odpoved));
    free(odpoved);
    printf("Dakujem za tvoj zaujem o hre\n");
    return 0;
}
