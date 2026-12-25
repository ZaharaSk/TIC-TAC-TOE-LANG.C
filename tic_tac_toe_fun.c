#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define SIZE 3
#define NAME_LENGTH 30

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[1;31m"
#define CYAN    "\033[1;36m"
#define YELLOW  "\033[1;33m"
#define GREEN   "\033[1;32m"
#define MAGENTA "\033[1;35m"
#define BLUE    "\033[1;34m"
#define DIM     "\033[2m"

/* Information about one player. */
typedef struct {
    char name[NAME_LENGTH];
    char symbol;
} Player;

/* Function declarations. */
int readInteger(const char prompt[]);
void readName(const char prompt[], char name[], int size);
char readSymbol(void);
void pauseMilliseconds(int milliseconds);
void clearScreen(void);
void showIntro(void);
void showMenu(void);
void showComputerThinking(void);
void showWinnerAnimation(char symbol);
void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE], char symbol);
int isBoardFull(char board[SIZE][SIZE]);
void humanMove(char board[SIZE][SIZE], Player player);
void randomComputerMove(char board[SIZE][SIZE], Player computer);
int findWinningMove(char board[SIZE][SIZE], char symbol);
void strategicComputerMove(char board[SIZE][SIZE], Player human, Player computer);
void playGame(Player players[2], int versusComputer, int computerLevel);
void startGame(int versusComputer);

/*
 * A short delay for the terminal animations.
 * clock() is part of the C standard library, so no extra library is needed.
 * These delays are deliberately short because clock() waits by using CPU time.
 */
void pauseMilliseconds(int milliseconds)
{
    clock_t start = clock();
    clock_t duration = (clock_t)((milliseconds / 1000.0) * CLOCKS_PER_SEC);

    while ((clock() - start) < duration) {
        /* Wait for the requested animation time. */
    }
}

/* Clear the terminal and move the cursor to the top-left corner. */
void clearScreen(void)
{
    printf("\033[2J\033[H");
    fflush(stdout);
}

/* Display a small animated welcome screen. */
void showIntro(void)
{
    int i;

    clearScreen();
    printf("%s", BLUE);
    printf("  ============================================\n");
    printf("              TIC - TAC - TOE\n");
    printf("  ============================================\n");
    printf("%s", RESET);
    printf("\n                 %sX%s   %sO%s   %sX%s\n\n", RED, RESET, CYAN, RESET, RED, RESET);
    printf("          Made by Fatmata Sako and Sukhleen Kaur :)\n");
    printf("       Ready for a little game?\n\n");

    printf("          Starting the game ");
    fflush(stdout);
    for (i = 0; i < 6; i++) {
        printf(".");
        fflush(stdout);
        pauseMilliseconds(150);
    }

    printf("\n\n          %sLET'S PLAY!%s\n", GREEN, RESET);
    pauseMilliseconds(650);
}

/* Display the main menu. */
void showMenu(void)
{
    clearScreen();
    printf("%s", BLUE);
    printf("  ============================================\n");
    printf("                 TIC - TAC - TOE\n");
    printf("  ============================================\n");
    printf("%s", RESET);
    printf("\n  %s1.%s Player versus player\n", YELLOW, RESET);
    printf("  %s2.%s Player versus computer\n", YELLOW, RESET);
    printf("  %s3.%s Exit\n\n", YELLOW, RESET);
}

/* Read a whole number and reject entries such as 2.5 or 2abc. */
int readInteger(const char prompt[])
{
    char line[100];
    char extra;
    int value;

    while (1) {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nNo more input. The program will close.\n");
            exit(EXIT_SUCCESS);
        }


        if (strchr(line, '\n') == NULL) {
            int character;
            while ((character = getchar()) != '\n' && character != EOF) {
                /* Discard extra characters. */
            }
        }

        if (sscanf(line, "%d %c", &value, &extra) == 1) {
            return value;
        }

        printf("%sInvalid input. Please enter a whole number only.%s\n", RED, RESET);
    }
}

