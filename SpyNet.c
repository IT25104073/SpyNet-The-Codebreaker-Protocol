#include<stdio.h>
#include<stdlib.h>

//struct for player information
typedef struct {
    int x;
    int y;
    int lives;
    int intel;
    int active;
    char symbol;
} Player;

//struct for game information
typedef struct {
    char** grid;
    int size;
    Player player;
    } Game;

void initializeGame(Game* game, int size);

int main(){

    Game game;
    int gridSize;

    printf("**** SpyNet - The Codebreaker Protocol ****\n\n");

    printf("Enter N to generate the grid(5<=N<=15)\n");
    printf("Grid will be N*N square\n\n");
    printf("Enter N: ");
    scanf("%d", &gridSize);

    if(gridSize < 5 || gridSize > 15){
        printf("Invalid N! Must be(5<=N<=15)");
        return 1;

    }

    initializeGame(&game, gridSize);

    //loop for rows
    for(int i=0; i<gridSize; i++){

        //printing top border of row
        for(int j=0; j<gridSize; j++){
            printf("+---");
        }
        printf("+\n");

        //printing columns
        for(int k=0; k<gridSize; k++){
            printf("|   ");
        }
        printf("|\n");

    }

    //printing bottom border
    for(int m=0; m<gridSize; m++){
        printf("+---");
    }
    printf("+\n");

    return 0;
}

void initializeGame(Game* game, int size) {

    game->size = size;

    // Allocate memory for the grid
    game->grid = (char**)malloc(size * sizeof(char*));
    if (game->grid == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }

    for (int i = 0; i < size; i++) {
        game->grid[i] = (char*)malloc(size * sizeof(char));
        if (game->grid[i] == NULL) {
            printf("Error: Memory allocation failed!\n");
            exit(1);
        }

        // Initialize all cells to "."
        for (int j = 0; j < size; j++) {
            game->grid[i][j] = '.';
        }
    }

    // Initialize player with starting values
    game->player.lives = 3;
    game->player.intel = 0;
    game->player.active = 1;
    game->player.symbol = '@';

}

