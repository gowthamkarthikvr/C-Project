#ifndef PROJECT_H
#define PROJECT_H

#define MAX_EVENTS 50
#define MAX_REGISTRATIONS 500

typedef struct {
    int eventId;
    char name[60];
    char date[20];
    int capacity;
    int registered;
} Event;

typedef struct {
    int registrationId;
    char studentName[60];
    char department[40];
    int eventId;
    char paymentType; /* C = cash, U = UPI, K = card */
    union {
        char upiRef[30];
        char cardLastFour[5];
        float cashAmount;
    } payment;
} Registration;

/* Defined in main.c and shared with other source files. */
extern int applicationRunning;

void eventMenu(void);
void registrationMenu(void);
void bookingMenu(void);
void reportMenu(void);

int loadEvents(Event events[]);
int saveEvents(const Event events[], int count);
int loadRegistrations(Registration records[]);
int saveRegistrations(const Registration records[], int count);

#endif
