#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<ctype.h>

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
    int extractX;
    int extractY;
    } Game;
//******Function Prototypes******
void initializeGame(Game* game, int size);
void displayGame(Game* game);
void randomPlacing(Game* game);
char acceptInput();
int validateMovement(Game* game, int newX, int newY);
void updatePlayerState(Game* game, int newX, int newY);
int checkWinCondition(Game* game);
void freeMemory(Game* game);
void fileLogging(Game* game, int turns);

int main(){

    Game game;
    int gridSize;
    int turns = 0;
    int gameOver = 0;
    srand(time(NULL));

    printf("**** SpyNet - The Codebreaker Protocol (Single Player)****\n\n");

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
    fileLogging(&game, turns);

    while(!gameOver && game.player.active){
        turns++;
        
        char input = acceptInput();

        int newX = game.player.x;
        int newY = game.player.y;
        int validInput = 1;

        input = toupper(input);

        switch(input){
            case 'W':  // Move up
                newY--;
                break;
            case 'S':  // Move down
                newY++;
                break;
            case 'A':  // Move left
                newX--;
                break;
            case 'D':  // Move right
                newX++;
                break;
            case 'Q':  // Quit game
                printf("\n>>> You chose to quit the game. <<<\n");
                game.player.active = 0;
                gameOver = 1;
                continue;
            default:   // Invalid input
                printf("\n>>> Invalid input! Use W/A/S/D to move or Q to quit. <<<\n");
                validInput = 0;
                continue;
        }

        if(validInput){
            int movement = validateMovement(&game, newX, newY);
            if(movement == 0){
                updatePlayerState(&game, newX, newY);
            }else if(movement == 1){
                // Hit a boundary - reduce lives
                game.player.lives--;
                printf("\n>>> Invalid move! You hit a boundary. (-1 Life) <<<\n");
                printf(">>> Lives remaining: %d <<<\n", game.player.lives);
            }else if(movement == 2){
                // Hit a wall - reduce lives
                game.player.lives--;
                printf("\n>>> Invalid move! You hit a wall. (-1 Life) <<<\n");
                printf(">>> Lives remaining: %d <<<\n", game.player.lives);
            }

            displayGame(&game);
            fileLogging(&game, turns);

            if (game.player.lives <= 0) {
                printf("\n");
                printf("************ MISSION FAILED - GAME OVER ************\n\n");
                printf("You ran out of lives!\n");
                printf("Final Details: Intel Collected: %d/3\n", game.player.intel);
                printf("****************************************************\n");
                gameOver = 1;
            }

            int winStatus = checkWinCondition(&game);
            if (winStatus == 1) {
                printf("\n");
                printf("************ MISSION COMPLETE - YOU WIN! ************\n\n");
                printf("Congratulations! You collected all Intel and\n");
                printf("reached the extraction point successfully!\n");
                printf("Final Details: Turns: %d | Lives Remaining: %d\n", turns, game.player.lives);
                printf("*****************************************************\n");
                gameOver = 1;
            } else if (winStatus == -1) {
                printf("\n");
                printf("************ MISSION FAILED - GAME OVER ************\n\n");
                printf("You reached the extraction point without collecting\n");
                printf("all required Intel!\n");
                printf("Final Details: Intel Collected: %d/3 | Lives remaining: %d\n", game.player.intel, game.player.lives);
                printf("*****************************************************\n");
                gameOver = 1;
            }

        }
    }

    freeMemory(&game);

    return 0;
}

//********************************************************************************************************************************************
//Functions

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
    printf("**** Player Information ****\n");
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
    game->grid[game->player.y][game->player.x] = game->player.symbol;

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
	    game->extractY = y;
            game->extractX = x;
            placed = 1;
        }
    }

    // Placing walls (#) - about 1/6 of the grid size
    int wallNumber = (size*size) / 6;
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

int validateMovement(Game* game, int newX, int newY){
    if(newY < 0 || newY == game->size || newX < 0 || newX == game->size) {
        return 1;  // Returning 1 if out of borders
    }

    // Check if move hits a wall
    if(game->grid[newY][newX] == '#'){
        return 2;  // Returning 2 if hit a wall
    }

    return 0;
}

void updatePlayerState(Game* game, int newX, int newY){
    char targetCell = game->grid[newY][newX];

    game->grid[game->player.y][game->player.x] = '.';

    if (targetCell == 'I') {
        game->player.intel++;
        printf("\n>>> Intel collected! Total Intel: %d/3 <<<\n", game->player.intel);
    } else if (targetCell == 'L') {
        game->player.lives++;
        printf("\n>>> Life collected! Total Lives: %d <<<\n", game->player.lives);
    }

    // Update player new position
    game->player.x = newX;
    game->player.y = newY;
    game->grid[newY][newX] = game->player.symbol;
}

int checkWinCondition(Game* game){
    // Check if player is at extraction point
    if (game->player.x == game->extractX && game->player.y == game->extractY) {
        if (game->player.intel == 3) {
            return 1;  // Returning 1 if player has all the intel at the extraction
        } else {
            return -1;  // Returning -1 if player reached the extraction without all intel
        }
    }
    return 0;
}

void freeMemory(Game* game){
    // Free rows
    for (int i = 0; i < game->size; i++) {
        free(game->grid[i]);
    }

    // Free the pointers to the rows
    free(game->grid);
}

void fileLogging(Game* game, int turns){
    FILE* file = fopen("game_log.txt", "a");
    if (file == NULL) {
        printf("Warning: Could not open log file.\n");
        return;
    }

    // Writing player infomation in each turn
    fprintf(file, "****************************************\n");
    fprintf(file, "Turn: %d\n", turns);
    fprintf(file, "Player: %c\n", game->player.symbol);
    fprintf(file, "Position: (%d, %d)\n", game->player.x, game->player.y);
    fprintf(file, "Lives: %d | Intel: %d/3\n",
            game->player.lives,
            game->player.intel);
    fprintf(file, "****************************************\n");

    // printing grid
    for (int i = 0; i < game->size; i++) {
        for (int j = 0; j < game->size; j++) {
            fprintf(file, "+---");
        }
        fprintf(file, "+\n");

        for (int j = 0; j < game->size; j++) {
            fprintf(file, "| %c ", game->grid[i][j]);
        }
        fprintf(file, "|\n");
    }

    for (int j = 0; j < game->size; j++) {
        fprintf(file, "+---");
    }
    fprintf(file, "+\n");
    fprintf(file, "\n");

    fclose(file);
}

