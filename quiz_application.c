#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define TOTAL_QUESTIONS 10
#define RESULTS_FILE "results.txt"

typedef struct {
    char question[200];
    char options[4][100];
    char answer;
} Question;

Question quiz[TOTAL_QUESTIONS] = {
    {"Which function is the starting point of a C program?",
     {"start()", "main()", "begin()", "run()"}, 'B'},

    {"Which symbol ends most statements in C?",
     {":", ".", ";", ","}, 'C'},

    {"Which header file is needed for printf() and scanf()?",
     {"stdlib.h", "string.h", "math.h", "stdio.h"}, 'D'},

    {"Which data type stores a whole number?",
     {"int", "float", "char", "double"}, 'A'},

    {"Which loop checks its condition before each iteration?",
     {"do-while", "while", "switch", "goto"}, 'B'},

    {"Which operator is used to get the address of a variable?",
     {"*", "%", "&", "#"}, 'C'},

    {"Which function compares two strings?",
     {"strcpy()", "strcmp()", "strcat()", "strlen()"}, 'B'},

    {"Array indexing in C normally starts at?",
     {"0", "1", "-1", "2"}, 'A'},

    {"Which file mode opens a file for appending?",
     {"r", "w", "a", "x"}, 'C'},

    {"Which keyword is used to define a structure?",
     {"class", "struct", "record", "union"}, 'B'}
};

void startQuiz(void) {
    char name[100];
    char answer;
    int score = 0;

    printf("\nEnter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    if (strlen(name) == 0)
        strcpy(name, "Student");

    for (int i = 0; i < TOTAL_QUESTIONS; i++) {
        printf("\nQuestion %d: %s\n", i + 1,
               quiz[i].question);

        for (int j = 0; j < 4; j++) {
            printf("%c. %s\n", 'A' + j,
                   quiz[i].options[j]);
        }

        do {
            printf("Your answer (A/B/C/D): ");
            scanf(" %c", &answer);
            answer = toupper((unsigned char)answer);

            if (answer < 'A' || answer > 'D')
                printf("Invalid answer. Try again.\n");

        } while (answer < 'A' || answer > 'D');

        if (answer == quiz[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. Correct answer: %c\n",
                   quiz[i].answer);
        }
    }

    float percentage =
        (score * 100.0f) / TOTAL_QUESTIONS;

    printf("\n========== QUIZ RESULT ==========\n");
    printf("Student Name : %s\n", name);
    printf("Score        : %d/%d\n",
           score, TOTAL_QUESTIONS);
    printf("Percentage   : %.2f%%\n", percentage);

    if (percentage >= 80)
        printf("Performance  : Excellent\n");
    else if (percentage >= 60)
        printf("Performance  : Good\n");
    else if (percentage >= 40)
        printf("Performance  : Keep Practising\n");
    else
        printf("Performance  : More Practice Needed\n");

    FILE *file = fopen(RESULTS_FILE, "a");

    if (file != NULL) {
        fprintf(file,
                "Name: %s | Score: %d/%d | Percentage: %.2f%%\n",
                name, score, TOTAL_QUESTIONS, percentage);
        fclose(file);
        printf("Result saved successfully.\n");
    } else {
        printf("Unable to save result.\n");
    }
}

void viewResults(void) {
    FILE *file = fopen(RESULTS_FILE, "r");
    char line[300];

    if (file == NULL) {
        printf("\nNo previous results found.\n");
        return;
    }

    printf("\n===== PREVIOUS QUIZ RESULTS =====\n");

    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }

    fclose(file);
}

int main(void) {
    int choice;

    do {
        printf("\n================================\n");
        printf("       QUIZ APPLICATION\n");
        printf("================================\n");
        printf("1. Start Quiz\n");
        printf("2. View Previous Results\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            choice = 0;
            continue;
        }

        getchar();

        switch (choice) {
            case 1:
                startQuiz();
                break;
            case 2:
                viewResults();
                break;
            case 3:
                printf("Thank you for using Quiz Application!\n");
                break;
            default:
                printf("Invalid choice. Enter 1, 2 or 3.\n");
        }

    } while (choice != 3);

    return 0;
}
