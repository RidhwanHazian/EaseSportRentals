// Final version of EaseSportRentals.c
// Includes full input validation for invalid types and values

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEMBERSHIP_DISCOUNT_RATE 0.2f
#define MAX_SPORT_RENTALS 100
#define MAX_STRING 100

typedef struct {
    char name[MAX_STRING];
    char id[MAX_STRING];
    char password[MAX_STRING];
} Staff;

typedef struct {
    char name[MAX_STRING];
    char ic_num[MAX_STRING];
    char phone_num[MAX_STRING];
    int age;
    char ageType[10];
    char courtCode[10];
    int sportType;
    char weekType[5];
    int hours;
    int equipmentRental;
    int totalEquipmentCount;
    float totalEquipmentCost;
    float totalCost;
} SportRental;

// Function declarations

void clearInputBuffer() {
    while (getchar() != '\n' && !feof(stdin));
}

void clearInputBuffer();
void Userdetails(SportRental *sport);
void staffLogin(char *currentStaffName);
char* chooseCourtType(char *courtCode);
int chooseSport(const char *courtCode);
int chooseSportForCourt();
int chooseSportForNonCourt();
char* getWeekType(char *weekTypeAnswer);
int wantEquipmentRental();
void chooseEquipment(int *totalEquipmentCount, float *totalEquipmentCost);
float calculateTotalCost(float price, int hours, int withMembership, int equipmentRental, float equipmentCost);
void calculateStatistics(float totalCostList[], int rentalCount);

