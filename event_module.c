#include <stdio.h>
#include <string.h>
#include "project.h"

int loadEvents(Event events[]) {
    FILE *fp = fopen("events.txt", "r");
    int count = 0;
    if (fp == NULL) return 0;
    while (count < MAX_EVENTS &&
           fscanf(fp, "%d|%59[^|]|%19[^|]|%d|%d\n",
                  &events[count].eventId, events[count].name,
                  events[count].date, &events[count].capacity,
                  &events[count].registered) == 5) {
        count++;
    }
    fclose(fp);
    return count;
}

int saveEvents(const Event events[], int count) {
    FILE *fp = fopen("events.txt", "w");
    int i;
    if (fp == NULL) return 0;
    for (i = 0; i < count; i++)
        fprintf(fp, "%d|%s|%s|%d|%d\n", events[i].eventId,
                events[i].name, events[i].date, events[i].capacity,
                events[i].registered);
    fclose(fp);
    return 1;
}

void eventMenu(void) {
    Event events[MAX_EVENTS];
    int count = loadEvents(events), choice, i;
    printf("\n--- EVENT MANAGEMENT ---\n1. Add event\n2. View events\n0. Back\nChoose: ");
    if (scanf("%d", &choice) != 1) return;
    if (choice == 1) {
        if (count >= MAX_EVENTS) { printf("Event storage is full.\n"); return; }
        events[count].eventId = count == 0 ? 101 : events[count - 1].eventId + 1;
        printf("Event name (no | character): ");
        scanf(" %59[^\n]", events[count].name);
        printf("Date (DD-MM-YYYY): ");
        scanf(" %19s", events[count].date);
        printf("Maximum participants: ");
        scanf("%d", &events[count].capacity);
        if (events[count].capacity < 1) { printf("Capacity must be positive.\n"); return; }
        events[count].registered = 0;
        if (saveEvents(events, count + 1))
            printf("Event added. Event ID: %d\n", events[count].eventId);
        else printf("Could not save event.\n");
    } else if (choice == 2) {
        if (count == 0) printf("No events found.\n");
        for (i = 0; i < count; i++)
            printf("ID:%d | %s | Date:%s | Seats:%d/%d\n",
                   events[i].eventId, events[i].name, events[i].date,
                   events[i].registered, events[i].capacity);
    }
}
