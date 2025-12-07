#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SEATS 40   // total seats in the bus

// Function to clear input buffer safely
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void initSeats(int seats[], int n) {
    for (int i = 0; i < n; i++)
        seats[i] = 0; // 0 = empty, 1 = booked
}

void displaySeats(int seats[], int n) {
    printf("\nSeat Status (0 = Empty, 1 = Booked)\n");
    for (int i = 0; i < n; i++) {
        printf("Seat %2d: %d\t", i + 1, seats[i]);
        if ((i + 1) % 5 == 0)
            printf("\n");
    }
}

void bookSeat(int seats[], int n) {
    int seatNo;

    printf("Enter seat number to book (1-%d): ", n);
    if (scanf("%d", &seatNo) != 1) {
        printf("Invalid input! Numbers only.\n");
        clearInput();
        return;
    }

    if (seatNo < 1 || seatNo > n) {
        printf("Invalid seat number!\n");
        return;
    }

    if (seats[seatNo - 1] == 1) {
        printf("Seat %d is already booked!\n", seatNo);
    } else {
        seats[seatNo - 1] = 1;
        printf("Seat %d booked successfully.\n", seatNo);
    }
}

void autoBookSeat(int seats[], int n) {
    for (int i = 0; i < n; i++) {
        if (seats[i] == 0) {
            seats[i] = 1;
            printf("Automatically booked seat %d.\n", i + 1);
            return;
        }
    }
    printf("No seats available for auto-booking!\n");
}

void cancelSeat(int seats[], int n) {
    int seatNo;

    printf("Enter seat number to cancel (1-%d): ", n);
    if (scanf("%d", &seatNo) != 1) {
        printf("Invalid input! Numbers only.\n");
        clearInput();
        return;
    }

    if (seatNo < 1 || seatNo > n) {
        printf("Invalid seat number!\n");
        return;
    }

    if (seats[seatNo - 1] == 0) {
        printf("Seat %d is already empty!\n", seatNo);
    } else {
        seats[seatNo - 1] = 0;
        printf("Seat %d cancelled successfully.\n", seatNo);
    }
}

void summary(int seats[], int n) {
    int booked = 0, empty = 0;
    for (int i = 0; i < n; i++) {
        if (seats[i] == 1) booked++;
        else empty++;
    }

    printf("\n--- Bus Summary ---\n");
    printf("Total seats   : %d\n", n);
    printf("Booked seats  : %d\n", booked);
    printf("Empty seats   : %d\n", empty);
}

int main() {
    int seats[MAX_SEATS];
    int choice;

    initSeats(seats, MAX_SEATS);

    while (1) {
        printf("\n===== BUS TICKETING SYSTEM =====\n");
        printf("1. Display seat status\n");
        printf("2. Book specific seat\n");
        printf("3. Auto-book next available seat\n");
        printf("4. Cancel seat\n");
        printf("5. Show summary\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Numbers only.\n");
            clearInput();
            continue;
        }

        switch (choice) {
            case 1:
                displaySeats(seats, MAX_SEATS);
                break;
            case 2:
                bookSeat(seats, MAX_SEATS);
                break;
            case 3:
                autoBookSeat(seats, MAX_SEATS);
                break;
            case 4:
                cancelSeat(seats, MAX_SEATS);
                break;
            case 5:
                summary(seats, MAX_SEATS);
                break;
            case 0:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