int main() {
    SportRental sportRentals[MAX_SPORT_RENTALS];
    float totalCostList[MAX_SPORT_RENTALS];
    int loop = 1;
    int rentalsCount = 0;

    printf("******* WELCOME TO EASESPORTRENTALS !!!! *******\n\n");

    printf("COURT TYPE OF SPORT\n");
    printf("_____________________________________________________________________\n");
    printf("|Type Of Sport | Price On Weekdays (RM)/h | Price On Weekend (RM)/h |\n");
    printf("|--------------|--------------------------|-------------------------|\n");
    printf("| Volleyball   |             15           |           25            |\n");
    printf("| Badminton    |             20           |           30            |\n");
    printf("| Netball      |             10           |           20            |\n");
    printf("|______________|__________________________|_________________________|\n\n");

    printf("NON-COURT TYPE OF SPORT (NC)\n");
    printf("__________________________________________________________________________________\n");
    printf("|Type Of Sport |     Age    | Price On Weekdays (RM)/h | Price On Weekend (RM)/h |\n");
    printf("|--------------|------------|--------------------------|-------------------------|\n");
    printf("|  Swimming    |    Kids    |           25             |           35            |\n");
    printf("|              |   Adults   |           35             |           45            |\n");
    printf("|--------------|------------|--------------------------|-------------------------|\n");
    printf("|  Archery     |    Kids    |           15             |           25            |\n");
    printf("|              |   Adults   |           25             |           35            |\n");
    printf("|--------------|------------|--------------------------|-------------------------|\n");
    printf("|   Cycling    |    Kids    |           20             |           30            |\n");
    printf("|              |   Adults   |           30             |           40            |\n");
    printf("|______________|____________|__________________________|_________________________|\n\n");

    printf("MEMBERSHIP\n");
    printf("__________________________________________\n");
    printf("| Type Of Membership      |   Discount   |\n");
    printf("|-------------------------|--------------|\n");
    printf("|  With Membership        |      20%%     |\n");
    printf("|-------------------------|--------------|\n");
    printf("|  Without Membership     |       0%%     |\n");
    printf("|_________________________|______________|\n\n");

    printf("EQUIPMENT RENTAL\n");
    printf("_______________________________________\n");
    printf("|   Equipment         |   Price       |\n");
    printf("|---------------------|---------------|\n");
    printf("|     Racket          |      7        |\n");
    printf("|    ShuttleCock      |      3        |\n");
    printf("| VolleyBall's Ball   |      5        |\n");
    printf("|   Netball's Ball    |      5        |\n");
    printf("|     Goggle          |      4        |\n");
    printf("|    Swimming Cap     |      8        |\n");
    printf("|   Full Set Bow      |     10        |\n");
    printf("|      Arrow          | 3 per row     |\n");
    printf("|      Gloves         |      5        |\n");
    printf("| Knee & Elbow Pad    |      5        |\n");
    printf("|_____________________|_______________|\n\n");

    while (loop == 1 && rentalsCount < MAX_SPORT_RENTALS) {
        int continueProgram = 0;

        while (continueProgram < 2) {
        int userTypeChoice;
        char userTypeInput[10];
	        do {
	            printf("\nChoose User Type:\n1) Customer\n2) Staff\nEnter choice: ");
	            fgets(userTypeInput, sizeof(userTypeInput), stdin);
	            userTypeChoice = atoi(userTypeInput);
	
	            if (userTypeChoice != 1 && userTypeChoice != 2) {
	                printf("Invalid choice. Please enter 1 or 2.\n");
	            }
	        } while (userTypeChoice != 1 && userTypeChoice != 2);

            if (userTypeChoice == 1) {
                SportRental sport;
                Userdetails(&sport);

				char ageInput[10];
				int validAge = 0;
				while (!validAge) {
				    printf("Enter your age          : ");
				    fgets(ageInput, sizeof(ageInput), stdin);
				    if (sscanf(ageInput, "%d", &sport.age) == 1 && sport.age >= 0) {
				        validAge = 1;
				    } else {
				        printf("Invalid age. Please enter a valid number.\n\n");
				    }
				}


                if (sport.age >= 0 && sport.age <= 12)
                    strcpy(sport.ageType, "KIDS");
                else if (sport.age > 12)
                    strcpy(sport.ageType, "ADULTS");
                else {
                    printf("Invalid age.\n");
                    return 1;
                }

                chooseCourtType(sport.courtCode);
                sport.sportType = chooseSport(sport.courtCode);
                getWeekType(sport.weekType);

                float price = 0.0f;

                if (strcmp(sport.courtCode, "1") == 0) {
                    if (strcmp(sport.weekType, "WD") == 0) {
                        switch (sport.sportType) {
                            case 1: price = 15.0f; break;
                            case 2: price = 20.0f; break;
                            case 3: price = 10.0f; break;
                        }
                    } else {
                        switch (sport.sportType) {
                            case 1: price = 25.0f; break;
                            case 2: price = 30.0f; break;
                            case 3: price = 20.0f; break;
                        }
                    }
                } else {
                    if (strcmp(sport.ageType, "KIDS") == 0) {
                        if (strcmp(sport.weekType, "WD") == 0) {
                            switch (sport.sportType) {
                                case 1: price = 25.0f; break;
                                case 2: price = 15.0f; break;
                                case 3: price = 20.0f; break;
                            }
                        } else {
                            switch (sport.sportType) {
                                case 1: price = 35.0f; break;
                                case 2: price = 25.0f; break;
                                case 3: price = 30.0f; break;
                            }
                        }
                    } else {
                        if (strcmp(sport.weekType, "WD") == 0) {
                            switch (sport.sportType) {
                                case 1: price = 35.0f; break;
                                case 2: price = 25.0f; break;
                                case 3: price = 30.0f; break;
                            }
                        } else {
                            switch (sport.sportType) {
                                case 1: price = 45.0f; break;
                                case 2: price = 35.0f; break;
                                case 3: price = 40.0f; break;
                            }
                        }
                    }
                }

				char hourInput[10];
				int validHours = 0;
				while (!validHours) {
				    printf("Enter number of hours: ");
				    fgets(hourInput, sizeof(hourInput), stdin);
				    if (sscanf(hourInput, "%d", &sport.hours) == 1 && sport.hours > 0) {
				        validHours = 1;
				    } else {
				        printf("Invalid input. Please enter a positive number.\n");
				    }
				}

                sport.equipmentRental = wantEquipmentRental();
                sport.totalEquipmentCount = 0;
                sport.totalEquipmentCost = 0.0f;

                while (sport.equipmentRental) {
                    chooseEquipment(&sport.totalEquipmentCount, &sport.totalEquipmentCost);
					char moreInput[10];
					while (1) {
					    printf("Do you want to rent more equipment? (Y/N): ");
					    fgets(moreInput, sizeof(moreInput), stdin);
					    moreInput[strcspn(moreInput, "\n")] = '\0';
					
					    if (strcmp(moreInput, "Y") == 0 || strcmp(moreInput, "y") == 0) {
					        sport.equipmentRental = 1;
					        break;
					    } else if (strcmp(moreInput, "N") == 0 || strcmp(moreInput, "n") == 0) {
					        sport.equipmentRental = 0;
					        break;
					    } else {
					        printf("Invalid input. Please enter Y or N.\n");
					    }
					}
                }

				char memInput[10];
				int withMembership = 0;
				while (1) {
				    printf("Do you have a membership? (Y/N): ");
				    fgets(memInput, sizeof(memInput), stdin);
				    memInput[strcspn(memInput, "\n")] = '\0';
				
				    if (strcmp(memInput, "Y") == 0 || strcmp(memInput, "y") == 0) {
				        withMembership = 1;
				        break;
				    } else if (strcmp(memInput, "N") == 0 || strcmp(memInput, "n") == 0) {
				        withMembership = 0;
				        break;
				    } else {
				        printf("Invalid input. Please enter Y or N.\n");
				    }
				}

                float courtCost = calculateTotalCost(price, sport.hours, 0, 0, 0.0f);
                float discount = withMembership ? (courtCost + sport.totalEquipmentCost) * MEMBERSHIP_DISCOUNT_RATE : 0;
                float grandTotal = courtCost + sport.totalEquipmentCost - discount;
                totalCostList[rentalsCount] = grandTotal;

                printf("\n*********************SUMMARY**********************\n");
                printf("Name                           : %s\n", sport.name);
                printf("IC Number                      : %s\n", sport.ic_num);
                printf("Phone Number                   : %s\n", sport.phone_num);
                printf("Age                            : %s\n", sport.ageType);
                printf("Total Cost for Court Sports    : RM%.2f\n", courtCost);
                printf("Total Cost for Equipment Rental: RM%.2f\n", sport.totalEquipmentCost);
                printf("Total Before Discount          : RM%.2f\n", courtCost + sport.totalEquipmentCost);
                printf("Total Discount                 : RM%.2f\n", discount);
                printf("Grand Total                    : RM%.2f\n", grandTotal);
                printf("********************THANK YOU**********************\n\n");

                rentalsCount++;
                continueProgram++;
            } else if (userTypeChoice == 2) {
                char currentStaffName[MAX_STRING];
                staffLogin(currentStaffName);
                calculateStatistics(totalCostList, rentalsCount);
                continueProgram++;
            } else {
                printf("Invalid user type.\n");
                return 1;
            }
        }
		char loopInput[10];
		while (1) {
		    printf("Continue program? (YES(1), NO(3)): ");
		    fgets(loopInput, sizeof(loopInput), stdin);
		    if (sscanf(loopInput, "%d", &loop) == 1 && (loop == 1 || loop == 3)) {
		        break;
		    } else {
		        printf("Invalid input. Please enter 1 or 3.\n");
		    }
		}

    }

    return 0;
}