/* Read a player's name into a character array. */
void readName(const char prompt[], char name[], int size)
{
    int i;
    int onlySpaces;

    while (1) {
        printf("%s", prompt);

        if (fgets(name, size, stdin) == NULL) {
            printf("\nNo more input. The program will close.\n");
            exit(EXIT_SUCCESS);
        }

        if (strchr(name, '\n') == NULL) {
            int character;
            while ((character = getchar()) != '\n' && character != EOF) {
                /* Discard the rest of the name. */
            }
        }

        name[strcspn(name, "\n")] = '\0';

        onlySpaces = 1;
        for (i = 0; name[i] != '\0'; i++) {
            if (name[i] != ' ' && name[i] != '\t') {
                onlySpaces = 0;
            }
        }

        if (name[0] != '\0' && onlySpaces == 0) {
            return;
        }

        printf("%sThe name cannot be empty. Please try again.%s\n", RED, RESET);
    }
}

/* Ask the human to choose X or O. The computer receives the other symbol. */
char readSymbol(void)
{
    char line[32];
    char symbol;
    char extra;

    while (1) {
        printf("Choose your symbol (%sX%s or %sO%s): ", RED, RESET, CYAN, RESET);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nNo more input. The program will close.\n");
            exit(EXIT_SUCCESS);
        }

        if (sscanf(line, " %c %c", &symbol, &extra) == 1) {
            symbol = (char)toupper((unsigned char)symbol);

            if (symbol == 'X' || symbol == 'O') {
                return symbol;
            }
        }

        printf("%sPlease enter only X or O.%s\n", RED, RESET);
    }
}

/* Show a short spinner while the computer is choosing its move. */
void showComputerThinking(void)
{
    const char spinner[] = {'|', '/', '-', '\\'};
    int i;

    printf("%sComputer is thinking ", YELLOW);
    fflush(stdout);

    for (i = 0; i < 12; i++) {
        printf("%c", spinner[i % 4]);
        fflush(stdout);
        pauseMilliseconds(90);
        printf("\b");
    }

    printf("ready!%s\n", RESET);
}

/* Celebrate the winner with a simple terminal animation. */
void showWinnerAnimation(char symbol)
{
    int i;
    const char *colour = (symbol == 'X') ? RED : CYAN;

    for (i = 0; i < 3; i++) {
        if (i == 0) {
            printf("\r%s        *  %c WINS!  *          %s", colour, symbol, RESET);
        } else if (i == 1) {
            printf("\r%s     *  *  %c WINS!  *  *       %s", colour, symbol, RESET);
        } else {
            printf("\r%s  *  *  *  *  %c WINS!  *  *  *  *%s\n", colour, symbol, RESET);
        }
        fflush(stdout);
        pauseMilliseconds(260);
    }
}

/* Put a space in every cell to start a new game. */
void initializeBoard(char board[SIZE][SIZE])
{
    int row;
    int column;

    for (row = 0; row < SIZE; row++) {
        for (column = 0; column < SIZE; column++) {
            board[row][column] = ' ';
        }
    }
}

/* Display a colourful board. Empty cells are shown as dots. */
void displayBoard(char board[SIZE][SIZE])
{
    int row;
    int column;

    clearScreen();
    printf("%s", MAGENTA);
    printf("  ============================================\n");
    printf("                    TIC-TAC-TOE \n");
    printf("  ============================================\n");
    printf("%s", RESET);

    printf("\n                  X = column\n");
    printf("                    1   2   3\n");
    printf("                 +---+---+---+\n");

    for (row = 0; row < SIZE; row++) {
        printf("           Y  %d   |", row + 1);

        for (column = 0; column < SIZE; column++) {
            if (board[row][column] == 'X') {
                printf(" %sX%s |", RED, RESET);
            } else if (board[row][column] == 'O') {
                printf(" %sO%s |", CYAN, RESET);
            } else {
                printf(" %s.%s |", DIM, RESET);
            }
        }

        printf("\n                 +---+---+---+\n");
    }

    printf("\n");
}

/* Check the three rows, three columns and two diagonals. */
int checkWinner(char board[SIZE][SIZE], char symbol)
{
    int i;

    for (i = 0; i < SIZE; i++) {
        /* Check one row. */
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol) {
            return 1;
        }

        /* Check one column. */
        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol) {
            return 1;
        }
    }

    /* Check the two diagonals. */
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        return 1;
    }

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return 1;
    }

    return 0;
}

