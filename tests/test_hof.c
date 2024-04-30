#include "greatest.h"
#include "../hof.h"

TEST load_file_number_of_players() {
    char hof_file[] = "tests/score/optimal_size";
    Player list_of_players[PLAYERS_LIMIT];

    ASSERT_EQ(5, read_scores(hof_file, list_of_players));
    PASS();
}

TEST load_file_over_limit() {
    char hof_file[] = "tests/score/over_size";
    int high_size_of_list = PLAYERS_LIMIT + 5;
    Player list_of_players[high_size_of_list];

    ASSERT_EQ(PLAYERS_LIMIT, read_scores(hof_file, list_of_players));
    PASS();
}

TEST load_nonexistent_file() {
    char hof_file[] = "tests/score/nonexistent";
    Player list_of_players[PLAYERS_LIMIT];
    ASSERT_EQ(0, read_scores(hof_file, list_of_players));
    PASS();
}

TEST compare_loaded_and_saved_players() {
    Player list_of_players[PLAYERS_LIMIT] = {
            {"peter", 99},
            {"jozo",  55},
            {"alena", 43},
    };
    int size_of_input_list = 3;
    char hof_file[] = "tests/score/for_saving";

    save_scores(hof_file, list_of_players, size_of_input_list);
    Player test_list_of_players[size_of_input_list];
    int size_of_test_list = read_scores(hof_file, test_list_of_players);

    ASSERT_EQ(size_of_input_list, size_of_test_list);
    for (int i = 0; i < size_of_test_list; i++) {
        ASSERT_EQ(list_of_players[i].score, test_list_of_players[i].score);
        ASSERT_STR_EQ(list_of_players[i].name, test_list_of_players[i].name);
    }
    remove(hof_file);
    PASS();
}

TEST save_player_over_limit() {
    Player list_of_players[PLAYERS_LIMIT] = {
            {"peter", 99},
            {"jozo",  55},
            {"alena", 43},
            {"roman", 32},
            {"lubo",  21},
            {"milan", 20},
            {"alex",  18},
            {"dano",  9},
            {"kiko",  4},
            {"lubo",  2}
    };
    int size = PLAYERS_LIMIT + 1;
    char hof_file[] = "tests/score/for_saving";
    Player *player = (Player *) calloc(1, sizeof(Player));
    strcpy(player->name, "lucia");
    player->score = 26;

    ASSERT_FALSE(add_player_to_list(list_of_players, &size, *player));
    free(player);
    remove(hof_file);
    PASS();
}

TEST add_player_to_optimal_list() {
    Player list_of_players[PLAYERS_LIMIT] = {
            {"peter", 99},
            {"alex",  18},
            {"lubo",  2}
    };
    int size = 3;
    Player *player = (Player *) calloc(1, sizeof(Player));
    strcpy(player->name, "lucia");
    player->score = 26;

    int size_before_adding = size;
    add_player_to_list(list_of_players, &size, *player);
    ASSERT_EQ(size_before_adding + 1, size);
    free(player);
    PASS();
}

TEST is_sort_function_correct(){
	Player unsorted_list_of_players[PLAYERS_LIMIT] = {
        {"Grisha", 100},
        {"Dima", 70},
		{"Nikita", 40},
		{"Yarik", 80},
		{"Dania", 90},
		{"Yaroslav", 120}
   	};
	Player sorted_list_of_players[PLAYERS_LIMIT] = {
		{"Yaroslav",120},
		{"Grisha", 100},
		{"Dania", 90},
		{"Yarik", 80},
		{"Dima", 70},
		{"Nikita", 40}

	};

	int size_of_unsorted_list = 6;
	char hof_file[] = "tests/score/for_saving";
    save_scores(hof_file, sorted_list_of_players, size_of_unsorted_list);

	int size_of_sorted_list = read_scores(hof_file, sorted_list_of_players);

	ASSERT_EQ(size_of_unsorted_list, size_of_sorted_list);

	sort_players(unsorted_list_of_players, size_of_unsorted_list);
	for(int i = 0; i < size_of_sorted_list; i++){
		ASSERT_EQ(unsorted_list_of_players[i].score, sorted_list_of_players[i].score);
		ASSERT_STR_EQ(unsorted_list_of_players[i].name, sorted_list_of_players[i].name);
	}

	remove(hof_file);
	PASS();
}

TEST add_player_with_same_score(){
	Player unsorted_list_of_players[PLAYERS_LIMIT] = {
        {"Grisha", 100},
        {"Dima", 70},
        {"Nikita", 40},
    	{"Yarik", 80},
		{"Yaroslav", 120}
    };
	Player sorted_list_of_players[PLAYERS_LIMIT] = {
		{"Yaroslav", 120},
		{"Dania", 100},
		{"Grisha", 100},
		{"Yarik", 80},
		{"Dima",70},
		{"Nikita", 40}
	};
	
	int size_of_unsorted_list = 5;
	char hof_file[] = "tests/score/for_saving";
    save_scores(hof_file, sorted_list_of_players, size_of_unsorted_list + 1);
	int size_of_sorted_list = read_scores(hof_file, sorted_list_of_players); // reading the correct list of players for future comparison

	Player *player = (Player *) calloc(1, sizeof(Player));
	strcpy(player->name, "Dania");
	player->score = 100;

	ASSERT(add_player_to_list(unsorted_list_of_players, &size_of_unsorted_list, *player)); //sorting and adding new player to the "unsorted list"
	ASSERT_EQ(size_of_unsorted_list, size_of_sorted_list); 

	for(int i = 0; i < size_of_sorted_list; i++){
		ASSERT_EQ(unsorted_list_of_players[i].score, sorted_list_of_players[i].score);
		ASSERT_STR_EQ(unsorted_list_of_players[i].name, sorted_list_of_players[i]. name);
	}
	free(player);
	remove(hof_file);
	PASS();
}