// ===== Helper Functions Here =====

// Function to collect user's name, IC number, and phone number
void Userdetails(SportRental *sport) {
    printf("\nEnter your name         : ");
    fgets(sport->name, MAX_STRING, stdin);
    sport->name[strcspn(sport->name, "\n")] = '\0';

    printf("Enter your IC number    : ");
    fgets(sport->ic_num, MAX_STRING, stdin);
    sport->ic_num[strcspn(sport->ic_num, "\n")] = '\0';

    printf("Enter your phone number : ");
    fgets(sport->phone_num, MAX_STRING, stdin);
    sport->phone_num[strcspn(sport->phone_num, "\n")] = '\0';
}

// Function to allow user to choose between COURT or NON-COURT
char* chooseCourtType(char *courtCode) {
    while (1) {
        printf("\n1) COURT\n");
        printf("2) NON-COURT\n");
        printf("Choose Type of court: ");
        fgets(courtCode, 10, stdin);
        courtCode[strcspn(courtCode, "\n")] = '\0'; // remove newline

        if (strcmp(courtCode, "1") == 0) {
            printf("\nYou chose COURT!\n");
            return courtCode;
        } else if (strcmp(courtCode, "2") == 0) {
            printf("\nYou chose NON-COURT!\n");
            return courtCode;
        } else {
            printf("INVALID TYPE OF COURT. Please enter 1 or 2.\n");
        }
    }
}

