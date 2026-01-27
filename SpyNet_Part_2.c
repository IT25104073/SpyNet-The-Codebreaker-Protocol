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
    Player players[2]; //changed to 2
    int numPlayers;   //newly added   
    int currentTurn;  //newly added (0 or 1)
    int extractX;
    int extractY;
    } Game;

//******Function Prototypes******
void initializeGame(Game* game, int size);
void displayGame(Game* game);
void randomPlacing(Game* game);
char acceptInput();
int validateMovement(Game* game, int newX, int newY);
void updatePlayerState(Game* game, int newX, int newY, int playerIndex);
int checkWinCondition(Game* game, int playerIndex);
void freeMemory(Game* game);
void fileLogging(Game* game, int turns);
int getPlayerType();
int checkGameOver(Game* game);
void computerMove(Game* game, int playerIndex);

int main(){

    Game game;
    int gridSize;
    int turns = 0;
    int gameOver = 0;
    int playerType; // 1 = Human vs Human, 2 = Human vs Computer

    srand(time(NULL));

    printf("**** SpyNet - The Codebreaker Protocol (Part 2: Two-Player)****\n\n");

    // Getting player type selection
    playerType = getPlayerType();

    printf("Enter N to generate the grid(5<=N<=15)\n");
    printf("Grid will be N*N square\n\n");
    printf("Enter N: ");
    scanf("%d", &gridSize);

    if(gridSize < 5 || gridSize > 15){
        printf("Invalid N! Must be(5<=N<=15)");
        return 1;

    }

    initializeGame(&game, gridSize);

    game.numPlayers = 2;  // 2 players(@ and &)
    game.currentTurn = 0;  // Player 1 starts

    displayGame(&game);
    fileLogging(&game, turns);

    while(!gameOver){
        turns++;
        int currentPlayer = game.currentTurn;

        // Skip if current player is inactive
        if(!game.players[currentPlayer].active){
            // Switch to the other player
            game.currentTurn = (game.currentTurn + 1) % 2; // using %2 beacause we only have two players
            
            // Check if game is over
            int gameStatus = checkGameOver(&game);
            if(gameStatus != -1){
                gameOver = 1;
                if(gameStatus == 0){
                    printf("\n************ Player 1 (@) WINS! ************\n");
                    printf("Player 2 is eliminated!\n");
                }else if(gameStatus == 1){
                    printf("\n************ Player 2 (&) WINS! ************\n");
                    printf("Player 1 is eliminated!\n");
                }else{
                    printf("\n************ GAME OVER - Both players eliminated ************\n");
                }
            }
            continue;
        }

        printf("\nTurn %d: Player %d (%c) \n", turns, currentPlayer + 1, game.players[currentPlayer].symbol);
        
        char input;
        int newX = game.players[currentPlayer].x;
        int newY = game.players[currentPlayer].y;
        int validInput = 1;
        
        // Get input (human or computer)
        if(currentPlayer == 0 || playerType == 1){
            // Human player
            input = acceptInput();
            input = toupper(input);
        }else{
            // Computer player (Player 2)
            computerMove(&game, currentPlayer);
            displayGame(&game);
            fileLogging(&game, turns);

            // Check win/loss condition after computer move
            if (game.players[currentPlayer].lives <= 0) {
                printf("\n>>> Player %d ran out of lives! <<<\n", currentPlayer + 1);
                game.players[currentPlayer].active = 0;
            }
            
            int winStatus = checkWinCondition(&game, currentPlayer);
            if (winStatus == 1) {
                printf("\n************ Player %d (%c) WINS! ************\n", 
                       currentPlayer + 1, game.players[currentPlayer].symbol);
                printf("Collected all Intel and reached extraction!\n");
                gameOver = 1;
            } else if (winStatus == -1) {
                printf("\n>>> Player %d reached extraction without all Intel! <<<\n", currentPlayer + 1);
                game.players[currentPlayer].active = 0;
            }
            
            // Switch turn
            game.currentTurn = (game.currentTurn + 1) % 2;
            continue;
        }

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
                printf("\n>>> Player %d quit the game. <<<\n", currentPlayer + 1);
                game.players[currentPlayer].active = 0;
                game.currentTurn = (game.currentTurn + 1) % 2;
                continue;
            default:   // Invalid input
                printf("\n>>> Invalid input! Use W/A/S/D to move or Q to quit. <<<\n");
                validInput = 0;
                continue;
        }

        if(validInput){
            int movement = validateMovement(&game, newX, newY);
            if(movement == 0){
                updatePlayerState(&game, newX, newY, currentPlayer);
            }else if(movement == 1){
                // Hit a boundary - reduce lives
                game.players[currentPlayer].lives--;
                printf("\n>>> Invalid move! You hit a boundary. (-1 Life) <<<\n");
                printf(">>> Lives remaining: %d <<<\n", game.players[currentPlayer].lives);
            }else if(movement == 2){
                // Hit a wall - reduce lives
                game.players[currentPlayer].lives--;
                printf("\n>>> Invalid move! You hit a wall. (-1 Life) <<<\n");
                printf(">>> Lives remaining: %d <<<\n", game.players[currentPlayer].lives);
            }

            displayGame(&game);
            fileLogging(&game, turns);

            // Check if player ran out of lives
            if (game.players[currentPlayer].lives <= 0) {
                printf("\n>>> Player %d ran out of lives! <<<\n", currentPlayer + 1);
                game.players[currentPlayer].active = 0;
            }

            // Check win/loss conditions
            int winStatus = checkWinCondition(&game, currentPlayer);
            if (winStatus == 1) {
                printf("\n************ Player %d (%c) WINS! ************\n", currentPlayer + 1, game.players[currentPlayer].symbol);
                printf("Collected all Intel and reached extraction!\n");
                printf("Final Details: Turns: %d | Lives Remaining: %d\n", turns, game.players[currentPlayer].lives);
                gameOver = 1;
            } else if (winStatus == -1) {
                printf("\n>>> Player %d reached extraction without all Intel! <<<\n", 
                       currentPlayer + 1);
                game.players[currentPlayer].active = 0;
            }
        }

        // Check if game over
        int gameStatus = checkGameOver(&game);
        if(gameStatus != -1){
            gameOver = 1;
            if(gameStatus == 0){
                printf("\n************ Player 1 (@) WINS! ************\n");
                printf("Player 2 is eliminated!\n");
            }else if(gameStatus == 1){
                printf("\n************ Player 2 (&) WINS! ************\n");
                printf("Player 1 is eliminated!\n");
            }else{
                printf("\n************ GAME OVER - Both players eliminated ************\n");
            }
        }
        
        // Switch turn
        game.currentTurn = (game.currentTurn + 1) % 2;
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

    // Initialize Player 1 (@)
    game->players[0].lives = 3;
    game->players[0].intel = 0;
    game->players[0].active = 1;
    game->players[0].symbol = '@';

     // Initialize Player 2 (&)
    game->players[1].lives = 3;
    game->players[1].intel = 0;
    game->players[1].active = 1;
    game->players[1].symbol = '&';

    // Placing game components randomly on the grid
    randomPlacing(game);

}

