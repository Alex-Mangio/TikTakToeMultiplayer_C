#include <stdio.h>

int to_upper(char c);

int str_length(char *str);

int main(void) {

    char *gamemode = '\0';
    char val;

    do{
        printf("Select the game mode (M--> Multiplayer, B--> Bot): ");
        if (scanf("%s", gamemode) != 1) {
            while (getchar() != '\n');
            printf("Input not valid\n");
        }
        while (getchar() != '\n');
    }while (to_upper(*gamemode) != 'M' && to_upper(*gamemode) != 'B' && str_length(gamemode) >= 2);

    return 0;
}

int to_upper(char c) {
    if (c < 97 || c > 122 ) {
        return c;
    }
    return c -= 32;
}

int str_length(char *str) {
    int count = 0;
    for (int i = 0; i < sizeof(str); i++) {
        count++;
    }
    return count;
}