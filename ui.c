#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <ctype.h>

#include "ui.h"
#include "view.h"
#include "str_utils.h"
#include "game.h"

#define HOF_FILENAME "score.txt"

/* private functions */
void game_loop(Game *game);
void print_play_field(Game *game, int input_row, int input_column);
void print_score(Player *list_of_players, int number_of_all_players);
void print_input_rules();
char* dialog_with_player_in_the_end();
bool play_game_again();

/**
 * Ask a player for his name and store in the game.
 */
void read_player_name(Game *game){
    assert(game != NULL);
    printf("Zadajte vaše meno prosím: \n");
    char name_of_player[MAX_PLAYER_LENGTH];
    fgets(name_of_player, MAX_PLAYER_LENGTH, stdin);
    str_remove_spaces(name_of_player);
    strcpy(game->player->name, name_of_player);
}


/**
 * Handle whole process of the 1 Game
 */
void play_game(Game *game){
    assert(game != NULL);

    Player list_of_players[PLAYERS_LIMIT];
    int size_of_list = read_scores(HOF_FILENAME, list_of_players);
    if (size_of_list > 0) {
        print_score(list_of_players, size_of_list);
    }
    game_loop(game);

    if (game->game_state == SOLVED) {
        printf("Gratulujem %s. Riešenie je správne!\n", game->player->name);
    } else {
        printf("Ľutujem %s. Riešenie je nesprávne!\n", game->player->name);
    }
    printf("Vaše skóre je: %d\n", game->player->score);

    bool is_player_added_to_list =
            add_player_to_list(list_of_players, &size_of_list, *game->player);

    if (is_player_added_to_list) {
        save_scores(HOF_FILENAME, list_of_players, size_of_list);
    }
    /*if(play_game_again()){
	    //create_game_objects(game);
	    destroy_game(game);
	    Game *game2 = create_game();
    	    Board *board2 = create_board(9, 9, 9);
            game2->board = board2;
	    read_player_name(game2);
	    play_game(game2);
	    //destroy_game(game);
    }*/
}

/**
 * Handle the whole process of game, including play again
 */
void whole_game(){
    char* odpoved;
    do{
        Game *game = create_game();
	Board *board = create_board(9, 9, 9);
	game->board = board;
	read_player_name(game);
	play_game(game);
	destroy_game(game);
	odpoved = dialog_with_player_in_the_end();
    }while(play_game_again(odpoved));
    printf("Dakujem za tvoj zaujem o hre\n");
}

/*
 * Comminicate with user about new game or exit
 */
char* dialog_with_player_in_the_end(){
	printf("Chcete este raz zahrat v tuto peknu hru?\nAk chcete zahrat, tak napiste yes(/y/ye/yes), ak nie, tak napiste no(n/no): ");
        char* vstup_od_hraca = calloc(1, sizeof(char) * 10);
	int iteration_count = 0;
	do{
	    if(iteration_count > 0){
		    printf("Nie vhodny vstup.Ak chcete zahrat, tak napiste yes(/y/ye/yes), ak nie, tak napiste no(n/no): ");
	    }
	    scanf("%s", vstup_od_hraca);
	    for(int i = 0; i < strlen(vstup_od_hraca); i++){
                if(isupper(vstup_od_hraca[i])){
                    vstup_od_hraca[i] = tolower(vstup_od_hraca[i]);
                }
            } 
	  iteration_count++;  
	}while(strcmp(vstup_od_hraca, "n") != 0 && strcmp(vstup_od_hraca, "no") != 0 && strcmp(vstup_od_hraca, "yes") != 0 && strcmp(vstup_od_hraca, "ye") != 0 && strcmp(vstup_od_hraca, "y") != 0);
        getchar();
	return vstup_od_hraca;
}

/*
 * Check player answer
 */
bool play_game_again(char* vstup_od_hraca){
	//bool play_game_yes_or_no = false;
	/*printf("Chcete este raz zahrat v tuto peknu hru?\nAk chcete zahrat, tak napiste yes(/y/ye/yes), ak nie, tak napiste no(n/no): ");
	char* vstup_od_hraca = calloc(1, sizeof(char) * 10);
	scanf("%s", vstup_od_hraca);
	for(int i = 0; i < strlen(vstup_od_hraca); i++){
		if(isupper(vstup_od_hraca[i])){
			vstup_od_hraca[i] = tolower(vstup_od_hraca[i]);
		}
	}
	getchar();*/
	//printf("%s\n", vstup_od_hraca);
	if(strcmp(vstup_od_hraca, "n") == 0 || strcmp(vstup_od_hraca, "no") == 0){
		free(vstup_od_hraca);
		return false;
	} 
	free(vstup_od_hraca);
	return true;
}



/**
 * Handles players input process
 * Loops until game state is playing
 */
void game_loop(Game *game) {
    assert(game != NULL);
    int input, input_row = -1, input_column = -1;
    do {
        print_play_field(game, input_row, input_column);
        print_input_rules();

        while ((input = scanf("%d %d", &input_row, &input_column)) == 0) {
            scanf("%*[^\n] %*[^\n]");
            print_input_rules();
        }
        if (input != EOF) {
            // if input is not empty and is correct then open the tile
            open_tile(game, input_row - 1, input_column - 1);
        }

    } while (game->game_state == PLAYING);
    print_play_field(game, input_row, input_column);
}


void print_score(Player *list_of_players, int number_of_all_players) {
    char *text = view_hof(list_of_players, number_of_all_players);
    printf("%s", text);
    free(text);
}


void print_play_field(Game *game, int input_row, int input_column) {
    char *field = view_play_field(game->board, input_row, input_column);
    printf("\n%s\n", field);
    free(field);
}


void print_input_rules() {
    printf("Zadajte číslo riadka, medzeru a číslo stĺpca. Napr. 2 3, 5 9\n");
}
