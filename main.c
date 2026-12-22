#include <stdio.h>
#include "project.h"

int applicationRunning = 1; /* shared application-wide variable: extern in other files */

static void showMainMenu(void) {
    printf("\n========== COLLEGE EVENT MANAGEMENT ==========\n");
    printf("1. Event management\n");
    printf("2. Student registration\n");
    printf("3. Booking management\n");
    printf("4. Reports\n");
    printf("0. Exit\n");
    printf("Choose: ");
}

int main(void) {
    int choice; /* auto is the default storage class for local variables */
    while (applicationRunning) {
        showMainMenu();
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Please enter a valid number.\n");
            continue;
        }
        switch (choice) {
            case 1: eventMenu(); break;
            case 2: registrationMenu(); break;
            case 3: bookingMenu(); break;
            case 4: reportMenu(); break;
            case 0: applicationRunning = 0; printf("Thank you!\n"); break;
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}
