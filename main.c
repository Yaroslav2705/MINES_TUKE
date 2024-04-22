#include <stdlib.h>
#include <stdio.h> 

#include "game.h"
#include "ui.h"
#include "board.h"

int main() {
    int riadky, stlpce, miny;

    printf("Zadajte pocet riadkov, stlpcov a min na hracej ploche (oddelenych medzerami): ");
    scanf("%d %d %d", &riadky, &stlpce, &miny);

    Game *hra = create_game();
    Board *hracia_plocha = create_board(riadky, stlpce, miny);
    hra->board = hracia_plocha;

    read_player_name(hra);
    play_game(hra);

    destroy_game(hra);
    exit(EXIT_SUCCESS);
}
