#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "ui.h"
#include "board.h"

int main() {
    char* odpoved;
    int iteration_count = 0;
    int riadky, stlpce, miny;
    do{
	if(iteration_count > 0){
		free(odpoved);
	}
        printf("Zadajte pocet riadkov, stlpcov a min na hracej ploche (oddelenych medzerami): ");
        scanf("%d %d %d", &riadky, &stlpce, &miny);
        
        // Clearing the input buffer, including the newline character
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        Game *game = create_game();
        Board *board = create_board(riadky, stlpce, miny);
        game->board = board;
        read_player_name(game);
        play_game(game);
        destroy_game(game);
        odpoved = dialog_with_player_in_the_end();
        iteration_count++;
    }while(play_game_again(odpoved) == true);
    free(odpoved);
    printf("Dakujem za tvoj zaujem o hre\n");
    return 0;
}
