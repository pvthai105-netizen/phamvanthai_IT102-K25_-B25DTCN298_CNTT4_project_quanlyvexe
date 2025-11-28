#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct {
	char name[50];
	char address[100];
} Location;
typedef struct {
	char tripId[20];
	Location departure;
	Location destination;
	char date[20];
	int totalSeats;
	int bookedSeats;
} Trip;
typedef struct {
	char name[50];
	char phone[15];
} Passenger;
typedef struct {
	char tiketId[20];
	char tripId[20];
	Passenger passenger;
	int seatNumber;
	double price;
	int paymentStatus;
	char date[20];
} Tiket;

void removeNewline(char *str){
	str[strcspn(str, "\n")] = 0; 
} 
int isEmpty(char *str){
    int i;
	for( i = 0; str[i] != '\0'; i++){
        if(str[i] != ' ' && str[i] != '\t'){
            return 0; 
        }
    }
    return 1; 
}
int isValidDate(char *str) {
    if (strlen(str) != 10)
        return 0;
    if (str[2] != '/' || str[5] != '/')
        return 0;
    int i;    
    for (i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue; 
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }
    return 1;
}

void addTrip(Trip *trips, int *length){
	do{
	    printf("Enter Trip ID: ");
	    fgets(trips[*length].tripId, sizeof(trips[*length].tripId), stdin);
	    removeNewline(trips[*length].tripId);
	
	    if(strlen(trips[*length].tripId) == 0||isEmpty(trips[*length].tripId)){
	        printf("Trip ID cannot be empty.\n");
	        continue ; 
	    }
		int duplicated = 0;
	    int i;
		for( i=0; i<*length; i++){
	        if(strcmp(trips[i].tripId, trips[*length].tripId) == 0){
	            duplicated = 1;
	            break;
	        }
	    }
	    if(duplicated){
	    	printf("Trip ID already exists!\n");
		}else break;
		
	}while(1);
	
	do{
	    printf("Enter Departure Name: ");
	    fgets(trips[*length].departure.name, sizeof(trips[*length].departure.name), stdin);
	    removeNewline(trips[*length].departure.name);
	    
	    if(strlen(trips[*length].departure.name) == 0 || isEmpty(trips[*length].departure.name)){
			printf("Departure name cannot be empty!\n");
		}else break; 
		
	}while(1); 
	
	do{
	    printf("Enter Departure Address: ");
	    fgets(trips[*length].departure.address, sizeof(trips[*length].departure.address), stdin);
	    removeNewline(trips[*length].departure.address);
	    
	    if(strlen(trips[*length].departure.address) == 0 || isEmpty(trips[*length].departure.address)){
			printf("Departure address cannot be empty!\n");
		}else break; 
		
	}while(1); 
	
	do{
	    printf("Enter Destination Name: ");
	    fgets(trips[*length].destination.name, sizeof(trips[*length].destination.name), stdin);
	    removeNewline(trips[*length].destination.name);
	    if(strlen(trips[*length].destination.name) == 0 || isEmpty(trips[*length].destination.name)){
			printf("Destination name cannot be empty!\n");
		}else break; 
    
	}while(1); 
	do {
        printf("Enter Destination Address: ");
        fgets(trips[*length].destination.address, sizeof(trips[*length].destination.address), stdin);
        removeNewline(trips[*length].destination.address);

        if(strlen(trips[*length].destination.address) == 0 || isEmpty(trips[*length].destination.address)){
            printf("Destination address cannot be empty!\n");
        } else break;

    } while(1);

     do {
	    printf("Enter Date (dd/mm/yyyy): ");
	    fgets(trips[*length].date, sizeof(trips[*length].date), stdin);
	    removeNewline(trips[*length].date);
	
	    if(strlen(trips[*length].date) == 0 || isEmpty(trips[*length].date)){
	        printf("Date cannot be empty!\n");
	        continue;
	    }
	
	    if(!isValidDate(trips[*length].date)){
	        printf("Date must contain only numbers and '/'\n");
	        continue;
	    }

    break;
	} while(1);
	
    int seats;
	char buffer[50];
	
	do {
	    printf("Enter Total Seats: ");
	    fgets(buffer, sizeof(buffer), stdin); 
	    if (sscanf(buffer, "%d", &seats) != 1) {
	        printf("Seats must be a number!\n");
	        continue;
	    }
	
	    if (seats <= 0) {
	        printf("Total seats must be > 0!\n");
	        continue;
	    }
	
	    break;
	
	} while (1);


    trips[*length].totalSeats = seats;
    trips[*length].bookedSeats = 0;
    (*length)++;

    printf("\nTrip added successfully!\n");
}
void updateTrip(Trip *trips, int length){
    if(length == 0){
        printf("No trips available!\n");
        return;
    }

    char id[20];

    do {
        printf("Enter Trip ID to update: ");
        fgets(id, sizeof(id), stdin);
        removeNewline(id);

        if(strlen(id) == 0 || isEmpty(id)){
            printf("Trip ID cannot be empty!\n");
            continue;
        }
        break;
    } while(1);

    int found = -1;
    int i;
	for( i=0; i<length; i++){
        if(strcmp(trips[i].tripId, id) == 0){
            found = i;
            break;
        }
    }

    if(found == -1){
        printf("Trip not found!\n");
        return;
    }

    int choice;
    do{
    	printf("+-------------------------------+\n");
        printf("|        Update Trip (%s)       |\n", trips[found].tripId);
        printf("+-------------------------------+\n");
        printf("|1. Update Departure            |\n");        
        printf("|2. Update Destination          |\n");     
        printf("|3. Update Date                 |\n");
        printf("|4. Update Total Seats          |\n");     
        printf("|5. Exit Update                 |\n");
        printf("+-------------------------------+\n");
        printf("Choose: ");
        scanf("%d", &choice);
        while(getchar() != '\n');
        switch(choice){
            case 1: {
                do {
                    printf("Enter new Departure Name: ");
                    fgets(trips[found].departure.name,
                    sizeof(trips[found].departure.name), stdin);
                    removeNewline(trips[found].departure.name);

                    if(strlen(trips[found].departure.name) == 0 ||
                       isEmpty(trips[found].departure.name)){
                        printf("Departure name cannot be empty!\n");
                    } else break;

                } while(1);

                do {
                    printf("Enter new Departure Address: ");
                    fgets(trips[found].departure.address,
                          sizeof(trips[found].departure.address), stdin);
                    removeNewline(trips[found].departure.address);

                    if(strlen(trips[found].departure.address) == 0 ||
                       isEmpty(trips[found].departure.address)){
                        printf("Departure address cannot be empty!\n");
                    } else break;

                } while(1);

                printf("Updated departure!\n");
                break;
            }

            case 2: {
                do {
                    printf("Enter new Destination Name: ");
                    fgets(trips[found].destination.name,
                          sizeof(trips[found].destination.name), stdin);
                    removeNewline(trips[found].destination.name);

                    if(strlen(trips[found].destination.name) == 0 ||
                       isEmpty(trips[found].destination.name)){
                        printf("Destination name cannot be empty!\n");
                    } else break;

                } while(1);

                do {
                    printf("Enter new Destination Address: ");
                    fgets(trips[found].destination.address,
                          sizeof(trips[found].destination.address), stdin);
                    removeNewline(trips[found].destination.address);

                    if(strlen(trips[found].destination.address) == 0 ||
                       isEmpty(trips[found].destination.address)){
                        printf("Destination address cannot be empty!\n");
                    } else break;

                } while(1);

                printf("Updated destination!\n");
                break;
            }

            case 3: {

				    char newDate[50]; 
				    do {
				        printf("New Date (leave blank to keep current): ");
				        fgets(newDate, sizeof(newDate), stdin);
				        removeNewline(newDate);    
				
				        if (strlen(newDate) == 0 || isEmpty(newDate)) {
				            break;
				        }
				
				        if (!isValidDate(newDate)) {
				            printf("Date must contain only numbers and '/'. Please try again.\n");
				            continue;
				        }
				
				        strcpy(trips[found].date, newDate);
				        break;
				
				    } while (1);
				
				    printf("Updated date!\n");
				    break; 
				}

            case 4: {
                int newSeats;

                do {
                    printf("Enter new Total Seats: ");
                    if(scanf("%d", &newSeats) != 1){
                        printf("Must be a number!\n");
                        while(getchar() != '\n');
                        continue;
                    }
                    while(getchar() != '\n');

                    if(newSeats <= 0){
                        printf("Seats must be > 0!\n");
                        continue;
                    }

                    if(newSeats < trips[found].bookedSeats){
                        printf("New seats cannot be smaller than already booked seats (%d)!\n",
                               trips[found].bookedSeats);
                        continue;
                    }

                    break;

                } while(1);

                trips[found].totalSeats = newSeats;
                printf("Total seats updated!\n");
                break;
            }

            case 5:
                printf("Exit update.\n");
                break;

            default:
                printf("Invalid option!\n");
        }

    } while(choice != 5);
}
void buyTicket(Trip *trips, int tripLength, Tiket *tikets, int *tiketLength) {
    if(tripLength == 0) {
        printf("No trips available to book!\n");
        return;
    }

    char tripId[20];
    int tripIndex = -1;

    do {
        printf("Enter Trip ID to book: ");
        fgets(tripId, sizeof(tripId), stdin);
        removeNewline(tripId);

        if(strlen(tripId) == 0 || isEmpty(tripId)) {
            printf("Trip ID cannot be empty!\n");
            continue;
        }

        tripIndex = -1;
        int i;
		for( i = 0; i < tripLength; i++) {
            if(strcmp(trips[i].tripId, tripId) == 0) {
                tripIndex = i;
                break;
            }
        }

        if(tripIndex == -1) {
            printf("Trip not found!\n");
        } else {
            break;
        }
    } while(1);

    Trip *selectedTrip = &trips[tripIndex];

    if(selectedTrip->bookedSeats >= selectedTrip->totalSeats) {
        printf("Sorry, this trip is fully booked!\n");
        return;
    }

    Tiket newTiket;

    snprintf(newTiket.tiketId, sizeof(newTiket.tiketId), "T%03d", *tiketLength + 1);
    strcpy(newTiket.tripId, selectedTrip->tripId);

    do {
        printf("Enter Passenger Name: ");
        fgets(newTiket.passenger.name, sizeof(newTiket.passenger.name), stdin);
        removeNewline(newTiket.passenger.name);
        if(strlen(newTiket.passenger.name) == 0 || isEmpty(newTiket.passenger.name)) {
            printf("Passenger name cannot be empty!\n");
        } else break;
    } while(1);

    do {
	    printf("Enter Passenger Phone: ");
	    fgets(newTiket.passenger.phone, sizeof(newTiket.passenger.phone), stdin);
	    removeNewline(newTiket.passenger.phone);
	
	    if(strlen(newTiket.passenger.phone) == 0 || isEmpty(newTiket.passenger.phone)) {
	        printf("Passenger phone cannot be empty!\n");
	        continue;
	    }
	
	    int valid = 1;
	    int i;
		for( i = 0; newTiket.passenger.phone[i] != '\0'; i++){
	        if(newTiket.passenger.phone[i] < '0' || newTiket.passenger.phone[i] > '9'){
	            valid = 0;
	            break;
	        }
	    }
	
	    if(!valid){
	        printf("Phone must contain ONLY digits 0-9!\n");
	        continue;
	    }
	
	    break;
	
	} while(1);


    do {
        printf("Enter Seat Number (1-%d): ", selectedTrip->totalSeats);
        if(scanf("%d", &newTiket.seatNumber) != 1) {
            printf("Must be a number!\n");
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');

        if(newTiket.seatNumber < 1 || newTiket.seatNumber > selectedTrip->totalSeats) {
            printf("Invalid seat number!\n");
            continue;
        }

        int seatTaken = 0;
        int i;
        for( i = 0; i < *tiketLength; i++) {
            if(strcmp(tikets[i].tripId, selectedTrip->tripId) == 0 &&
               tikets[i].seatNumber == newTiket.seatNumber) {
                seatTaken = 1;
                break;
            }
        }

        if(seatTaken) {
            printf("Seat already taken!\n");
        } else break;

    } while(1);

    do {
        printf("Enter Price: ");
        if(scanf("%lf", &newTiket.price) != 1) {
            printf("Price must be a number!\n");
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');
        if(newTiket.price <= 0) {
            printf("Price must be positive!\n");
        } else break;
    } while(1);

    newTiket.paymentStatus = 0; 
    strcpy(newTiket.date, selectedTrip->date);

    tikets[*tiketLength] = newTiket;
    (*tiketLength)++;
    selectedTrip->bookedSeats++;

    printf("Ticket booked successfully! Ticket ID: %s, Seat: %d\n",
           newTiket.tiketId, newTiket.seatNumber);
}
void checkTicket(Tiket *tikets, int tiketLength, Trip *trips, int tripLength) {
    if (tiketLength == 0) {
        printf("No tickets available!\n");
        return;
    }

    int choice;
    do {
        printf("\n--- Check Tickets ---\n");
        printf("1. Search by Ticket ID\n");
        printf("2. Search by Trip ID\n");
        printf("3. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input, please enter a number!\n");
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');

        if (choice == 1) {
            char tid[20];
            do {
                printf("Enter Ticket ID: ");
                fgets(tid, sizeof(tid), stdin);
                tid[strcspn(tid, "\n")] = 0;
                if (strlen(tid) == 0 || isEmpty(tid)) {
                    printf("Ticket ID cannot be empty!\n");
                } else break;
            } while(1);

            int found = 0;
            int i;
			for ( i = 0; i < tiketLength; i++) {
                if (strcmp(tikets[i].tiketId, tid) == 0) {
                    found = 1;
                    printf("\n+------------+--------+-----------------+------+------------+------------+------------+\n");
                    printf("| Ticket ID  | TripID | Passenger Name  | Seat | Price  | Payment    | Date       |\n");
                    printf("+------------+--------+-----------------+------+------------+------------+------------+\n");
                    printf("| %-10s | %-6s | %-15s | %-4d | %-7f | %-10s | %-10s |\n",
                           tikets[i].tiketId,
                           tikets[i].tripId,
                           tikets[i].passenger.name,
                           tikets[i].seatNumber,
                           tikets[i].price,
                           tikets[i].paymentStatus ? "Paid" : "Unpaid",
                           tikets[i].date);
                    printf("+------------+--------+-----------------+------+--------+------------+------------+\n");
                    break;
                }
            }
            if (!found) printf("Ticket not found!\n");
        } else if (choice == 2) {
            char tripid[20];
            do {
                printf("Enter Trip ID: ");
                fgets(tripid, sizeof(tripid), stdin);
                tripid[strcspn(tripid, "\n")] = 0;
                if (strlen(tripid) == 0 || isEmpty(tripid)) {
                    printf("Trip ID cannot be empty!\n");
                } else break;
            } while(1);

            int found = 0;
            printf("\n+------------+--------+-----------------+------+--------+------------+------------+\n");
            printf("| Ticket ID  | TripID | Passenger Name  | Seat | Price  | Payment    | Date       |\n");
            printf("+------------+--------+-----------------+------+--------+------------+------------+\n");
            int i;
			for ( i = 0; i < tiketLength; i++) {
                if (strcmp(tikets[i].tripId, tripid) == 0) {
                    found = 1;
                    printf("| %-10s | %-6s | %-15s | %-4d | %-6.2f | %-10s | %-10s |\n",
                           tikets[i].tiketId,
                           tikets[i].tripId,
                           tikets[i].passenger.name,
                           tikets[i].seatNumber,
                           tikets[i].price,
                           tikets[i].paymentStatus ? "Paid" : "Unpaid",
                           tikets[i].date);
                }
            }
            if (!found) {
                printf("|                  No tickets found for this Trip ID!                    |\n");
            }
            printf("+------------+--------+-----------------+------+--------+------------+------------+\n");
        } else if (choice == 3) {
            printf("Exit check tickets.\n");
            break;
        } else {
            printf("Invalid option, choose 1-3!\n");
        }

    } while (choice != 3);
}
void listTrips(Trip *trips, int tripLength) {
    if (tripLength == 0) {
        printf("\nNo trips available!\n");
        return;
    }
    printf("\n+----------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("| %-10s | %-12s | %-15s | %-25s | %-15s | %-25s | %-10s |\n",
           "Trip ID", "Date", "Departure", "Dep Address",
           "Destination", "Dest Address", "Booked/Tot");
    printf("+----------------------------------------------------------------------------------------------------------------------------------+\n");
    int i;
	for ( i = 0; i < tripLength; i++) {
        if (strlen(trips[i].tripId) == 0 ||
            strlen(trips[i].date) == 0 ||
            strlen(trips[i].departure.name) == 0 ||
            strlen(trips[i].departure.address) == 0 ||
            strlen(trips[i].destination.name) == 0 ||
            strlen(trips[i].destination.address) == 0 ||
            trips[i].totalSeats <= 0 ||
            trips[i].bookedSeats < 0)
        {
            printf("| INVALID DATA at index %-4d (skipped)                                                                                 |\n", i);
            continue;
        }
        printf("| %-10s | %-12s | %-15s | %-25s | %-15s | %-25s | %3d/%-6d |\n",
               trips[i].tripId,
               trips[i].date,
               trips[i].departure.name,
               trips[i].departure.address,
               trips[i].destination.name,
               trips[i].destination.address,
               trips[i].bookedSeats,
               trips[i].totalSeats);
        printf("+----------------------------------------------------------------------------------------------------------------------------------+\n");
    }
}
void payTicket(Tiket *tikets, int tiketLength) {
    if (tiketLength == 0) {
        printf("No tickets available to pay!\n");
        return;
    }

    char buffer[128];
    int choice = 0;

    do {
        printf("\n--- PAY TICKETS ---\n");
        printf("1. Pay by Ticket ID\n");
        printf("2. List unpaid tickets by Trip ID and pay\n");
        printf("3. Exit\n");
        printf("Choose: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error.\n");
            return;
        }
        removeNewline(buffer);
        if (sscanf(buffer, "%d", &choice) != 1) {
            printf("Invalid input. Enter a number 1-3.\n");
            continue;
        }

        if (choice == 1) {
            char tid[20];
            do {
                printf("Enter Ticket ID: ");
                if (fgets(tid, sizeof(tid), stdin) == NULL) {
                    printf("Input error.\n");
                    return;
                }
                removeNewline(tid);
                if (strlen(tid) == 0 || isEmpty(tid)) {
                    printf("Ticket ID cannot be empty!\n");
                } else break;
            } while (1);

            int found = -1;
            int i;
            for ( i = 0; i < tiketLength; i++) {
                if (strcmp(tikets[i].tiketId, tid) == 0) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("Ticket not found!\n");
                continue;
            }

            if (tikets[found].paymentStatus) {
                printf("Ticket %s is already paid.\n", tikets[found].tiketId);
                continue;
            }

            printf("\nTicket: %s | Trip: %s | Passenger: %s | Seat: %d | Price: %.2f | Date: %s\n",
                   tikets[found].tiketId,
                   tikets[found].tripId,
                   tikets[found].passenger.name,
                   tikets[found].seatNumber,
                   tikets[found].price,
                   tikets[found].date);

            double amount = 0.0;
            do {
                printf("Enter payment amount (exact or greater): ");
                if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                    printf("Input error.\n");
                    return;
                }
                removeNewline(buffer);
                if (sscanf(buffer, "%lf", &amount) != 1) {
                    printf("Amount must be a number!\n");
                    continue;
                }
                if (amount < 0) {
                    printf("Amount cannot be negative!\n");
                    continue;
                }
                if (amount + 1e-9 < tikets[found].price) {
                    printf("Insufficient amount. Ticket price is %.2f\n", tikets[found].price);
                    continue;
                }
                break;
            } while (1);

            tikets[found].paymentStatus = 1;
            double change = amount - tikets[found].price;
            if (change > 0.0) {
                printf("Payment successful. Change: %.2f\n", change);
            } else {
                printf("Payment successful. Thank you!\n");
            }

        } else if (choice == 2) {
            char tripid[20];
            do {
                printf("Enter Trip ID: ");
                if (fgets(tripid, sizeof(tripid), stdin) == NULL) {
                    printf("Input error.\n");
                    return;
                }
                removeNewline(tripid);
                if (strlen(tripid) == 0 || isEmpty(tripid)) {
                    printf("Trip ID cannot be empty!\n");
                } else break;
            } while (1);

            int foundAny = 0;
            printf("\nUnpaid tickets for Trip %s:\n\n", tripid);
			printf("+--------------+----------+------------------------+--------+----------+------------+\n");
			printf("| Ticket ID    | Trip ID  | Passenger Name         | Seat   | Price    | Date       |\n");
			printf("+--------------+----------+------------------------+--------+----------+------------+\n");
			int i;
			for ( i = 0; i < tiketLength; i++) {
			    if (strcmp(tikets[i].tripId, tripid) == 0 && tikets[i].paymentStatus == 0) {
			        foundAny = 1;
			        printf("| %-12s | %-8s | %-22s | %-6d | %-8.2f | %-10s |\n",
			               tikets[i].tiketId,
			               tikets[i].tripId,
			               tikets[i].passenger.name,
			               tikets[i].seatNumber,
			               tikets[i].price,
			               tikets[i].date);
			    }
			}
			
			printf("+--------------+----------+------------------------+--------+----------+------------+\n");
			
			if (!foundAny) {
			    printf("No unpaid tickets found for this Trip ID.\n");
			    continue;
			}

            char tid2[20];
            do {
                printf("Enter Ticket ID to pay (from above list): ");
                if (fgets(tid2, sizeof(tid2), stdin) == NULL) {
                    printf("Input error.\n");
                    return;
                }
                removeNewline(tid2);
                if (strlen(tid2) == 0 || isEmpty(tid2)) {
                    printf("Ticket ID cannot be empty!\n");
                    continue;
                }
                break;
            } while (1);

            int idx = -1;
            for ( i = 0; i < tiketLength; i++) {
                if (strcmp(tikets[i].tiketId, tid2) == 0 && strcmp(tikets[i].tripId, tripid) == 0) {
                    idx = i;
                    break;
                }
            }

            if (idx == -1) {
                printf("Ticket not found for this Trip ID or it may be already paid.\n");
                continue;
            }

            if (tikets[idx].paymentStatus) {
                printf("Ticket %s is already paid.\n", tikets[idx].tiketId);
                continue;
            }

            printf("\nTicket: %s | Passenger: %s | Seat: %d | Price: %.2f | Date: %s\n",
                   tikets[idx].tiketId,
                   tikets[idx].passenger.name,
                   tikets[idx].seatNumber,
                   tikets[idx].price,
                   tikets[idx].date);

            double amount2 = 0.0;
            do {
                printf("Enter payment amount (exact or greater): ");
                if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                    printf("Input error.\n");
                    return;
                }
                removeNewline(buffer);
                if (sscanf(buffer, "%lf", &amount2) != 1) {
                    printf("Amount must be a number!\n");
                    continue;
                }
                if (amount2 < 0) {
                    printf("Amount cannot be negative!\n");
                    continue;
                }
                if (amount2 + 1e-9 < tikets[idx].price) {
                    printf("Insufficient amount. Ticket price is %.2f\n", tikets[idx].price);
                    continue;
                }
                break;
            } while (1);

            tikets[idx].paymentStatus = 1;
            double change2 = amount2 - tikets[idx].price;
            if (change2 > 0.0) {
                printf("Payment successful. Change: %.2f\n", change2);
            } else {
                printf("Payment successful. Thank you!\n");
            }

        } else if (choice == 3) {
            printf("Exit pay tickets.\n");
            break;
        } else {
            printf("Invalid option, choose 1-3!\n");
        }

    } while (choice != 3);
}

