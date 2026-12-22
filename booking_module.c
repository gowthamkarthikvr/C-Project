#include <stdio.h>
#include "project.h"

void bookingMenu(void) {
    Registration records[MAX_REGISTRATIONS];
    Event events[MAX_EVENTS];
    int count = loadRegistrations(records), eventCount = loadEvents(events);
    int id, i, j, found = -1;
    printf("\n--- BOOKING MANAGEMENT ---\n");
    printf("Enter registration ID to cancel: ");
    if (scanf("%d", &id) != 1) return;
    for (i = 0; i < count; i++)
        if (records[i].registrationId == id) { found = i; break; }
    if (found < 0) { printf("Registration not found.\n"); return; }
    for (j = 0; j < eventCount; j++)
        if (events[j].eventId == records[found].eventId && events[j].registered > 0)
            events[j].registered--;
    for (i = found; i < count - 1; i++) records[i] = records[i + 1];
    if (saveRegistrations(records, count - 1)) {
        saveEvents(events, eventCount);
        printf("Booking cancelled successfully.\n");
    } else printf("Could not update booking file.\n");
}
