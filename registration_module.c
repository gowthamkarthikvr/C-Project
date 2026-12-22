#include <stdio.h>
#include <string.h>
#include "project.h"

static int nextRegistrationId = 5001; /* static retains value during program execution */

int loadRegistrations(Registration records[]) {
    FILE *fp = fopen("registrations.txt", "r");
    int count = 0;
    if (fp == NULL) return 0;
    while (count < MAX_REGISTRATIONS &&
           fscanf(fp, "%d|%59[^|]|%39[^|]|%d|%c|%29[^\n]\n",
                  &records[count].registrationId, records[count].studentName,
                  records[count].department, &records[count].eventId,
                  &records[count].paymentType, records[count].payment.upiRef) == 6)
        count++;
    fclose(fp);
    if (count > 0 && nextRegistrationId <= records[count - 1].registrationId)
        nextRegistrationId = records[count - 1].registrationId + 1;
    return count;
}

int saveRegistrations(const Registration records[], int count) {
    FILE *fp = fopen("registrations.txt", "w");
    int i;
    if (fp == NULL) return 0;
    for (i = 0; i < count; i++)
        fprintf(fp, "%d|%s|%s|%d|%c|%s\n", records[i].registrationId,
                records[i].studentName, records[i].department, records[i].eventId,
                records[i].paymentType, records[i].payment.upiRef);
    fclose(fp);
    return 1;
}

void registrationMenu(void) {
    Event events[MAX_EVENTS];
    Registration records[MAX_REGISTRATIONS];
    int eventCount = loadEvents(events);
    int count = loadRegistrations(records), eventId, i, found = -1;
    char paymentInfo[30];
    if (eventCount == 0) { printf("Add an event before registering students.\n"); return; }
    if (count >= MAX_REGISTRATIONS) { printf("Registration storage is full.\n"); return; }

    printf("\n--- STUDENT REGISTRATION ---\nAvailable events:\n");
    for (i = 0; i < eventCount; i++)
        printf("%d. %s (%d/%d seats)\n", events[i].eventId, events[i].name,
               events[i].registered, events[i].capacity);
    printf("Enter event ID: ");
    if (scanf("%d", &eventId) != 1) return;
    for (i = 0; i < eventCount; i++)
        if (events[i].eventId == eventId) { found = i; break; }
    if (found < 0) { printf("Event not found.\n"); return; }
    if (events[found].registered >= events[found].capacity) {
        printf("Registration full: no seats available.\n"); return;
    }

    records[count].registrationId = nextRegistrationId++;
    records[count].eventId = eventId;
    printf("Student name: ");
    scanf(" %59[^\n]", records[count].studentName);
    printf("Department: ");
    scanf(" %39[^\n]", records[count].department);
    printf("Payment type (U=UPI, C=Cash, K=Card): ");
    scanf(" %c", &records[count].paymentType);
    if (records[count].paymentType == 'U' || records[count].paymentType == 'u') {
        records[count].paymentType = 'U';
        printf("UPI reference: "); scanf(" %29s", paymentInfo);
    } else if (records[count].paymentType == 'K' || records[count].paymentType == 'k') {
        records[count].paymentType = 'K';
        printf("Last 4 card digits (demo only): "); scanf(" %4s", paymentInfo);
    } else {
        records[count].paymentType = 'C';
        printf("Cash amount: "); scanf("%29s", paymentInfo);
    }
    /* The union shares memory; the active member is identified by paymentType. */
    strcpy(records[count].payment.upiRef, paymentInfo);

    if (saveRegistrations(records, count + 1)) {
        events[found].registered++;
        saveEvents(events, eventCount);
        printf("Registration successful! Your ID is %d\n", records[count].registrationId);
    } else printf("Could not save registration.\n");
}
