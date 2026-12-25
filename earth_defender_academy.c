#include <stdio.h>
#include <stdlib.h>

// There are 10 questions in the game.
#define QUESTION_COUNT 10

// This keeps a player's name and score together.
// Each question has three answers and the number of the right one.
typedef struct {
    char name[50];
    int score;
} Player;

typedef struct {
    char questionText[250];
    char options[3][100];
    int correctChoice;
} Question;

void showInstructions(void);
void playTurn(Player *player, Question question);
void saveScoresToFile(Player *players, int count);

int main(void) {
    int numPlayers;
    // The questions are in an array so the game can go through them in order.
    Question bank[QUESTION_COUNT] = {
        {"Which action helps clean the air?", {"Burning trash", "Planting trees", "Leaving a car running"}, 1},
        {"Should you turn off a light when you leave an empty room?", {"Yes", "No", "Only at night"}, 0},
        {"Which item belongs in a recycling bin?", {"Banana peel", "Glass bottle", "Dirty tissue"}, 1},
        {"Which choice saves water while brushing your teeth?", {"Leave tap running", "Turn off the tap", "Use a hose"}, 1},
        {"Which item and bin are matched correctly?", {"Paper - recycling bin", "Can - food bin", "Bottle - garden"}, 0},
        {"What can you use instead of a single-use plastic bag?", {"Reusable cloth bag", "Paper towel", "Plastic wrapper"}, 0},
        {"Is it helpful to put litter in a trash can?", {"No", "Yes", "Only if it is small"}, 1},
        {"Which choice can save energy at home?", {"Keep lights on", "Turn off unused electronics", "Keep fridge open"}, 1},
        {"Which item can be reused to store pencils?", {"Jar", "Plastic wrapper", "Tissue"}, 0},
        {"What is a good way to protect animals?", {"Litter on beach", "Keep habitats clean", "Chase wild animals"}, 1}
    };

    showInstructions();
    printf("How many players are playing? ");
    if (scanf("%d", &numPlayers) != 1 || numPlayers <= 0) {
        printf("Enter a whole number greater than zero.\n");
        return 1;
    }

    // Make enough space for however many players entered their names.
    Player *players = malloc((size_t)numPlayers * sizeof(Player));
    if (players == NULL) {
        printf("Could not allocate memory for players.\n");
        return 1;
    }

    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d, enter your name (one word): ", i + 1);
        if (scanf("%49s", players[i].name) != 1) {
            // Give the memory back when the game is finished.
    free(players);
            return 1;
        }
        players[i].score = 0;
    }

    // Everyone gets a turn for every question.
    for (int q = 0; q < QUESTION_COUNT; q++) {
        printf("\n--- ROUND %d ---\n", q + 1);
        for (int p = 0; p < numPlayers; p++) {
            playTurn(&players[p], bank[q]);
        }
    }

    int highestScore = players[0].score;
    for (int i = 1; i < numPlayers; i++) {
        if (players[i].score > highestScore) highestScore = players[i].score;
    }

    printf("\n--- FINAL SCORES ---\n");
    for (int i = 0; i < numPlayers; i++) {
        printf("%s: %d points\n", players[i].name, players[i].score);
    }

    printf("Top Earth Defender(s): ");
    int firstWinner = 1;
    for (int i = 0; i < numPlayers; i++) {
        if (players[i].score == highestScore) {
            if (!firstWinner) printf(", ");
            printf("%s", players[i].name);
            firstWinner = 0;
        }
    }
    printf(" with %d points!\n", highestScore);

    saveScoresToFile(players, numPlayers);
    free(players);
    printf("Thanks for helping protect the Earth!\n");
    return 0;
}

void showInstructions(void) {
    printf("**************************************\n");
    printf("* WELCOME TO EARTH DEFENDER ACADEMY *\n");
    printf("**************************************\n");
    printf("Answer eco-challenges. Correct: +10 points. Wrong: -5 points.\n");
    printf("Scores cannot go below zero. Highest score wins.\n\n");
}

// The pointer lets this function update the player's actual score.
void playTurn(Player *player, Question question) {
    int choice;
    printf("\n%s's turn!\n%s\n", player->name, question.questionText);
    for (int i = 0; i < 3; i++) {
        printf("%d. %s\n", i + 1, question.options[i]);
    }

    while (1) {
        printf("Choose 1, 2, or 3: ");
        if (scanf("%d", &choice) != 1) {
            int ch;
            printf("Please enter a number.\n");
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        } else if (choice < 1 || choice > 3) {
            printf("Choose 1, 2, or 3.\n");
        } else {
            break;
        }
    }

    if (choice - 1 == question.correctChoice) {
        printf("Correct! You earned 10 points.\n");
        player->score += 10;
    } else {
        printf("Not quite. The correct answer was: %s\n",
               question.options[question.correctChoice]);
        player->score -= 5;
        if (player->score < 0) player->score = 0;
    }
    printf("Current score: %d\n", player->score);
}

// Save the scores so they can be checked after the game ends.
void saveScoresToFile(Player *players, int count) {
    FILE *file = fopen("leaderboard.txt", "w");
    if (file == NULL) {
        printf("Could not save scores.\n");
        return;
    }

    fprintf(file, "Earth Defender Academy - Session Scores\n");
    fprintf(file, "----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s: %d points\n", players[i].name, players[i].score);
    }
    fclose(file);
    printf("Scores saved to leaderboard.txt.\n");
}
