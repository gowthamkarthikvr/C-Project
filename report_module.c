#include <stdio.h>
#include "project.h"

void reportMenu(void) {
    Registration records[MAX_REGISTRATIONS];
    Event events[MAX_EVENTS];
    int count = loadRegistrations(records), eventCount = loadEvents(events);
    int i, total;
    register int j; /* register is a compiler hint for a frequently used loop counter */
    printf("\n========== EVENT REPORT ==========\n");
    if (eventCount == 0) { printf("No event data available.\n"); return; }
    for (i = 0; i < eventCount; i++) {
        total = 0;
        printf("\nEvent: %s (ID %d)\n", events[i].name, events[i].eventId);
        for (j = 0; j < count; j++) {
            if (records[j].eventId == events[i].eventId) {
                total++;
                printf("  Reg ID:%d | Student:%s | Department:%s\n",
                       records[j].registrationId, records[j].studentName,
                       records[j].department);
            }
        }
        printf("Registered: %d | Capacity: %d | Available: %d\n",
               total, events[i].capacity, events[i].capacity - total);
    }
    printf("\nTotal registrations: %d\n", count);
}
