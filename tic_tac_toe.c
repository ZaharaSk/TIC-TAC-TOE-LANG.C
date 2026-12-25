#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 3
#define NAME_LENGTH 30

/* Information about one player. */
typedef struct {
    char name[NAME_LENGTH];
    char symbol;
} Player;

/* Function declarations */
int readInteger(const char prompt[]);
void readName(const char prompt[], char name[], int size);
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

/* Read a whole number and reject non integers entries such as 2.5 or 2abc. */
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

        /* Clear the rest of an unusually long input line. */
        if (strchr(line, '\n') == NULL) {
            int character;
            while ((character = getchar()) != '\n' && character != EOF) {
                /* Discard extra characters. */
            }
        }

        if (sscanf(line, "%d %c", &value, &extra) == 1) {
            return value;
        }

        printf("Invalid input. Please enter a whole number only.\n");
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

        printf("The name cannot be empty. Please try again.\n");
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

/* Display the board with column (X) and row (Y) coordinates. */
void displayBoard(char board[SIZE][SIZE])
{
    int row;

    printf("\n       X (column)\n");
    printf("         1   2   3\n");
    printf("       +---+---+---+\n");

    for (row = 0; row < SIZE; row++) {
        printf(" Y  %d  | %c | %c | %c |\n",
               row + 1,
               board[row][0],
               board[row][1],
               board[row][2]);
        printf("       +---+---+---+\n");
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

    while (1) {
        printf("%s (%c), it is your turn.\n", player.name, player.symbol);
        x = readInteger("Enter X - column (1 to 3): ");
        y = readInteger("Enter Y - row (1 to 3): ");

        if (x < 1 || x > 3 || y < 1 || y > 3) {
            printf("Invalid coordinates. Both values must be between 1 and 3.\n\n");
        } else if (board[y - 1][x - 1] != ' ') {
            printf("That cell is already occupied. Choose another cell.\n\n");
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

    initializeBoard(board);

    /* Randomly choose player 1 or player 2 for every new game. */
    currentPlayer = rand() % 2;

    printf("\n%s starts and plays with %c!\n\n",
           players[currentPlayer].name,
           players[currentPlayer].symbol);
    displayBoard(board);

    while (1) {
        if (versusComputer && currentPlayer == 1) {
            if (computerLevel == 1) {
                randomComputerMove(board, players[1]);
            } else {
                strategicComputerMove(board, players[0], players[1]);
            }
        } else {
            humanMove(board, players[currentPlayer]);
        }

        /* Show the board after every valid move, including the final move. */
        displayBoard(board);

        if (checkWinner(board, players[currentPlayer].symbol)) {
            printf("Congratulations, %s wins!\n", players[currentPlayer].name);
            break;
        }

        if (isBoardFull(board)) {
            printf("The game is a draw!\n");
            break;
        }

        /* Change player only after a valid move and when the game continues. */
        currentPlayer = 1 - currentPlayer;
    }

    printf("Returning to the main menu...\n\n");
}

/* Ask for names and prepare the two players. */
void startGame(int versusComputer)
{
    Player players[2];
    int computerLevel = 1;

    players[0].symbol = 'X';
    players[1].symbol = 'O';

    readName("Enter the name of player 1 (X): ",
             players[0].name, NAME_LENGTH);

    if (versusComputer) {
        strcpy(players[1].name, "Computer");

        printf("\nChoose your computer opponent:\n");
        printf("1. Random opponent (V1)\n");
        printf("2. Strategic opponent (V2)\n");

        while (1) {
            computerLevel = readInteger("Your choice: ");
            if (computerLevel == 1 || computerLevel == 2) {
                break;
            }
            printf("Please choose 1 or 2.\n");
        }
    } else {
        readName("Enter the name of player 2 (O): ",
                 players[1].name, NAME_LENGTH);
    }

    playGame(players, versusComputer, computerLevel);
}

int main(void)
{
    int choice;

    srand((unsigned int)time(NULL));

    printf("=================================\n");
    printf("          TIC-TAC-TOE\n");
    printf("=================================\n");
    printf("Made by Fatmata Sako and Sukhleen Kaur :)\n");

    while (1) {
        printf("\n1. Player versus player\n");
        printf("2. Player versus computer\n");
        printf("3. Exit\n\n");

        choice = readInteger("Your choice: ");

        if (choice == 1) {
            startGame(0);
        } else if (choice == 2) {
            startGame(1);
        } else if (choice == 3) {
            printf("Thank you for playing. Goodbye!\n");
            break;
        } else {
            printf("Invalid menu choice. Please choose 1, 2 or 3.\n");
        }
    }

    return 0;
}
