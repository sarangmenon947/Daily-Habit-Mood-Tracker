#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JOURNAL_LEN 200
#define FILENAME "tracker_data.txt"

typedef struct {
    int mood;
    char reason[100];
    char sleptWell;
    char exercised;
    int screenTime;
    char journal[MAX_JOURNAL_LEN];
} Entry;

void saveEntry(Entry e) {
    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    fprintf(file, "%d|%s|%c|%c|%d|%s\n", e.mood, e.reason, e.sleptWell, e.exercised, e.screenTime, e.journal);
    fclose(file);
}


void logToday() {
    Entry e;
    printf("\nEnter your mood (1 - sad to 5 - happy): ");
    scanf("%d", &e.mood);
    getchar();
    printf("What made you feel this way? ");
    fgets(e.reason, sizeof(e.reason), stdin);
    e.reason[strcspn(e.reason, "\n")] = 0;

    printf("Did you sleep at least 7 hours? (y/n): ");
    scanf(" %c", &e.sleptWell);

    printf("Did you exercise today? (y/n): ");
    scanf(" %c", &e.exercised);

    printf("How many hours of screen time? ");
    scanf("%d", &e.screenTime);
    getchar();

    printf("Optional journal entry (max 200 chars): ");
    fgets(e.journal, sizeof(e.journal), stdin);
    e.journal[strcspn(e.journal, "\n")] = 0;

    saveEntry(e);
    printf("\nEntry saved successfully!\n\n");
}

void viewSummary() {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("No data found. Start by logging entries.\n");
        return;
    }

    Entry e;
    int count = 0, moodTotal = 0, goodSleep = 0, exercised = 0;
    printf("\n===== Weekly Summary =====\n");

    while (fscanf(file, "%d|%[^|]|%c|%c|%d|%[^\n]\n", &e.mood, e.reason, &e.sleptWell, &e.exercised, &e.screenTime, e.journal) == 6) {
        count++;
        moodTotal += e.mood;
        if (e.sleptWell == 'y') goodSleep++;
        if (e.exercised == 'y') exercised++;

        printf("\nDay %d:\nMood: %d\nReason: %s\nSlept Well: %c\nExercised: %c\nScreen Time: %d hrs\nJournal: %s\n",
               count, e.mood, e.reason, e.sleptWell, e.exercised, e.screenTime, e.journal);
    }

    if (count > 0) {
        printf("\n--- Summary ---\n");
        printf("Average Mood: %.2f\n", (float)moodTotal / count);
        printf("Days with Good Sleep: %d/%d\n", goodSleep, count);
        printf("Days Exercised: %d/%d\n", exercised, count);
    } else {
        printf("No entries found.\n");
    }

    fclose(file);
    printf("\n");
}

int main() {
    int choice;

    while (1) {
        printf("===== Teen Mood & Habit Tracker =====\n");
        printf("1. Log Today's Entry\n");
        printf("2. View Weekly Summary\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                logToday();
                break;
            case 2:
                viewSummary();
                break;
            case 3:
                printf("Goodbye! Stay healthy and positive\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n\n");
        }
    }

    return 0;
}
