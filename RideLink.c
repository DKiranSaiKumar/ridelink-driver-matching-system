#include <stdio.h>
#include <stdlib.h>

void copy(char *d, char *s) {
    int i = 0;
    while (s[i]) {
        d[i] = s[i];
        i++;
    }
    d[i] = '\0';
}

int compare(char *a, char *b) {
    int i = 0;
    while (a[i] && b[i]) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

struct Driver {
    int id;
    char name[50];
    char location[50];
    char destination[50];
    float priceQuote;
    int selected;
    float rating;
    int rated;
    struct Driver *next;
};

struct Driver *head = NULL;

typedef struct {
    char driverName[50];
    char from[50];
    char to[50];
    float pricePaid;
} RideRecord;

RideRecord rideHistory[50];
int historyCount = 0;

struct Driver* createDriver(int id, char name[], char location[], char destination[], float priceQuote) {
    struct Driver *d = (struct Driver*)malloc(sizeof(struct Driver));
    d->id = id;
    copy(d->name, name);
    copy(d->location, location);
    copy(d->destination, destination);
    d->priceQuote = priceQuote;
    d->selected = 0;
    d->rating = 0.0;
    d->rated = 0;
    d->next = NULL;
    return d;
}

void addDriver(int id, char name[], char location[], char destination[], float priceQuote) {
    struct Driver *d = createDriver(id, name, location, destination, priceQuote);
    d->next = head;
    head = d;
}

void addRideToHistory(char driverName[], char from[], char to[], float price) {
    if (historyCount < 50) {
        copy(rideHistory[historyCount].driverName, driverName);
        copy(rideHistory[historyCount].from, from);
        copy(rideHistory[historyCount].to, to);
        rideHistory[historyCount].pricePaid = price;
        historyCount++;
    }
}

void showHistory() {
    printf("\n=====================================\n");
    printf("           RIDE HISTORY\n");
    printf("=====================================\n");
    if (historyCount == 0) {
        printf("No rides booked yet.\n");
        return;
    }
    for (int i = 0; i < historyCount; i++) {
        printf("%d. Driver: %s | From: %s | To: %s | Paid: Rs.%.2f\n",
               i + 1,
               rideHistory[i].driverName,
               rideHistory[i].from,
               rideHistory[i].to,
               rideHistory[i].pricePaid);
    }
}

void rateDriver() {
    struct Driver *t = head;
    int found = 0;
    while (t) {
        if (t->selected && !t->rated) {
            float r;
            printf("Rate your ride with %s (0-5): ", t->name);
            scanf("%f", &r);
            if (r < 0) r = 0;
            if (r > 5) r = 5;
            t->rating = r;
            t->rated = 1;
            t->selected = 0;
            found = 1;
            printf("Thank you!\n");
            break;
        }
        t = t->next;
    }
    if (!found) printf("No ride found to rate.\n");
}

void showDrivers() {
    struct Driver *t = head;
    printf("\n=====================================\n");
    printf("          AVAILABLE DRIVERS\n");
    printf("=====================================\n");
    if (!t) {
        printf("No drivers in the system.\n");
        return;
    }
    while (t) {
        printf("ID        : %d\n", t->id);
        printf("Name      : %s\n", t->name);
        printf("From      : %s\n", t->location);
        printf("To        : %s\n", t->destination);
        printf("Quote     : Rs.%.2f\n", t->priceQuote);
        if (t->rated) printf("Rating    : %.1f / 5.0\n", t->rating);
        printf("-----------------------------\n");
        t = t->next;
    }
}

void bookDriverByDestination(char userDest[]) {
    struct Driver *t = head;
    int found = 0;

    printf("\n=====================================\n");
    printf(" AVAILABLE DRIVERS FOR YOUR DESTINATION\n");
    printf("=====================================\n");

    while (t) {
        if (compare(t->destination, userDest)) {
            printf("ID: %d | Name: %s | From: %s | Price: Rs.%.2f\n",
                t->id, t->name, t->location, t->priceQuote);
            found = 1;
        }
        t = t->next;
    }

    if (!found) {
        printf("No drivers available for destination '%s'.\n", userDest);
        return;
    }

    int selID;
    printf("Enter Driver ID to book: ");
    scanf("%d", &selID);

    t = head;
    while (t) {
        if (t->id == selID && compare(t->destination, userDest)) {
            t->selected = 1;
            printf("Driver %s booked at price Rs.%.2f\n", t->name, t->priceQuote);
            addRideToHistory(t->name, t->location, t->destination, t->priceQuote);
            return;
        }
        t = t->next;
    }
    printf("Invalid Driver ID selected.\n");
}

int main() {
    addDriver(1, "Arun Verma", "GeethanjaliCollege", "Miyapur", 120.50);
    addDriver(2, "Divya Reddy", "Miyapur", "Gachibowli", 150.75);
    addDriver(3, "Rahul Kumar", "KPHB", "Miyapur", 130.25);
    addDriver(4, "Sana Banu", "GeethanjaliCollege", "Gachibowli", 140.00);
    addDriver(5, "Manish Sharma", "HitechCity", "BanjaraHills", 180.40);

    printf("           WELCOME TO RideLink\n");

    int ch;
    while (1) {
        printf("\n=====================================\n");
        printf("               MAIN MENU\n");
        printf("=====================================\n");
        printf("1. Show Drivers\n2. Book Ride\n3. Ride History\n4. Rate Driver\n5. Exit\nChoice: ");
        scanf("%d", &ch);

        if (ch == 1) {
            showDrivers();
        } else if (ch == 2) {
            char uDest[50];
            printf("Enter your destination: ");
            scanf("%s", uDest);
            bookDriverByDestination(uDest);
        } else if (ch == 3) {
            showHistory();
        } else if (ch == 4){
            rateDriver();
            }else if(ch == 5)
        {
            printf("THANK YOU FOR USING RideLink\n");
            break;
        } else {
            printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}