#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

// Constants
#define mapsize 15
#define treasures 12
#define traps 10
#define health_packs 5
#define Keys 3
#define doors 3
#define maxplayers 3 

// Player Structure Definition
typedef struct {
    char name[50];
    int row;
    int col;
    int score;
    int health;
    int keys;
    char symbol;
} Player;

// Global Variables
char map[mapsize][mapsize];
int hiddenTraps[mapsize][mapsize]; // 1 if trap exists, 0 otherwise
Player players[maxplayers];
int activeTreasures = treasures;

// Function Prototypes
void initializeMap(); //void performs actions and does not return any value
void placeEntities(char symbol, int count);
void placeTraps();
void placePlayers();
void printMap();
int isValidMove(int row, int col);
void movePlayer(int playerIndex);
void processTile(int playerIndex, int row, int col);
void saveGame();
void loadGame();
void showScores();

int main() {
    srand(time(NULL)); // Seed for random number generation
    int choice;

    printf("=== QUEST FOR THE LOST TREASURE ===\n");
    printf("1) New Game\n");
    printf("2) Load Game\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar(); // Clear newline buffer because fgets will be used next for player names

    if (choice == 2) {
        loadGame();
    } else {
        // Initialize Player 1
        printf("\nEnter 1st player Name: ");
        fgets(players[0].name, 50, stdin); // stdin keyboard input
        players[0].name[strcspn(players[0].name, "\n")] = 0; // Remove newline
        players[0].health = 100;
        players[0].score = 0;
        players[0].keys = 0;
        players[0].symbol = '1';

        // Initialize Player 2
        printf("Enter 2nd player Name: ");
        fgets(players[1].name, 50, stdin);
        players[1].name[strcspn(players[1].name, "\n")] = 0;
        players[1].health = 100;
        players[1].score = 0;
        players[1].keys = 0;
        players[1].symbol = '2';

        // Initialize Player 3
        printf("Enter 3rd player Name: ");
        fgets(players[2].name, 50, stdin);
        players[2].name[strcspn(players[2].name, "\n")] = 0;
        players[2].health = 100;
        players[2].score = 0;
        players[2].keys = 0;
        players[2].symbol = '3';

        initializeMap(); //calling the function to initialize the map and place entities
    }

    // Main Game Loop
    while (1) {
        // Check if all players are eliminated or all treasures are collected
        int alivePlayers = 0;
        for (int i = 0; i < maxplayers; i++) {
            if (players[i].health > 0) alivePlayers++;
        }

        if (alivePlayers == 0 || activeTreasures == 0) {
            break;
        }

        // Execute Round
        for (int i = 0; i < maxplayers; i++) {
            if (players[i].health > 0) {
                printMap();
                movePlayer(i);
            }
        }

        //Save after each full round
        char saveChoice;
        printf("\nRound completed.Save and quit? (y/n): ");
        scanf(" %c", &saveChoice);
        if (tolower(saveChoice) == 'y') {
            saveGame();
            printf("Game saved successfully. \n");
            return 0;
        }
    }

    // Game Finished
    showScores();
    return 0;
}

// 1. Build and fill map borders and random interior entities
void initializeMap() {
    // Fill background with empty spaces
    for (int r = 0; r < mapsize; r++) {
        for (int c = 0; c < mapsize; c++) {
            if (r == 0 || r == mapsize - 1 || c == 0 || c == mapsize - 1) {
                map[r][c] = '#'; // Border walls
            } else {
                map[r][c] = ' ';
                hiddenTraps[r][c] = 0; // Initialize trap map to 0
            }
        }
    }

    // Randomly place interior entities on empty squars
    placeEntities('#', 30); // 30 Interior walls
    placeEntities('T', treasures);
    placeEntities('H', health_packs);
    placeEntities('K', Keys);
    placeEntities('D', doors);
    placeTraps();
    placePlayers();
}

// Helper to distribute items across empty map locations randomly
void placeEntities(char symbol, int count) {
    int placed = 0;
    while (placed < count) {
        int r = rand() % (mapsize - 2) + 1; // Avoid outer borders
        int c = rand() % (mapsize - 2) + 1;

        if (map[r][c] == ' ') {
            map[r][c] = symbol;
            placed++;
        }
    }
}

// Traps are hidden, so they are mapped onto a hidden grid layer
void placeTraps() {
    int placed = 0;
    while (placed < traps) {
        int r = rand() % (mapsize - 2) + 1;
        int c = rand() % (mapsize - 2) + 1;

        // Traps occupy visually 'empty' looking cells
        if (map[r][c] == ' ' && hiddenTraps[r][c] == 0) {
            hiddenTraps[r][c] = 1;
            placed++;
        }
    }
}

// Assign starting coordinates to active players
void placePlayers() {
    for (int i = 0; i < maxplayers; i++) {
        int placed = 0;
        while (!placed) {
            int r = rand() % (mapsize - 2) + 1;
            int c = rand() % (mapsize - 2) + 1;

            if (map[r][c] == ' ') {
                players[i].row = r;
                players[i].col = c;
                map[r][c] = players[i].symbol;
                placed = 1;
            }
        }
    }
}

// Standard display grid and current status boards
void printMap() {
    printf("\n=============================================\n");
    for (int r = 0; r < mapsize; r++) {
        for (int c = 0; c < mapsize; c++) {
            printf("%c ", map[r][c]);
        }
        printf("\n");
    }
    printf("=============================================\n");
    printf("Remaining Treasures on Board: %d\n", activeTreasures);
    
    for (int i = 0; i < maxplayers; i++) {
        printf("%s (%c) -> HP: %d | Score: %d | Keys: %d\n", 
               players[i].name, players[i].symbol, players[i].health, players[i].score, players[i].keys);
    }
    printf("=============================================\n");
}

// Checks boundaries and obstacles
int isValidMove(int row, int col) {
    if (row < 0 || row >= mapsize || col < 0 || col >= mapsize) {
        return 0; // Out of bounds
    }
    if (map[row][col] == '#') {
        return 0; // Hit a wall
    }
    return 1;
}

// Initializing WASD movements
void movePlayer(int playerIndex) {
    char moves[20];
    printf("\n%s's Turn (%c). Enter up to 4 moves (W/A/S/D): ", players[playerIndex].name, players[playerIndex].symbol);
    scanf("%s", moves);

    if (strlen(moves) > 4) {
        printf("Warning: Turn cancelled! You cannot enter more than 4 moves.\n");
        return;
    }

    for (int i = 0; i < strlen(moves); i++) {
        char move = tolower(moves[i]);
        int nextRow = players[playerIndex].row;
        int nextCol = players[playerIndex].col;

        if (move == 'w') nextRow--;
        else if (move == 's') nextRow++;
        else if (move == 'a') nextCol--;
        else if (move == 'd') nextCol++;
        else {
            printf("Warning: Invalid move character '%c' skipped.\n", moves[i]);
            continue;
        }

        // Hitting boundaries
        if (!isValidMove(nextRow, nextCol)) {
            printf("Move '%c' blocked by wall or out of bounds!\n", moves[i]);
            continue;
        }

        // Doors
        if (map[nextRow][nextCol] == 'D') {
            if (players[playerIndex].keys > 0) {
                players[playerIndex].keys--;
                map[nextRow][nextCol] = ' '; // Unlock door permanently
                printf("Unlocked a door!\n");
            } else {
                printf("Locked Door! You need a key to cross.\n");
                continue; // Move skipped
            }
        }

        // Leave original position tile empty if another player isn't parked there
        map[players[playerIndex].row][players[playerIndex].col] = ' ';

        // Move player to new position coordinates
        players[playerIndex].row = nextRow;
        players[playerIndex].col = nextCol;

        // Process step item pickups or trap triggers
        processTile(playerIndex, nextRow, nextCol);

        // Put the player symbol on their current coordinates
        map[players[playerIndex].row][players[playerIndex].col] = players[playerIndex].symbol;
        
        // Check if player perished mid-turn from a trap
        if (players[playerIndex].health <= 0) {
            printf("%s has been eliminated!\n", players[playerIndex].name);
            map[players[playerIndex].row][players[playerIndex].col] = ' ';
            break;
        }
    }
}

// Process encounters sequentially as per strict game specifications
void processTile(int playerIndex, int row, int col) {
    // 1. Hidden Trap Evaluation
    if (hiddenTraps[row][col] == 1) {
        players[playerIndex].health -= 20;
        hiddenTraps[row][col] = 0; // Deactivate trap
        printf("Ouch! Triggered a hidden trap (-20 HP).\n");
    }

    // 2. Treasure Pickup
    if (map[row][col] == 'T') {
        players[playerIndex].score += 10;
        activeTreasures--;
        printf("Found a treasure! (+10 Score).\n");
    }

    // 3. Health Kit Recovery
    if (map[row][col] == 'H') {
        players[playerIndex].health += 20;
        if (players[playerIndex].health > 100) {
            players[playerIndex].health = 100; // Cap health at 100
        }
        printf("Picked up a Health Pack (+20 HP).\n");
    }

    // 4. Key Retrieval
    if (map[row][col] == 'K') {
        players[playerIndex].keys++;
        printf("Picked up a Key!\n");
    }
}

// Writes current session data structures out to binary file formats
void saveGame() {
    FILE *fp = fopen("savegame.dat", "wb");
    if (fp == NULL) {
        printf("Error: Could not save the game.\n");
        return;
    }

    // Save dynamic components systematically
    fwrite(&activeTreasures, sizeof(int), 1, fp);
    fwrite(players, sizeof(Player), maxplayers , fp);
    fwrite(map, sizeof(char), mapsize * mapsize, fp);
    fwrite(hiddenTraps, sizeof(int), mapsize * mapsize, fp);

    fclose(fp);
}

// Loading game
void loadGame() {
    FILE *fp = fopen("savegame.dat", "rb");
    if (fp == NULL) {
        printf("No valid save file found! Starting a new game...\n");
        // Initialize standard default fallback for 3 players
        printf("\nEnter 1st Player Name: ");
        fgets(players[0].name, 50, stdin);
        players[0].name[strcspn(players[0].name, "\n")] = 0;
        players[0].health = 100; players[0].score = 0; players[0].keys = 0; players[0].symbol = '1';

        printf("Enter 2nd Player Name: ");
        fgets(players[1].name, 50, stdin);
        players[1].name[strcspn(players[1].name, "\n")] = 0;
        players[1].health = 100; players[1].score = 0; players[1].keys = 0; players[1].symbol = '2';

        printf("Enter 3rd Player Name: ");
        fgets(players[2].name, 50, stdin);
        players[2].name[strcspn(players[2].name, "\n")] = 0;
        players[2].health = 100; players[2].score = 0; players[2].keys = 0; players[2].symbol = '3';

        initializeMap();
        return;
    }

    fread(&activeTreasures, sizeof(int), 1, fp);
    fread(players, sizeof(Player), maxplayers , fp);
    fread(map, sizeof(char), mapsize * mapsize, fp);
    fread(hiddenTraps, sizeof(int), mapsize * mapsize, fp);

    fclose(fp);
    printf("Game file loaded successfully!\n");
}

// Showing scores
void showScores() {
    printf("\n=============================================\n");
    printf("                 GAME OVER                   \n");
    printf("=============================================\n");

    // Add HP End Game Bonuses
    for (int i = 0; i < maxplayers; i++) {
        if (players[i].health > 0) {
            int bonus = players[i].health / 2;
            players[i].score += bonus;
            printf("%s received a survival bonus of %d points!\n", players[i].name, bonus);
        }
    }

    //  Bubble Sort to sort all 3 players by score
    for (int i = 0; i < maxplayers - 1; i++) {
        for (int j = 0; j < maxplayers - i - 1; j++) {
            if (players[j].score < players[j + 1].score) {
                Player temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
        }
    }

    // Leaderboard
    printf("\n--- FINAL LEADERBOARD ---\n");
    for (int i = 0; i < maxplayers; i++) {
        printf("%d. %s - Final Score: %d\n", i + 1, players[i].name, players[i].score);
    }

    printf("=============================================\n");
}