/* Return 1 when no empty cell remains; otherwise return 0. */
int isBoardFull(char board[SIZE][SIZE])
{
    int row;
    int column;

    for (row = 0; row < SIZE; row++) {
        for (column = 0; column < SIZE; column++) {
            if (board[row][column] == ' ') {
                return 0;
            }
        }
    }

    return 1;
}

/* Ask the same human player again until the move is valid. */
void humanMove(char board[SIZE][SIZE], Player player)
{
    int x;
    int y;

    printf("%s%s (%c), it is your turn!%s\n", BOLD, player.name, player.symbol, RESET);

    while (1) {
        x = readInteger("Enter X - column (1 to 3): ");
        y = readInteger("Enter Y - row (1 to 3): ");

        if (x < 1 || x > 3 || y < 1 || y > 3) {
            printf("%sInvalid coordinates. Both values must be between 1 and 3.%s\n\n", RED, RESET);
        } else if (board[y - 1][x - 1] != ' ') {
            printf("%sThat cell is already occupied. Choose another cell.%s\n\n", RED, RESET);
        } else {
            board[y - 1][x - 1] = player.symbol;
            return;
        }
    }
}

/* V1: select one of the currently empty cells at random. */
void randomComputerMove(char board[SIZE][SIZE], Player computer)
{
    int emptyRows[SIZE * SIZE];
    int emptyColumns[SIZE * SIZE];
    int emptyCount = 0;
    int row;
    int column;
    int choice;

    for (row = 0; row < SIZE; row++) {
        for (column = 0; column < SIZE; column++) {
            if (board[row][column] == ' ') {
                emptyRows[emptyCount] = row;
                emptyColumns[emptyCount] = column;
                emptyCount++;
            }
        }
    }

    if (emptyCount > 0) {
        choice = rand() % emptyCount;
        row = emptyRows[choice];
        column = emptyColumns[choice];
        board[row][column] = computer.symbol;
        printf("%s chooses column %d, row %d.\n",
               computer.name, column + 1, row + 1);
    }
}

/* Test an empty cell temporarily to see whether it completes a win. */
int findWinningMove(char board[SIZE][SIZE], char symbol)
{
    int r;
    int c;

    for (r = 0; r < SIZE; r++) {
        for (c = 0; c < SIZE; c++) {
            if (board[r][c] == ' ') {
                board[r][c] = symbol;

                if (checkWinner(board, symbol)) {
                    board[r][c] = ' ';
                    return r * SIZE + c;
                }

                board[r][c] = ' ';
            }
        }
    }

    return -1;
}

/* V2: win if possible, block the human, then prefer center and corners. */
void strategicComputerMove(char board[SIZE][SIZE], Player human, Player computer)
{
    int row;
    int column;
    int move;
    int r;
    int cornerRows[4] = {0, 0, 2, 2};
    int cornerColumns[4] = {0, 2, 0, 2};

    /* First priority: take a winning move. */
    move = findWinningMove(board, computer.symbol);
    if (move != -1) {
        row = move / SIZE;
        column = move % SIZE;
        board[row][column] = computer.symbol;
        printf("%s takes a winning move at column %d, row %d.\n",
               computer.name, column + 1, row + 1);
        return;
    }

    /* Second priority: stop the human from winning on the next turn. */
    move = findWinningMove(board, human.symbol);
    if (move != -1) {
        row = move / SIZE;
        column = move % SIZE;
        board[row][column] = computer.symbol;
        printf("%s blocks at column %d, row %d.\n",
               computer.name, column + 1, row + 1);
        return;
    }

    /* Third priority: take the center if it is free. */
    if (board[1][1] == ' ') {
        board[1][1] = computer.symbol;
        printf("%s takes the center.\n", computer.name);
        return;
    }

    /* Fourth priority: take an available corner. */
    for (r = 0; r < 4; r++) {
        row = cornerRows[r];
        column = cornerColumns[r];

        if (board[row][column] == ' ') {
            board[row][column] = computer.symbol;
            printf("%s takes a corner at column %d, row %d.\n",
                   computer.name, column + 1, row + 1);
            return;
        }
    }

    /* Last priority: choose the first remaining empty cell. */
    for (row = 0; row < SIZE; row++) {
        for (column = 0; column < SIZE; column++) {
            if (board[row][column] == ' ') {
                board[row][column] = computer.symbol;
                printf("%s chooses column %d, row %d.\n",
                       computer.name, column + 1, row + 1);
                return;
            }
        }
    }
}

