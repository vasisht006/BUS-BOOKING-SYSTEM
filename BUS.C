#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200
#define FILE_NAME "tickets.txt"

struct Ticket {
    int ticketId;
    char name[50];
    int routeId;
    int seat;
    float fare;
};

struct Ticket t[MAX];
int count = 0;
int ticketCounter = 1000;

char *routes[] = {
    "City Express (350)",
    "Coastal Line (520)",
    "Hill Runner (680)",
    "Metro Link (180)",
    "Temple Route (420)"
};

float fares[] = {350,520,680,180,420};

// LOAD
void load() {
    FILE *fp = fopen(FILE_NAME,"r");
    if(fp==NULL) return;

    while(fscanf(fp,"%d,%[^,],%d,%d,%f\n",
        &t[count].ticketId,
        t[count].name,
        &t[count].routeId,
        &t[count].seat,
        &t[count].fare)!=EOF)
    {
        count++;
    }

    fclose(fp);
}

// SAVE
void save() {
    FILE *fp = fopen(FILE_NAME,"w");
    for(int i=0;i<count;i++) {
        fprintf(fp,"%d,%s,%d,%d,%.2f\n",
            t[i].ticketId,
            t[i].name,
            t[i].routeId,
            t[i].seat,
            t[i].fare);
    }
    fclose(fp);
}

// ROUTES
void showRoutes() {
    printf("\n===== ROUTES =====\n");
    for(int i=0;i<5;i++)
        printf("%d. %s\n",i+1,routes[i]);
}

// MULTIPLE BOOKING
void book() {
    int r, n, seat;

    printf("\nEnter Passenger Name: ");
    scanf(" %[^\n]", t[count].name);

    showRoutes();

    printf("Select Route: ");
    scanf("%d",&r);

    printf("How many seats? ");
    scanf("%d",&n);

    for(int k=0;k<n;k++) {

        printf("\nEnter Seat %d: ",k+1);
        scanf("%d",&seat);

        int duplicate = 0;

        for(int i=0;i<count;i++) {
            if(t[i].routeId==r && t[i].seat==seat) {
                printf("Seat %d already booked!\n",seat);
                duplicate = 1;
                break;
            }
        }

        if(duplicate) continue;

        strcpy(t[count].name, t[count].name);
        t[count].ticketId = ticketCounter++;
        t[count].routeId = r;
        t[count].seat = seat;
        t[count].fare = fares[r-1];

        printf("Booked Seat %d | Ticket ID: %d\n",
            seat, t[count].ticketId);

        count++;
    }

    save();
}

// CANCEL
void cancel() {
    int id;
    printf("Enter Ticket ID: ");
    scanf("%d",&id);

    for(int i=0;i<count;i++) {
        if(t[i].ticketId==id) {

            for(int j=i;j<count-1;j++)
                t[j]=t[j+1];

            count--;
            save();

            printf("Cancelled\n");
            return;
        }
    }

    printf("Not Found\n");
}

// SEARCH
void search() {
    int id;
    printf("Enter Ticket ID: ");
    scanf("%d",&id);

    for(int i=0;i<count;i++) {
        if(t[i].ticketId==id) {
            printf("\nName: %s",t[i].name);
            printf("\nRoute: %s",routes[t[i].routeId-1]);
            printf("\nSeat: %d",t[i].seat);
            printf("\nFare: %.2f\n",t[i].fare);
            return;
        }
    }

    printf("Not Found\n");
}

// SEATS + STATS
void seats() {
    int r;
    printf("Enter Route: ");
    scanf("%d",&r);

    int arr[41]={0};
    int booked=0;

    for(int i=0;i<count;i++) {
        if(t[i].routeId==r) {
            arr[t[i].seat]=1;
            booked++;
        }
    }

    printf("\n===== SEAT MAP =====\n");

    for(int i=1;i<=40;i++) {
        if(arr[i]) printf("[X] ");
        else printf("[%d] ",i);

        if(i%5==0) printf("\n");
    }

    printf("\nBooked Seats: %d",booked);
    printf("\nAvailable Seats: %d",40-booked);

    printf("\nBooked Seat Numbers: ");
    for(int i=1;i<=40;i++)
        if(arr[i]) printf("%d ",i);

    printf("\n");
}

// REPORT
void report() {
    int rc[5]={0};
    float rev[5]={0};

    for(int i=0;i<count;i++) {
        rc[t[i].routeId-1]++;
        rev[t[i].routeId-1]+=t[i].fare;
    }

    printf("\n===== DAILY REPORT =====\n");

    for(int i=0;i<5;i++) {
        printf("%s\n",routes[i]);
        printf("Tickets: %d  Revenue: %.2f\n\n",
            rc[i],rev[i]);
    }
}

// MAIN
int main() {
    int ch;

    load();

    while(1) {
        printf("\n====================================\n");
        printf(" BUS RESERVATION SYSTEM\n");
        printf("====================================\n");
        printf("1. Routes\n");
        printf("2. Book Ticket (Multiple)\n");
        printf("3. Cancel Ticket\n");
        printf("4. Search\n");
        printf("5. Seats + Stats\n");
        printf("6. Daily Report\n");
        printf("7. Exit\n");

        printf("Choice: ");
        scanf("%d",&ch);

        switch(ch) {
            case 1: showRoutes(); break;
            case 2: book(); break;
            case 3: cancel(); break;
            case 4: search(); break;
            case 5: seats(); break;
            case 6: report(); break;
            case 7: exit(0);
            default: printf("Invalid\n");
        }
    }
}
