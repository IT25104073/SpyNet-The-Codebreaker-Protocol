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
void displayGame(Game* game);
void randomPlacing(Game* game);
char acceptInput();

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
    displayGame(&game);
    acceptInput();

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

    // Placing game components randomly on the grid
    randomPlacing(game);

}

void displayGame(Game* game){
    int i, j; //i-rows, j-columns
    int size = game->size;

    printf("\n");
    printf("==== Player Information ====\n");
    printf("Symbol: %c | Lives: %d | Intel: %d/3\n\n", game->player.symbol, game->player.lives, game->player.intel);

    //loop for rows
    for (i = 0; i < size; i++) {
        //printing top border of row
        for (j = 0; j < size; j++) {
            printf("+---");
        }
        printf("+\n");

        //printing columns
        for (j = 0; j < size; j++) {
            printf("| %c ", game->grid[i][j]);
        }
        printf("|\n");
    }

    //printing bottom border
    for (j = 0; j < size; j++) {
        printf("+---");
    }
    printf("+\n");
}

void randomPlacing(Game* game){
    int x, y, placed;
    int size = game->size;

    // Placing player at random position
    game->player.x = rand() % size;
    game->player.y = rand() % size;
    game->grid[game->player.x][game->player.y] = game->player.symbol;

    // Placing 3 Intels (I)
    for(int i=0; i<3; i++){
        placed = 0;
        while(placed == 0){
            x = rand() % size;
            y = rand() % size;
            if(game->grid[y][x] == '.'){
                game->grid[y][x] = 'I';
                placed = 1;
            }
        }
    }

    // Placing 2 Lives (L)
    for(int i=0; i<2; i++){
        placed = 0;
        while(placed == 0){
            x = rand() % size;
            y = rand() % size;
            if(game->grid[y][x] == '.'){
                game->grid[y][x] = 'L';
                placed = 1;
            }
        }
    }

    // Placing 1 Extraction point (X)
    placed = 0;
    while(placed == 0){
        x = rand() % size;
        y = rand() % size;
        if(game->grid[y][x] == '.'){
            game->grid[y][x] = 'X';
            placed = 1;
        }
    }

    // Placing walls (#) - about 1/5 of the grid size
    int wallNumber = (size*size) / 5;
    for(int i=0; i<wallNumber; i++){
        placed = 0;
        while(placed == 0){
            x = rand() % size;
            y = rand() % size;
            if(game->grid[y][x] == '.'){
                game->grid[y][x] = '#';
                placed = 1;
            }
        }
    }

}

char acceptInput(){
    char input;
    printf("\nEnter your move (W = Up, A = Left, S = Down, D = Right, Q = Quit): ");
    scanf(" %c", &input);
    return input;
}