/* Run one complete game. */
void playGame(Player players[2], int versusComputer, int computerLevel)
{
    char board[SIZE][SIZE];
    int currentPlayer;
    int firstTurn = 1;

    initializeBoard(board);

    /* Randomly choose player 1 or player 2 for every new game. */
    currentPlayer = rand() % 2;

    while (1) {
        displayBoard(board);

        if (firstTurn) {
            printf("%s starts and plays with %c!\n\n",
                   players[currentPlayer].name,
                   players[currentPlayer].symbol);
            firstTurn = 0;
        }

        printf("%sTurn: %s (%c)%s\n\n", BOLD,
               players[currentPlayer].name,
               players[currentPlayer].symbol, RESET);

        if (versusComputer && currentPlayer == 1) {
            showComputerThinking();

            if (computerLevel == 1) {
                randomComputerMove(board, players[1]);
            } else {
                strategicComputerMove(board, players[0], players[1]);
            }
            pauseMilliseconds(650);
        } else {
            humanMove(board, players[currentPlayer]);
        }

        /* Check for a win after every valid move. */
        if (checkWinner(board, players[currentPlayer].symbol)) {
            displayBoard(board);
            showWinnerAnimation(players[currentPlayer].symbol);
            printf("\n%sCongratulations, %s wins!%s\n",
                   GREEN, players[currentPlayer].name, RESET);
            break;
        }

        /* Check for a draw if nobody has won. */
        if (isBoardFull(board)) {
            displayBoard(board);
            printf("%s\n       IT'S A DRAW! GOOD GAME!\n%s", YELLOW, RESET);
            break;
        }

        /* Change player only after a valid move and when the game continues. */
        currentPlayer = 1 - currentPlayer;
    }

    printf("\nReturning to the main menu...\n");
    fflush(stdout);
    pauseMilliseconds(1100);
}

/* Ask for names and prepare the two players. */
void startGame(int versusComputer)
{
    Player players[2];
    int computerLevel = 1;

    if (versusComputer) {
        char humanSymbol;

        readName("Enter your name: ", players[0].name, NAME_LENGTH);
        humanSymbol = readSymbol();

        players[0].symbol = humanSymbol;
        strcpy(players[1].name, "Computer");
        players[1].symbol = (humanSymbol == 'X') ? 'O' : 'X';

        printf("\nYou will play as %s%c%s. The computer will play as %s%c%s.\n",
               humanSymbol == 'X' ? RED : CYAN, humanSymbol, RESET,
               players[1].symbol == 'X' ? RED : CYAN, players[1].symbol, RESET);

        printf("\nChoose your computer opponent:\n");
        printf("  1. Random opponent (V1)\n");
        printf("  2. Strategic opponent (V2)\n\n");

        while (1) {
            computerLevel = readInteger("Your choice: ");
            if (computerLevel == 1 || computerLevel == 2) {
                break;
            }
            printf("%sPlease choose 1 or 2.%s\n", RED, RESET);
        }
    } else {
        players[0].symbol = 'X';
        players[1].symbol = 'O';

        readName("Enter the name of player 1 (X): ",
                 players[0].name, NAME_LENGTH);
        readName("Enter the name of player 2 (O): ",
                 players[1].name, NAME_LENGTH);
    }

    playGame(players, versusComputer, computerLevel);
}

int main(void)
{
    int choice;

    srand((unsigned int)time(NULL));
    showIntro();

    while (1) {
        showMenu();
        choice = readInteger("Your choice: ");

        if (choice == 1) {
            startGame(0);
        } else if (choice == 2) {
            startGame(1);
        } else if (choice == 3) {
            clearScreen();
            printf("%sThanks for playing TIC-TAC-TOE!%s\n", MAGENTA, RESET);
            printf("Made by Fatmata and Sukleen. See you next time!\n");
            break;
        } else {
            printf("%sInvalid menu choice. Please choose 1, 2 or 3.%s\n", RED, RESET);
            pauseMilliseconds(900);
        }
    }

    return 0;
}
