#include <stdio.h>
#include <string.h>

#define MAX_TASKS 3
#define MAX_LEN 100
#define DAYS 7

struct Day {
    char dayName[20];
    char tasks[MAX_TASKS][MAX_LEN];
    int taskCount;
};

void inputTasks(struct Day *d) {
    printf("\nEnter tasks for %s (max 3, type 'done' to stop):\n", d->dayName);
    d->taskCount = 0;
    while (d->taskCount < MAX_TASKS) {
        printf(" Task %d: ", d->taskCount + 1);
        fgets(d->tasks[d->taskCount], MAX_LEN, stdin);
        d->tasks[d->taskCount][strcspn(d->tasks[d->taskCount], "\n")] = 0;
        if (strcmp(d->tasks[d->taskCount], "done") == 0) break;
        d->taskCount++;
    }
}

void displayCalendar(struct Day week[], int n) {
    printf("\n===== WEEKLY CALENDAR =====\n");
    for (int i = 0; i < n; i++) {
        printf("\n%s:\n", week[i].dayName);
        if (week[i].taskCount == 0)
            printf(" (No tasks)\n");
        for (int j = 0; j < week[i].taskCount; j++)
            printf(" - %s\n", week[i].tasks[j]);
    }
}

int main() {
    struct Day week[DAYS] = {
        {"Monday"}, {"Tuesday"}, {"Wednesday"},
        {"Thursday"}, {"Friday"}, {"Saturday"}, {"Sunday"}
    };

    int choice;
    printf("Which day to add tasks? (1=Mon ... 7=Sun, 0=Done): ");
    while (scanf("%d", &choice) && choice != 0) {
        getchar(); // flush newline
        if (choice >= 1 && choice <= 7)
            inputTasks(&week[choice - 1]);
        printf("Another day? (1-7, 0=Done): ");
    }

    displayCalendar(week, DAYS);
    return 0;
}