TEST add_player_to_first_place(){
    Player unsorted_list_of_players[PLAYERS_LIMIT] = {
        {"Grisha", 100},
        {"Dima", 70},
        {"Nikita", 40},
        {"Yarik", 80},
        {"Yaroslav", 120}
    };

    Player sorted_list_of_players[PLAYERS_LIMIT] = {
		{"Dania", 120},
		{"Yaroslav", 120},
		{"Grisha", 100},
		{"Yarik", 80},
		{"Dima", 70},
		{"Nikita", 40},
	};
	
    int size_of_unsorted_list = 5;
	char hof_file[] = "tests/score/for_saving";
    save_scores(hof_file, sorted_list_of_players, size_of_unsorted_list + 1);
    int size_of_sorted_list = read_scores(hof_file, sorted_list_of_players);

    Player *player = (Player *) calloc(1, sizeof(Player));
    strcpy(player->name, "Dania");
    player->score = 120;

    ASSERT(add_player_to_list(unsorted_list_of_players, &size_of_unsorted_list, *player));
    ASSERT_EQ(size_of_unsorted_list, size_of_sorted_list);

    for(int i = 0; i < size_of_sorted_list; i++){
        ASSERT_EQ(unsorted_list_of_players[i].score, sorted_list_of_players[i].score);
        ASSERT_STR_EQ(unsorted_list_of_players[i].name, sorted_list_of_players[i]. name);
    }
	free(player);
	remove(hof_file);
    PASS();
}

TEST add_player_to_last_place(){
    Player unsorted_list_of_players[PLAYERS_LIMIT] = {
        {"Grisha", 100},
        {"Dima", 70},
        {"Nikita", 40},
        {"Yarik", 80},
        {"Yaroslav", 120}
    };

    Player sorted_list_of_players[PLAYERS_LIMIT] = {
		{"Yaroslav", 120},
		{"Grisha", 100},
		{"Yarik", 80},
		{"Dima", 70},
		{"Nikita", 40},
		{"Dania", 30}
	};

	int size_of_unsorted_list = 5;
	char hof_file[] = "tests/score/for_saving";
    save_scores(hof_file, sorted_list_of_players, size_of_unsorted_list + 1);
    int size_of_sorted_list = read_scores(hof_file, sorted_list_of_players);

    Player *player = (Player *) calloc(1, sizeof(Player));
    strcpy(player->name, "Dania");
    player->score = 30;

    ASSERT(add_player_to_list(unsorted_list_of_players, &size_of_unsorted_list, *player));
    ASSERT_EQ(size_of_unsorted_list, size_of_sorted_list);

    for(int i = 0; i < size_of_sorted_list; i++){
        ASSERT_EQ(unsorted_list_of_players[i].score, sorted_list_of_players[i].score);
        ASSERT_STR_EQ(unsorted_list_of_players[i].name, sorted_list_of_players[i]. name);
    }
	free(player);
	remove(hof_file);
    PASS();
}

TEST add_player_to_empty_list(){
    Player empty_list_of_players[PLAYERS_LIMIT];

    Player list_of_players[PLAYERS_LIMIT] = {
		{"Nikita", 99999}
	};

	int size_of_empty_list = 0;
    char hof_file[] = "tests/score/for_saving";
    save_scores(hof_file, list_of_players, size_of_empty_list + 1);
    int size_of_list = read_scores(hof_file, list_of_players);

    Player *player = (Player *) calloc(1, sizeof(Player));
    strcpy(player->name, "Nikita");
    player->score = 99999;

    ASSERT(add_player_to_list(empty_list_of_players, &size_of_empty_list, *player)); // adding new player to the "empty list"
    ASSERT_EQ(size_of_empty_list, size_of_list);

    for(int i = 0; i < size_of_list; i++){
        ASSERT_EQ(empty_list_of_players[i].score, list_of_players[i].score);
        ASSERT_STR_EQ(empty_list_of_players[i].name, list_of_players[i]. name);
    }
	free(player);
	remove(hof_file);
    PASS();
}

SUITE (test_hall_of_fame) {
    RUN_TEST(load_file_number_of_players);
    RUN_TEST(load_file_over_limit);
    RUN_TEST(load_nonexistent_file);
    RUN_TEST(compare_loaded_and_saved_players);
    RUN_TEST(save_player_over_limit);
    RUN_TEST(add_player_to_optimal_list);
    RUN_TEST(is_sort_function_correct);
    RUN_TEST(add_player_with_same_score);
    RUN_TEST(add_player_to_first_place);
    RUN_TEST(add_player_to_last_place);
	RUN_TEST(add_player_to_empty_list);
}
