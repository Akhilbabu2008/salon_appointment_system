#include <stdio.h>
#include <string.h>

#define MAX 200

struct Appointment {
    int bookingID;
    char customer[50];
    char phone[15];
    char service[30];
    char stylist[30];
    char date[20];
    char time[20];
    int amount;
    char payment[20];
    char status[20];
};

struct Appointment a[MAX];

int count = 0;
int nextID = 1001;

// Available services
char services[5][30] = {
    "Haircut",
    "Hair Spa",
    "Facial",
    "Manicure",
    "Hair Coloring"
};

int prices[5] = {200, 500, 400, 300, 800};

// Available stylists
char stylists[3][30] = {
    "Meena",
    "Priya",
    "Anjali"
};

// Input helper
void readString(char str[], int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

// Display services
void displayServices() {
    int i;

    printf("\n------ SALON SERVICES ------\n");

    for (i = 0; i < 5; i++) {
        printf("%d. %s - Rs.%d\n",
               i + 1, services[i], prices[i]);
    }
}

// Display stylists
void displayStylists() {
    int i;

    printf("\n------ AVAILABLE STYLISTS ------\n");

    for (i = 0; i < 3; i++) {
        printf("%d. %s\n", i + 1, stylists[i]);
    }
}

// Check stylist availability
int checkAvailability(char stylist[],
                      char date[],
                      char time[]) {
    int i;

    for (i = 0; i < count; i++) {

        if (strcmp(a[i].stylist, stylist) == 0 &&
            strcmp(a[i].date, date) == 0 &&
            strcmp(a[i].time, time) == 0 &&
            strcmp(a[i].status, "Cancelled") != 0) {

            return 0;
        }
    }

    return 1;
}

// Book appointment
void bookAppointment() {

    int serviceChoice, stylistChoice, paymentChoice;
    struct Appointment temp;

    if (count >= MAX) {
        printf("\nAppointment storage is full!\n");
        return;
    }

    printf("\n========== BOOK APPOINTMENT ==========\n");

    printf("Enter Customer Name: ");
    readString(temp.customer, 50);

    printf("Enter Phone Number: ");
    readString(temp.phone, 15);

    displayServices();

    printf("\nSelect Service (1-5): ");
    scanf("%d", &serviceChoice);
    getchar();

    if (serviceChoice < 1 || serviceChoice > 5) {
        printf("\nInvalid service selection!\n");
        return;
    }

    strcpy(temp.service, services[serviceChoice - 1]);
    temp.amount = prices[serviceChoice - 1];

    displayStylists();

    printf("\nSelect Stylist (1-3): ");
    scanf("%d", &stylistChoice);
    getchar();

    if (stylistChoice < 1 || stylistChoice > 3) {
        printf("\nInvalid stylist selection!\n");
        return;
    }

    strcpy(temp.stylist, stylists[stylistChoice - 1]);

    printf("\nEnter Appointment Date (DD-MM-YYYY): ");
    readString(temp.date, 20);

    printf("Enter Appointment Time (Example: 10AM): ");
    readString(temp.time, 20);

    // Check slot availability
    if (!checkAvailability(temp.stylist,
                           temp.date,
                           temp.time)) {

        printf("\nSorry! This stylist is already booked.\n");
        printf("Please select another date or time.\n");
        return;
    }

    printf("\nTotal Amount: Rs.%d\n", temp.amount);

    printf("\nPayment Options:\n");
    printf("1. Pay Now\n");
    printf("2. Pay At Salon\n");

    printf("Select Payment Method: ");
    scanf("%d", &paymentChoice);
    getchar();

    if (paymentChoice == 1) {
        strcpy(temp.payment, "Paid");
    }
    else if (paymentChoice == 2) {
        strcpy(temp.payment, "Pending");
    }
    else {
        printf("\nInvalid payment option!\n");
        return;
    }

    // Generate unique Booking ID
    temp.bookingID = nextID++;

    strcpy(temp.status, "Confirmed");

    // Save appointment
    a[count] = temp;
    count++;

    printf("\n========== BOOKING SUCCESSFUL ==========\n");

    printf("Booking ID : SAS-%d\n", temp.bookingID);
    printf("Customer   : %s\n", temp.customer);
    printf("Service    : %s\n", temp.service);
    printf("Stylist    : %s\n", temp.stylist);
    printf("Date       : %s\n", temp.date);
    printf("Time       : %s\n", temp.time);
    printf("Amount     : Rs.%d\n", temp.amount);
    printf("Payment    : %s\n", temp.payment);
    printf("Status     : %s\n", temp.status);
}

// View all appointments
void viewAppointments() {

    int i;

    printf("\n========== ALL APPOINTMENTS ==========\n");

    if (count == 0) {
        printf("No appointments found!\n");
        return;
    }

    for (i = 0; i < count; i++) {

        printf("\nBooking ID : SAS-%d\n", a[i].bookingID);
        printf("Customer   : %s\n", a[i].customer);
        printf("Phone      : %s\n", a[i].phone);
        printf("Service    : %s\n", a[i].service);
        printf("Stylist    : %s\n", a[i].stylist);
        printf("Date       : %s\n", a[i].date);
        printf("Time       : %s\n", a[i].time);
        printf("Amount     : Rs.%d\n", a[i].amount);
        printf("Payment    : %s\n", a[i].payment);
        printf("Status     : %s\n", a[i].status);

        printf("-----------------------------------\n");
    }
}

// Search appointment
void searchAppointment() {

    int id, i, found = 0;

    printf("\nEnter Booking ID (number only): ");
    scanf("%d", &id);
    getchar();

    for (i = 0; i < count; i++) {

        if (a[i].bookingID == id) {

            printf("\nBooking Found!\n");

            printf("Customer : %s\n", a[i].customer);
            printf("Service  : %s\n", a[i].service);
            printf("Stylist  : %s\n", a[i].stylist);
            printf("Date     : %s\n", a[i].date);
            printf("Time     : %s\n", a[i].time);
            printf("Payment  : %s\n", a[i].payment);
            printf("Status   : %s\n", a[i].status);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nInvalid Booking ID!\n");
    }
}

// Cancel appointment
void cancelAppointment() {

    int id, i, found = 0;

    printf("\nEnter Booking ID to Cancel: ");
    scanf("%d", &id);
    getchar();

    for (i = 0; i < count; i++) {

        if (a[i].bookingID == id) {

            if (strcmp(a[i].status, "Cancelled") == 0) {
                printf("\nAppointment already cancelled!\n");
                return;
            }

            strcpy(a[i].status, "Cancelled");

            printf("\nAppointment Cancelled Successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nBooking ID Not Found!\n");
    }
}

// Update appointment status
void updateStatus() {

    int id, choice, i, found = 0;

    printf("\nEnter Booking ID: ");
    scanf("%d", &id);
    getchar();

    for (i = 0; i < count; i++) {

        if (a[i].bookingID == id) {

            found = 1;

            if (strcmp(a[i].status, "Cancelled") == 0) {
                printf("\nCannot update a cancelled appointment!\n");
                return;
            }

            printf("\n1. Checked-In\n");
            printf("2. In Service\n");
            printf("3. Completed\n");
            printf("4. No-Show\n");

            printf("Choose New Status: ");
            scanf("%d", &choice);
            getchar();

            switch (choice) {

                case 1:
                    strcpy(a[i].status, "Checked-In");
                    break;

                case 2:
                    strcpy(a[i].status, "In Service");
                    break;

                case 3:
                    strcpy(a[i].status, "Completed");
                    break;

                case 4:
                    strcpy(a[i].status, "No-Show");
                    break;

                default:
                    printf("\nInvalid Choice!\n");
                    return;
            }

            printf("\nStatus Updated Successfully!\n");
            printf("New Status: %s\n", a[i].status);

            break;
        }
    }

    if (!found) {
        printf("\nBooking ID Not Found!\n");
    }
}

// Main function
int main() {

    int choice;

    do {

        printf("\n\n");
        printf("====================================\n");
        printf("       SALON APPOINTMENT SYSTEM     \n");
        printf("====================================\n");

        printf("1. Book Appointment\n");
        printf("2. View All Appointments\n");
        printf("3. Search Appointment\n");
        printf("4. Cancel Appointment\n");
        printf("5. Update Appointment Status\n");
        printf("6. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {

            case 1:
                bookAppointment();
                break;

            case 2:
                viewAppointments();
                break;

            case 3:
                searchAppointment();
                break;

            case 4:
                cancelAppointment();
                break;

            case 5:
                updateStatus();
                break;

            case 6:
                printf("\nThank You for Using Salon Appointment System!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 6);

    return 0;
}