int main(){
	Trip trips[200];
	Tiket tikets[500];
	int tripLength = 0 ;
	int tiketLength = 0 ;
	char choose[50];
	
	int choice;
	do{
		printf("\n+----------------------------------------------------------+\n");
		printf("|                   TICKET MANAGEMENT                      |\n");
		printf("+----------------------------------------------------------+\n");
		printf("| 1. Add Trip                                              |\n");
		printf("| 2. Update Trip                                           |\n");
		printf("| 3. Buy Tickets                                           |\n");
		printf("| 4. Check Tickets                                         |\n");
		printf("| 5. List Trip                                             |\n");
		printf("| 6. Pay Tickets                                           |\n");
		printf("| 7. Ticket Management (lock/cancel)                       |\n");
		printf("| 8. Statistics & Revenue Reports                          |\n");
		printf("| 9. Exit                                                  |\n");
		printf("+----------------------------------------------------------+\n");
	    printf("Enter your selection: ");
		fgets(choose,sizeof(choose), stdin);
		removeNewline(choose); 
		choice = atoi(choose);     
		if (strlen(choose) == 0 ||strspn(choose, " \t") == strlen(choose)){
			printf("\nLoi");
		}
     
		switch(choice){
			case 1 :{
				addTrip(trips,&tripLength);
				break;
			}
			case 2 :{
				updateTrip(trips,tripLength); 
				break;
			} 
			case 3 :{
				buyTicket(trips, tripLength, tikets, &tiketLength);
				break;
			}
			case 4 :{
				checkTicket(tikets, tiketLength, trips, tripLength);
				break;
			}
			case 5 :{
				listTrips(trips, tripLength);
				break;
			}
			case 6 :{
				payTicket(tikets, tiketLength);
				break;
			}
			case 7 :{
	
				break;
			}
			case 8 :{
	
				break;
			}
			case 9 :{
				printf("Thanks for choosing!!!");
				break;
			}
			default:{
				printf("Wrong choice!!!"); 
				break;
			}
		}
	}while(choice != 9); 
}