// Function to choose a COURT sport (Volleyball, Badminton, Netball)
int chooseSportForCourt() {
    char input[10];
    int choice;
    while (1) {
        printf("1) Volleyball\n2) Badminton\n3) Netball\nChoose Type Of Sport: ");
        fgets(input, sizeof(input), stdin);

        if (sscanf(input, "%d", &choice) == 1 && choice >= 1 && choice <= 3) {
            return choice;
        } else {
            printf("INVALID TYPE OF SPORT. Please choose 1-3.\n\n");
        }
    }
}

// Function to choose a NON-COURT sport (Swimming, Archery, Cycling)
int chooseSportForNonCourt() {
    char input[10];
    int choice;
    while (1) {
        printf("1) Swimming\n2) Archery\n3) Cycling\nChoose Type Of Sport: ");
        fgets(input, sizeof(input), stdin);

        if (sscanf(input, "%d", &choice) == 1 && choice >= 1 && choice <= 3) {
            return choice;
        } else {
            printf("INVALID TYPE OF SPORT. Please choose 1-3.\n\n");
        }
    }
}

// Function to route the user to the correct sport selector based on court type
int chooseSport(const char *courtCode) {
    if (strcmp(courtCode, "1") == 0)
        return chooseSportForCourt();
    else
        return chooseSportForNonCourt();
}

// Function to get whether the rental is on a weekday or weekend
char* getWeekType(char *weekTypeAnswer) {
    do {
        printf("Weekday or Weekend (WD/WK): ");
        fgets(weekTypeAnswer, 5, stdin);
        weekTypeAnswer[strcspn(weekTypeAnswer, "\n")] = '\0';

        if (strcmp(weekTypeAnswer, "WD") != 0 && strcmp(weekTypeAnswer, "WK") != 0) {
            printf("INVALID TYPE OF WEEK. Use 'WD' or 'WK'.\n\n");
        }
    } while (strcmp(weekTypeAnswer, "WD") != 0 && strcmp(weekTypeAnswer, "WK") != 0);
    return weekTypeAnswer;
}

// Function to ask if user wants to rent equipment (returns 1 for yes, 0 for no)
int wantEquipmentRental() {
    char choice[10];
    do {
        printf("Do you want to rent equipment? (Y/N): ");
        fgets(choice, 10, stdin);
        choice[strcspn(choice, "\n")] = '\0';

        if (strcmp(choice, "Y") == 0 || strcmp(choice, "y") == 0)
            return 1;
        else if (strcmp(choice, "N") == 0 || strcmp(choice, "n") == 0)
            return 0;
        else
            printf("Invalid choice. Enter Y or N.\n\n");
    } while (1);
}

