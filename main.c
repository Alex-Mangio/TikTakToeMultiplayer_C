#include <stdio.h>
#include <stdlib.h>
#include  <time.h>

int to_upper(char c);
int str_length(char *str);
void print_grid(char *grid);
int checkWinner(char *grid, char player);
int checkDraw(char *grid);

int main(void){

    srand(time(0));
    char gamemode[10];
    char grid[9];
    int move;
    char player;
    char restart[10];

    do{
        for (int i = 0; i < sizeof(grid); i++){
            grid[i] = '\0';
        }
        player = 'X';

        do{
            printf("Select the game mode (M--> Multiplayer, B--> Bot): ");
            if (scanf("%9s", gamemode) != 1) {
                while (getchar() != '\n');
                printf("Input not valid\n");
                continue;
            }
            while (getchar() != '\n');
        }while (to_upper(gamemode[0]) != 'M' && to_upper(gamemode[0]) != 'B' || str_length(gamemode) > 1);

        if (to_upper(gamemode[0]) == 'B'){
            printf("You are going to play against a bot...\n");

            do{
                print_grid(grid);
                if (player == 'X'){
                    do{
                        printf("Choose a move to do (number from 1 to 9): ");
                        if (scanf("%d", &move) != 1){
                            printf("Insert number not valid\n");
                            while (getchar() != '\n');
                        }
                    }while (move < 1 || move > 9);
                    if (grid[move - 1] == '\0'){
                        grid[move - 1] = player;
                    }else{
                        printf("Space already taken, try another number\n");
                        continue;
                    }
                }else{
                    do{
                        move = (rand() % 9) + 1;
                    }while (grid[move - 1] != '\0');
                    printf("\n");
                    printf("Bot's move:\n");
                    grid[move - 1] = player;
                }
                if (checkWinner(grid, player)){
                    if (player == 'X'){
                        print_grid(grid);
                        printf("THE PLAYER WON!!!! (you are just lucky)\n");
                        break;
                    }
                    print_grid(grid);
                    printf("THE BOT WON!!!! (did you just lose to a bot??)\n");
                    break;
                }
                if (!checkDraw(grid)){
                    print_grid(grid);
                    printf("DRAW!!!! (wtf bro c'mon it's a bot)\n");
                    break;
                }
                player = player == 'X' ? 'O' : 'X';
            }while (1);
        }else{
            printf("You are going to play against another player...\n");

            do{
                print_grid(grid);
                do{
                    printf("Choose a move to do player %c (number from 1 to 9): ", player);
                    if (scanf("%d", &move) != 1){
                        printf("Insert number not valid\n");
                        while (getchar() != '\n');
                    }
                }while (move < 1 || move > 9);
                if (grid[move - 1] == '\0'){
                    grid[move - 1] = player;
                }else{
                    printf("Space already taken, try another number\n");
                    continue;
                }
                if (checkWinner(grid, player)){
                    print_grid(grid);
                    printf("THE PLAYER %c WON!!!! (you are just lucky)\n", player);
                    break;
                }
                if (!checkDraw(grid)){
                    print_grid(grid);
                    printf("DRAW!!!! (Both of you are losers)\n");
                    break;
                }
                player = player == 'X' ? 'O' : 'X';
            }while (1);
        }
        do{
            printf("Do you want to play again? (YES = Y, NO = N): ");
            if (scanf("%9s", restart) != 1) {
                while (getchar() != '\n');
                printf("Input not valid\n");
                continue;
            }
            while (getchar() != '\n');
        }while (to_upper(restart[0]) != 'Y' && to_upper(restart[0]) != 'N');
    }while (to_upper(restart[0]) != 'N');

    return 0;
}

int to_upper(char c) {
    if (c >= 97 && c <= 122 ) {
        return c -= 32;
    }
    return c;
}

int str_length(char *str) {
    int count = 0;
    while (str[count] != '\0') {
        count++;
    }
    return count;
}

void print_grid(char *grid){
    printf("   #   #   \n");
    printf(" %c # %c # %c \n", grid[0], grid[1], grid[2]);
    printf("   #   #   \n");
    printf("###########\n");
    printf("   #   #   \n");
    printf(" %c # %c # %c \n", grid[3], grid[4], grid[5]);
    printf("   #   #   \n");
    printf("###########\n");
    printf("   #   #   \n");
    printf(" %c # %c # %c \n", grid[6], grid[7], grid[8]);
    printf("   #   #   \n");
}

int checkWinner(char *grid, char player){
    if (grid[0] == player && grid[1] == player && grid[2] == player){
        return 1;
    }
    if (grid[3] == player && grid[4] == player && grid[5] == player){
        return 1;
    }
    if (grid[6] == player && grid[7] == player && grid[8] == player){
        return 1;
    }
    if (grid[0] == player && grid[4] == player && grid[8] == player){
        return 1;
    }
    if (grid[2] == player && grid[4] == player && grid[6] == player){
        return 1;
    }
    if (grid[0] == player && grid[3] == player && grid[6] == player){
        return 1;
    }
    if (grid[1] == player && grid[4] == player && grid[7] == player){
        return 1;
    }
    if (grid[2] == player && grid[5] == player && grid[8] == player){
        return 1;
    }
    return 0;
}

int checkDraw(char *grid){
    for (int i = 0; i < sizeof(grid); i++){
        if (grid[i] == '\0'){
            return 1;
        }
    }
    return 0;
}