void displayGame(Game* game){
    int i, j; //i-rows, j-columns
    int size = game->size;

    printf("\n");
    printf("=============================================================================================\n");
    printf("**** Player Information ****\n");
    printf("Player 1(%c):| Lives: %d | Intel: %d/3 | Status: %s \n\n", game->players[0].symbol, game->players[0].lives, game->players[0].intel, game->players[0].active? "Active" : "Inactive");

    printf("Player 2(%c):| Lives: %d | Intel: %d/3 | Status: %s \n\n", game->players[1].symbol, game->players[1].lives, game->players[1].intel, game->players[1].active? "Active" : "Inactive");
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

    // Placing player 1 (@) at random position
    game->players[0].x = rand() % size;
    game->players[0].y = rand() % size;
    game->grid[game->players[0].y][game->players[0].x] = game->players[0].symbol;

    // Placing Player 2 (&) at random position 
    placed = 0;
    while(placed == 0){
        game->players[1].x = rand() % size;
        game->players[1].y = rand() % size;
        if(game->grid[game->players[1].y][game->players[1].x] == '.'){
            game->grid[game->players[1].y][game->players[1].x] = game->players[1].symbol;
            placed = 1;
        }
    }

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

void updatePlayerState(Game* game, int newX, int newY, int playerIndex){
    char targetCell = game->grid[newY][newX];

    game->grid[game->players[playerIndex].y][game->players[playerIndex].x] = '.';

    if (targetCell == 'I') {
        game->players[playerIndex].intel++;
        printf("\n>>> Player %d collected Intel! Total: %d/3 <<<\n", playerIndex + 1, game->players[playerIndex].intel);
    } else if (targetCell == 'L') {
        game->players[playerIndex].lives++;
        printf("\n>>> Player %d collected a Life! Total Lives: %d <<<\n", playerIndex + 1, game->players[playerIndex].lives);
    }

    // Check if another player is at target position
    for(int i = 0; i < 2; i++){
        if(i != playerIndex && game->players[i].active){
            if(game->players[i].x == newX && game->players[i].y == newY){
                // Don't overwrite other player - invalid move
                game->grid[game->players[playerIndex].y][game->players[playerIndex].x] = game->players[playerIndex].symbol;
                return;
            }
        }
    }

    // Update player new position
    game->players[playerIndex].x = newX;
    game->players[playerIndex].y = newY;
    game->grid[newY][newX] = game->players[playerIndex].symbol;
}

int checkWinCondition(Game* game, int playerIndex){
    // Check if player is at extraction point
    if (game->players[playerIndex].x == game->extractX && game->players[playerIndex].y == game->extractY) {
        if (game->players[playerIndex].intel == 3) {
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

    // Writing player information in each turn
    fprintf(file, "****************************************\n");
    fprintf(file, "Turn: %d\n", turns);
    fprintf(file, "Current Player: %c\n", game->players[game->currentTurn].symbol);
    fprintf(file, "\nPlayer 1 (@):\n");
    fprintf(file, "  Lives: %d | Intel: %d/3 | Status: %s\n", 
            game->players[0].lives, 
            game->players[0].intel,
            game->players[0].active ? "Active" : "Inactive");
    fprintf(file, "Player 2 (&):\n");
    fprintf(file, "  Lives: %d | Intel: %d/3 | Status: %s\n", 
            game->players[1].lives, 
            game->players[1].intel,
            game->players[1].active ? "Active" : "Inactive");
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

// Get player type selection
int getPlayerType(){
    int choice;
    
    printf("Select Game Mode:\n");
    printf("1. Human vs Human\n");
    printf("2. Human vs Computer\n");
    printf("Enter choice (1 or 2): ");
    scanf("%d", &choice);
    
    while(choice != 1 && choice != 2){
        printf("Invalid choice! Enter 1 or 2: ");
        scanf("%d", &choice);
    }
    
    return choice;
}

int checkGameOver(Game* game){
    int activePlayers = 0;
    int lastActivePlayer = -1;
    
    for(int i = 0; i < 2; i++){
        if(game->players[i].active){
            activePlayers++;
            lastActivePlayer = i;
        }
    }
    
    if(activePlayers == 0){
        return 2;  // Both eliminated
    }else if(activePlayers == 1){
        return lastActivePlayer;  // Last player wins
    }
    
    return -1;  // Game continues
}

//random movement for computer
void computerMove(Game* game, int playerIndex){
    int newX = game->players[playerIndex].x;
    int newY = game->players[playerIndex].y;
        
        // pick random direction
        int direction = rand() % 4;
        
        if(direction == 0){
            newY--;  // up
        }
        else if(direction == 1){
            newY++;  // down
        }
        else if(direction == 2){
            newX--;  // left
        }
        else{
            newX++;  // right
        }

        int movement = validateMovement(game, newX, newY);
        if(movement == 0){
            updatePlayerState(game, newX, newY, playerIndex);
            switch(direction){
                case 0:
                printf("Computer moved up");
                break;
                case 1:
                printf("Computer moved down");
                break;
                case 2:
                printf("Computer moved left");
                break;
                case 3:
                printf("Computer moved right");
                break;}
            }else if(movement == 1){
            // Hit a boundary - reduce lives
                game->players[playerIndex].lives--;
                printf("\n>>> Invalid move! Computer hit a boundary. (-1 Life) <<<\n");
                printf(">>> Lives remaining: %d <<<\n", game->players[playerIndex].lives);
        }else if(movement == 2){
            // Hit a wall - reduce lives
                game->players[playerIndex].lives--;
                printf("\n>>> Invalid move! Computer hit a wall. (-1 Life) <<<\n");
                printf(">>> Lives remaining: %d <<<\n", game->players[playerIndex].lives);
        }
}