// Function to let user choose equipment and add cost/quantity
void chooseEquipment(int *totalEquipmentCount, float *totalEquipmentCost) {
    char input[10];
    int choice, quantity;
    float price = 0.0f;

    while (1) {
        printf("1) Racket\n2) ShuttleCock\n3) Volleyball's Ball\n4) Netball's Ball\n");
        printf("5) Goggle\n6) Swimming Cap\n7) Full Set Bow\n8) Arrow\n9) Gloves\n10) Knee & Elbow Pad\n");
        printf("Choose Equipment: ");
        fgets(input, sizeof(input), stdin);

        if (sscanf(input, "%d", &choice) != 1 || choice < 1 || choice > 10) {
            printf("Invalid equipment choice. Try again.\n\n");
            continue;
        }

        printf("Enter the quantity: ");
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &quantity) != 1 || quantity <= 0) {
            printf("Invalid quantity. Try again.\n\n");
            continue;
        }

        switch (choice) {
            case 1: price = 7.0f; break;
            case 2: price = 3.0f; break;
            case 3: price = 5.0f; break;
            case 4: price = 5.0f; break;
            case 5: price = 4.0f; break;
            case 6: price = 8.0f; break;
            case 7: price = 10.0f; break;
            case 8: price = 3.0f; break;
            case 9: price = 5.0f; break;
            case 10: price = 5.0f; break;
        }

        *totalEquipmentCount += quantity;
        *totalEquipmentCost += price * quantity;
        printf("Price for chosen equipment (x%d): RM%.2f\n\n", quantity, price * quantity);
        break;
    }
}

// Function to calculate the full rental cost including discounts and equipment
float calculateTotalCost(float price, int hours, int withMembership, int equipmentRental, float equipmentCost) {
    float total = price * hours;
    if (equipmentRental) total += equipmentCost;
    if (withMembership) total *= (1.0f - MEMBERSHIP_DISCOUNT_RATE);
    return total;
}

// Function to authenticate staff login and greet staff user
void staffLogin(char *currentStaffName) {
    char enteredID[MAX_STRING], enteredPassword[MAX_STRING];

    printf("Enter Staff Name: ");
    fgets(currentStaffName, MAX_STRING, stdin);
    currentStaffName[strcspn(currentStaffName, "\n")] = '\0';

    printf("Enter staff ID: ");
    fgets(enteredID, MAX_STRING, stdin);
    enteredID[strcspn(enteredID, "\n")] = '\0';

    printf("Enter staff password: ");
    fgets(enteredPassword, MAX_STRING, stdin);
    enteredPassword[strcspn(enteredPassword, "\n")] = '\0';

    if (strcmp(enteredID, "S101") == 0 && strcmp(enteredPassword, "staff101") == 0) {
        printf("\nLogin successful! Welcome, %s!\n\n", currentStaffName);
    } else {
        printf("Invalid staff credentials. Exiting the program.\n");
        exit(1);
    }
}

// Function to calculate and display highest, lowest, and average total rental cost
void calculateStatistics(float totalCostList[], int rentalCount) {
    if (rentalCount == 0) {
        printf("No rentals to calculate statistics.\n");
        return;
    }

    float highest = totalCostList[0];
    float lowest = totalCostList[0];
    float total = 0.0f;
    int i;  // ? Declare variable before the loop

    for (i = 0; i < rentalCount; i++) {
        if (totalCostList[i] > highest) highest = totalCostList[i];
        if (totalCostList[i] < lowest) lowest = totalCostList[i];
        total += totalCostList[i];
    }

    float avg = total / rentalCount;

    printf("************ STAFF STATISTICS ************\n");
    printf("Highest Sport Rent                : RM%.2f\n", highest);
    printf("Lowest Sport Rent                 : RM%.2f\n", lowest);
    printf("Average Total Rent                : RM%.2f\n", avg);
    printf("******************************************\n\n");
}



