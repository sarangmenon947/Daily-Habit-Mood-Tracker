#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_JOURNAL_LEN 200
#define FILENAME "tracker_data.txt"

typedef struct {
    int mood;
    char reason[100];
    char sleptWell;
    char exercised;
    int screenTime;
    char journal[MAX_JOURNAL_LEN];
    char date[20];
} Entry;

void sanitize(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] == '|' || str[i] == '\n') str[i] = '-';
    }
}

void getCurrentDate(char *buf) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, 20, "%Y-%m-%d", tm_info);
}

void saveEntry(Entry e) {
    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    fprintf(file, "%s|%d|%s|%c|%c|%d|%s\n", e.date, e.mood, e.reason, e.sleptWell, e.exercised, e.screenTime, e.journal);
    fclose(file);
}

void logToday() {
    Entry e;
    getCurrentDate(e.date);

    printf("\nEnter your mood (1 - sad to 5 - happy): ");
    while (scanf("%d", &e.mood) != 1 || e.mood < 1 || e.mood > 5) {
        printf("Invalid. Enter a number between 1 and 5: ");
        while (getchar() != '\n');
    }
    getchar();

    printf("What made you feel this way? ");
    fgets(e.reason, sizeof(e.reason), stdin);
    e.reason[strcspn(e.reason, "\n")] = 0;
    sanitize(e.reason);

    printf("Did you sleep at least 7 hours? (y/n): ");
    while (scanf(" %c", &e.sleptWell) != 1 || (e.sleptWell != 'y' && e.sleptWell != 'n')) {
        printf("Invalid. Enter y or n: ");
        while (getchar() != '\n');
    }

    printf("Did you exercise today? (y/n): ");
    while (scanf(" %c", &e.exercised) != 1 || (e.exercised != 'y' && e.exercised != 'n')) {
        printf("Invalid. Enter y or n: ");
        while (getchar() != '\n');
    }

    printf("How many hours of screen time? ");
    while (scanf("%d", &e.screenTime) != 1 || e.screenTime < 0) {
        printf("Invalid. Enter a non-negative number: ");
        while (getchar() != '\n');
    }
    getchar();

    printf("Optional journal entry (max 200 chars, press Enter to skip): ");
    fgets(e.journal, sizeof(e.journal), stdin);
    e.journal[strcspn(e.journal, "\n")] = 0;
    sanitize(e.journal);

    if (strlen(e.journal) == 0) strcpy(e.journal, "-");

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
    int count = 0, moodTotal = 0, goodSleep = 0, exercisedDays = 0;

    printf("\nWeekly Summary\n");

    while (fscanf(file, "%19[^|]|%d|%99[^|]|%c|%c|%d|%199[^\n]\n",
                  e.date, &e.mood, e.reason, &e.sleptWell, &e.exercised, &e.screenTime, e.journal) == 7) {
        count++;
        moodTotal += e.mood;
        if (e.sleptWell == 'y') goodSleep++;
        if (e.exercised == 'y') exercisedDays++;

        printf("\nDay %d (%s):\n", count, e.date);
        printf("Mood: %d\n", e.mood);
        printf("Reason: %s\n", e.reason);
        printf("Slept Well: %s\n", e.sleptWell == 'y' ? "Yes" : "No");
        printf("Exercised: %s\n", e.exercised == 'y' ? "Yes" : "No");
        printf("Screen Time: %d hrs\n", e.screenTime);
        printf("Journal: %s\n", strcmp(e.journal, "-") == 0 ? "(none)" : e.journal);
    }

    if (count > 0) {
        printf("\nSummary\n");
        printf("Total Entries: %d\n", count);
        printf("Average Mood: %.2f\n", (float)moodTotal / count);
        printf("Days with Good Sleep: %d/%d\n", goodSleep, count);
        printf("Days Exercised: %d/%d\n", exercisedDays, count);
    } else {
        printf("No entries found.\n");
    }

    fclose(file);
    printf("\n");
}

void clearAllEntries() {
    char confirm;
    printf("Are you sure you want to delete all entries? (y/n): ");
    scanf(" %c", &confirm);
    getchar();
    if (confirm == 'y') {
        FILE *file = fopen(FILENAME, "w");
        if (file) {
            fclose(file);
            printf("All entries cleared.\n\n");
        } else {
            printf("Error clearing entries.\n\n");
        }
    } else {
        printf("Cancelled.\n\n");
    }
}

int main() {
    int choice;
    while (1) {
        printf("Teen Mood and Habit Tracker\n");
        printf("1. Log Today's Entry\n");
        printf("2. View Summary\n");
        printf("3. Clear All Entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid choice. Please try again.\n\n");
            continue;
        }
        getchar();

        switch (choice) {
            case 1:
                logToday();
                break;
            case 2:
                viewSummary();
                break;
            case 3:
                clearAllEntries();
                break;
            case 4:
                printf("Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n\n");
        }
    }
    return 0;
}
