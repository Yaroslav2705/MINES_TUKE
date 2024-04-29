#include <stdio.h> 

#include "game.h"
#include "ui.h"
#include "board.h"


int main() {
    int riadky, stlpce, miny;

    printf("Zadajte pocet riadkov, stlpcov a min na hracej ploche (oddelenych medzerami): ");
    char buffer[1024];
    for(;;){
        if(fgets(buffer,1024,stdin)==NULL){
           printf("Dostali ste signál o ukončení toku. Hra skončila.\n");
           return 1;
        }
        int n=sscanf(buffer, "%d %d %d",&riadky,&stlpce,&miny);
        if(n!=3)
           printf("skuste znovu: ");
        else break;
    }


    Game *game = create_game();
    Board *board = create_board(riadky, stlpce, miny);
    game->board = board;
    read_player_name(game);
    play_game(game);
    destroy_game(game);
    return 0;
}
