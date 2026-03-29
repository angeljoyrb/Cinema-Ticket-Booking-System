#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>


#define size 50
#define seatsize 10

void Menu();
void UserMenu();
void AdminMenu();
void AddMovie();
void EditMovieDetails();
void DeleteMovie();
void ProcessPayment();
void SignUp();
void LogInUser();
void LogInAdmin();
void DisplayMovies();
void SeatSelect();
void BuyTicket();
void SearchMovies();
void CancelTicket();

int isValidNumber(const char *str);
char selectedSeat[size];

struct UserInfo {
    char fullname[100];
    int day, month, year;
    char username[50];
    char email[100];
    char password[50];
    char password2[50];
}user;
struct AdminInfo {
    char fullname[size];
    int day;
    int month;
    int year;
    char email[size];
    char adminname[size];
    char password[size];
    char password2[size];
}admin;
struct MTS {
    char seat[size];
    char ratings[size];
    int cinemanumber;
    char showtime[size];
    int price;
    char title[size];
    char genre[size];
    char director[size];
    char duration[size];
    int rating;
    char paymethod[size];
    char email[size];
    int quantity;
} movie, movies[size];
int isValidNumber(const char *str) {
    for (int i = 0; str[i]; i++) {
	if (!isdigit(str[i])) return 0;
    }
    return 1;
}
void CancelTicket() {
    FILE *file_ptr;
    char email[100];
    char line[200];
    int ticketCount = 0;
    struct {
	char title[100];
	char rating[10];
	int cinema;
	char showtime[50];
	int price;
	char seat[10];
	long int position;  // Store file position for this ticket
    } tickets[10];  // Array to store up to 10 tickets

    // Email validation loop
    do {
	clrscr();
	printf("\n\n\t\t+-----------------------------------------+\n");
	printf("\t\t|         Cancel Ticket Interface          |\n");
	printf("\t\t+-----------------------------------------+\n\n");
	printf("\t\tEnter your email to view your tickets: ");
	fflush(stdin);
	gets(email);

	// Validate email format
	char *at = strchr(email, '@');
	char *dot = strrchr(email, '.');
	if (!at || !dot || at > dot || strlen(email) == 0) {
	    printf("\n\t\tInvalid email format! Press any key to try again...\n");
	    getch();
	    continue;
	}
	break;
    } while (1);

    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\ticket.txt", "r");
    if (file_ptr == NULL) {
	printf("\n\n\t\tTICKET.txt not found.\n");
	getch();
	UserMenu();
	return;
    }

    // Read all tickets for this email
    while (fgets(line, sizeof(line), file_ptr) && ticketCount < 10) {
	if (strncmp(line, "Email: ", 7) == 0) {
	    char currentEmail[100];
	    sscanf(line, "Email: %[^\n]", currentEmail);

	    if (strcmp(currentEmail, email) == 0) {
		tickets[ticketCount].position = ftell(file_ptr) - strlen(line);

		// Read ticket details
		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Title: %[^\n]", tickets[ticketCount].title);

		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Rating: %[^\n]", tickets[ticketCount].rating);

		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Cinema: %d", &tickets[ticketCount].cinema);

		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Show Time: %[^\n]", tickets[ticketCount].showtime);

		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Price: %d", &tickets[ticketCount].price);

		fgets(line, sizeof(line), file_ptr);
		if (sscanf(line, "Seat: %[^\n]", tickets[ticketCount].seat) != 1) {
		    strcpy(tickets[ticketCount].seat, "N/A");
		}

		fgets(line, sizeof(line), file_ptr); // Skip blank line
		ticketCount++;
	    } else {
		// Skip other users' tickets
		for (int i = 0; i < 7; i++) {
		    fgets(line, sizeof(line), file_ptr);
		}
	    }
	}
    }
    fclose(file_ptr);

    if (ticketCount == 0) {
	printf("\n\t\tNo tickets found for this email.\n");
	getch();
	UserMenu();
	return;
    }

    // Display tickets with navigation
    int currentTicket = 0;
    int choice;
    char confirm;

    do {
	clrscr();
	printf("\n\n\t\t+-----------------------------------------+\n");
	printf("\t\t|            Your Ticket Details           |\n");
	printf("\t\t+-----------------------------------------+\n");
	printf("\t\t           Ticket %d of %d\n", currentTicket + 1, ticketCount);
	printf("\t\t-----------------------------------------\n");
	printf("\t\tTitle    : %s\n", tickets[currentTicket].title);
	printf("\t\tRating   : %s\n", tickets[currentTicket].rating);
	printf("\t\tCinema   : %d\n", tickets[currentTicket].cinema);
	printf("\t\tShowtime : %s\n", tickets[currentTicket].showtime);
	printf("\t\tPrice    : PHP %d\n", tickets[currentTicket].price);
	printf("\t\tSeat     : %s\n", tickets[currentTicket].seat);
	printf("\t\t-----------------------------------------\n\n");

	printf("\t\tOptions:\n");
	printf("\t\t1. Next Ticket\n");
	printf("\t\t2. Previous Ticket\n");
	printf("\t\t3. Cancel This Ticket\n");
	printf("\t\t4. Exit to Menu\n");
	printf("\t\tChoice: ");

	// Input validation for choice
	char choice_str[10];
	int valid_choice = 0;
	do {
	    fflush(stdin);
	    gets(choice_str);

	    // Check if input is a number
	    int i;
	    valid_choice = 1;
	    for (i = 0; choice_str[i] != '\0'; i++) {
		if (!isdigit(choice_str[i])) {
		    valid_choice = 0;
		    break;
		}
	    }

	    if (valid_choice) {
		choice = atoi(choice_str);
		if (choice < 1 || choice > 4) {
		    valid_choice = 0;
		}
	    }

	    if (!valid_choice) {
		printf("\n\t\tInvalid choice! Please enter a number between 1 and 4: ");
	    }
	} while (!valid_choice);

	switch(choice) {
	    case 1:
		if (currentTicket < ticketCount - 1) {
		    currentTicket++;
		} else {
		    printf("\n\t\tThis is the last ticket!");
		    getch();
		}
		break;
	    case 2:
		if (currentTicket > 0) {
		    currentTicket--;
		} else {
		    printf("\n\t\tThis is the first ticket!");
		    getch();
		}
		break;
	    case 3:
		do {
		    printf("\n\t\tAre you sure you want to cancel this ticket? (Y/N): ");
		    fflush(stdin);
		    scanf(" %c", &confirm);
		    confirm = toupper(confirm);

		    if (confirm != 'Y' && confirm != 'N') {
			printf("\n\t\tPlease enter Y or N only!");
			getch();
		    }
		} while (confirm != 'Y' && confirm != 'N');

		if (confirm == 'Y') {
		    // Remove from taken seats
		    FILE *taken_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\taken.txt", "r");
		    FILE *temp_taken = fopen("C:\\TURBOC3\\BIN\\MTS\\temp_taken.txt", "w");
		    char seat_line[20];

		    if (taken_ptr != NULL && temp_taken != NULL) {
			while (fgets(seat_line, sizeof(seat_line), taken_ptr)) {
			    seat_line[strcspn(seat_line, "\n")] = '\0';
			    if (strcmp(seat_line, tickets[currentTicket].seat) != 0) {
				fprintf(temp_taken, "%s\n", seat_line);
			    }
			}
			fclose(taken_ptr);
			fclose(temp_taken);
			remove("C:\\TURBOC3\\BIN\\MTS\\taken.txt");
			rename("C:\\TURBOC3\\BIN\\MTS\\temp_taken.txt", "C:\\TURBOC3\\BIN\\MTS\\taken.txt");
		    }

		    // Remove from tickets file
		    FILE *temp_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\temp.txt", "w");
		    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\ticket.txt", "r");

		    if (file_ptr != NULL && temp_ptr != NULL) {
			char buffer[1000];
			while (fgets(buffer, sizeof(buffer), file_ptr)) {
			    long int pos = ftell(file_ptr) - strlen(buffer);
			    if (pos != tickets[currentTicket].position) {
				fputs(buffer, temp_ptr);
			    } else {
				// Skip this ticket's lines
				for (int i = 0; i < 7; i++) {
				    fgets(buffer, sizeof(buffer), file_ptr);
				}
			    }
			}
			fclose(file_ptr);
			fclose(temp_ptr);
			remove("C:\\TURBOC3\\BIN\\MTS\\ticket.txt");
			rename("C:\\TURBOC3\\BIN\\MTS\\temp.txt", "C:\\TURBOC3\\BIN\\MTS\\ticket.txt");
		    }

		    printf("\n\t\tTicket cancelled successfully!\n");
		    printf("\t\tPress any key to return to menu...");
		    getch();
		    UserMenu();
		    return;
		}
		break;
	    case 4:
		UserMenu();
		return;
	}
    } while (1);
}
void RecentPurchase() {
    FILE *file_ptr;
    char email[100];
    char line[200];
    int ticketCount = 0;
    struct {
	char title[100];
	char rating[10];
	int cinema;
	char showtime[50];
	int price;
	char seat[10];
    } tickets[10];  // Array to store up to 10 tickets

    clrscr();
    printf("\n\n\t\tEnter your email: ");
    fflush(stdin);
    gets(email);

    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\ticket.txt", "r");
    if (file_ptr == NULL) {
	printf("\n\n\t\tTICKET.txt not found.\n");
	getch();
	UserMenu();
	return;
    }

    // Read all tickets for this email
    while (fgets(line, sizeof(line), file_ptr) && ticketCount < 10) {
	if (strncmp(line, "Email: ", 7) == 0) {
	    char currentEmail[100];
	    sscanf(line, "Email: %[^\n]", currentEmail);

	    if (strcmp(currentEmail, email) == 0) {
		// Read ticket details
		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Title: %[^\n]", tickets[ticketCount].title);

		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Rating: %[^\n]", tickets[ticketCount].rating);

		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Cinema: %d", &tickets[ticketCount].cinema);

		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Show Time: %[^\n]", tickets[ticketCount].showtime);

		fgets(line, sizeof(line), file_ptr);
		sscanf(line, "Price: %d", &tickets[ticketCount].price);

		fgets(line, sizeof(line), file_ptr);
		if (sscanf(line, "Seat: %[^\n]", tickets[ticketCount].seat) != 1) {
		    strcpy(tickets[ticketCount].seat, "N/A");
		}

		fgets(line, sizeof(line), file_ptr); // Skip blank line
		ticketCount++;
	    } else {
		// Skip other users' tickets
		for (int i = 0; i < 7; i++) {
		    fgets(line, sizeof(line), file_ptr);
		}
	    }
	}
    }
    fclose(file_ptr);

    if (ticketCount == 0) {
	printf("\n\t\tNo tickets found for this email.\n");
	getch();
	UserMenu();
	return;
    }

    // Display tickets with navigation
    int currentTicket = 0;
    char choice;

    do {
	clrscr();
	printf("\n\n\t\t+-----------------------------------------+\n");
	printf("\t\t|         Recent Purchase Details         |\n");
	printf("\t\t+-----------------------------------------+\n");
	printf("\t\t           Ticket %d of %d\n", currentTicket + 1, ticketCount);
	printf("\t\t-----------------------------------------\n");
	printf("\t\tTitle    : %s\n", tickets[currentTicket].title);
	printf("\t\tRating   : %s\n", tickets[currentTicket].rating);
	printf("\t\tCinema   : %d\n", tickets[currentTicket].cinema);
	printf("\t\tShowtime : %s\n", tickets[currentTicket].showtime);
	printf("\t\tPrice    : PHP %d\n", tickets[currentTicket].price);
	printf("\t\tSeat     : %s\n", tickets[currentTicket].seat);
	printf("\t\t-----------------------------------------\n\n");

	printf("\t\tNavigation:\n");
	printf("\t\t1. Next Ticket\n");
	printf("\t\t2. Previous Ticket\n");
	printf("\t\t3. Exit to Menu\n");
	printf("\t\tChoice: ");

	fflush(stdin);
	scanf("%d", &choice);

	switch(choice) {
	    case 1:
		if (currentTicket < ticketCount - 1) currentTicket++;
		break;
	    case 2:
		if (currentTicket > 0) currentTicket--;
		break;
	    case 3:
		UserMenu();
		return;
	}
    } while (1);
}

void SeatSelect() {
    clrscr();
    FILE* file_ptr;
    FILE* file_ptr2;
    FILE* file_ptr3;
    char string[7];
    char seatSelection[50];  // Increased size to check for multiple seats
    char str[4];
    char confirm;
    int occupied = 0;

    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\seatlist.txt", "r");

    if (file_ptr == NULL) {
        printf("\n\n\t\t SEATLIST.txt not found.\n");
        getch();
        return;
    }

    while (1) {
        clrscr();
        printf("\n\t\t Available Seats:\n");
        printf("\t\t XX / XXX - Already reserved\n\n");

        // Reset file pointer to start
        rewind(file_ptr);

        // Display seat map
        char ch;
        while ((ch = fgetc(file_ptr)) != EOF) {
            printf("%c", ch);
        }

        printf("\n\n\t\t Enter one seat only (e.g., A1, B5): ");
        fgets(seatSelection, sizeof(seatSelection), stdin);
        seatSelection[strcspn(seatSelection, "\n")] = '\0';

        // Check for spaces, commas, or multiple seats
        if (strchr(seatSelection, ' ') != NULL || strchr(seatSelection, ',') != NULL) {
            printf("\n\n\t\t Please enter only ONE seat (e.g., A1).\n");
            getch();
            continue;
        }

        if (strlen(seatSelection) > 3) {
            printf("\n\n\t\t Invalid seat format. Please enter one seat only.\n");
            getch();
            continue;
        }

        seatSelection[0] = toupper(seatSelection[0]);

        if (strlen(seatSelection) == 2) {
            if (seatSelection[0] < 'A' || seatSelection[0] > 'E' ||
                seatSelection[1] < '1' || seatSelection[1] > '9') {
                printf("\n\n\t\t Invalid seat format. Use format like 'A1' to 'E9'.\n");
                getch();
                continue;
            }
        } else if (strlen(seatSelection) == 3) {
            if (seatSelection[0] < 'A' || seatSelection[0] > 'E' ||
                seatSelection[1] != '1' || seatSelection[2] != '0') {
                printf("\n\n\t\t Invalid seat format. For row 10, use format like 'A10'.\n");
                getch();
                continue;
            }
        } else {
            printf("\n\n\t\t Invalid seat format. Please use correct format (e.g., A1, B10).\n");
            getch();
            continue;
        }

        // Check if seat is occupied
        occupied = 0;
        file_ptr3 = fopen("C:\\TURBOC3\\BIN\\MTS\\taken.txt", "r");
        if (file_ptr3 == NULL) {
            printf("\n\n\t\t TAKEN.txt not found.\n");
            getch();
            return;
        }

        while (fgets(string, sizeof(string), file_ptr3) != NULL) {
            string[strcspn(string, "\n")] = '\0';
            if (strcmp(string, seatSelection) == 0) {
                occupied = 1;
                break;
            }
        }
        fclose(file_ptr3);

        if (occupied) {
            printf("\n\n\t\t Selected seat is already occupied.\n");
            getch();
            continue;
        }

        // Confirm seat selection
        while (1) {
            clrscr();
            printf("\n\t\t Available Seats:\n");
            printf("\t\t XX / XXX - Already reserved\n\n");

            rewind(file_ptr);
            char ch;
            while ((ch = fgetc(file_ptr)) != EOF) {
                printf("%c", ch);
            }

            printf("\n\n\t\t Selected Seat: %s\n", seatSelection);
            printf("\n\t\t Confirm seat %s? (Y/N): ", seatSelection);
            scanf(" %c", &confirm);
            fflush(stdin);

            if (confirm == 'Y' || confirm == 'y') {
                // ✅ Save selected seat to global variable
                strcpy(selectedSeat, seatSelection);

                // Save to taken list
                file_ptr3 = fopen("C:\\TURBOC3\\BIN\\MTS\\taken.txt", "a");
                fprintf(file_ptr3, "%s\n", seatSelection);
                fclose(file_ptr3);

                // Update seat display
                file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\seatlist.txt", "r");
                file_ptr2 = fopen("C:\\TURBOC3\\BIN\\MTS\\temp.txt", "w");

                while (fgets(str, sizeof(str), file_ptr) != NULL) {
                    if (strncmp(str, seatSelection, strlen(seatSelection)) == 0 &&
                        !isalnum(str[strlen(seatSelection)])) {
                        if (strlen(seatSelection) == 2)
                            strcpy(str, "XX ");
                        else
                            strcpy(str, "XXX");
                    }
                    fprintf(file_ptr2, "%s", str);
                }

                fclose(file_ptr);
                fclose(file_ptr2);

                remove("C:\\TURBOC3\\BIN\\MTS\\seatlist.txt");
                rename("C:\\TURBOC3\\BIN\\MTS\\temp.txt", "C:\\TURBOC3\\BIN\\MTS\\seatlist.txt");

                printf("\n\n\t\t Seat %s selected successfully.\n", seatSelection);
                getch();
                return;
            } else if (confirm == 'N' || confirm == 'n') {
                break;  // Go back to seat selection
            }
        }
    }
}
void ProcessPayment() {
    char cardNumber[20];
    char cvv[4];
    char GcashNumber[12];
    char pin[5];
    char ch;
    int valid = 0;
    int paymentOption;
    int confirm = 0;

    while (!valid) {
	clrscr();
	printf("\n\n\t\t Choose your payment method:\n");
	printf("\t\t 1. Credit Card\n");
	printf("\t\t 2. Gcash\n");
	printf("\t\t Enter choice: ");
	scanf("%d", &paymentOption);
	getchar();

	if (paymentOption == 1)
	    strcpy(movie.paymethod, "CREDIT CARD");
	else if (paymentOption == 2)
	    strcpy(movie.paymethod, "GCASH");
	else {
	    printf("\n\t\t Invalid payment option.\n");
	    getch();
	    continue;
	}

	while (!confirm) {
	    clrscr();
	    printf("\n\n\t\t+----------------------------------------+\n");
	    printf("\t\t|           Payment Details               |\n");
	    printf("\t\t+----------------------------------------+\n\n");

	    if (paymentOption == 1) {
		printf("\n\t\t Enter credit card number (max 10 digits): ");
		scanf("%s", cardNumber);
		getchar();

		if (strlen(cardNumber) != 10 || strspn(cardNumber, "0123456789") != 10) {
		    printf("\n\t\t Invalid card number. Please enter exactly 10 digits.\n");
		    getch();
		    continue;
		}

		printf("\t\t Enter 3-4 digit CVV: ");
		scanf("%s", cvv);
		getchar();

		if (strlen(cvv) < 3 || strlen(cvv) > 4 || strspn(cvv, "0123456789") != strlen(cvv)) {
		    printf("\n\t\t Invalid CVV. Please enter 3-4 digits.\n");
		    getch();
		    continue;
		}

	    } else {
		printf("\n\t\t Enter your Gcash number (+63): ");
		scanf("%s", GcashNumber);
		getchar();

		if (strlen(GcashNumber) != 10 || strspn(GcashNumber, "0123456789") != 10) {
		    printf("\n\t\t Invalid Gcash number. Please enter exactly 10 digits.\n");
		    getch();
		    continue;
		}

		printf("\t\t Enter 4-digit PIN: ");
		scanf("%s", pin);
		getchar();

		if (strlen(pin) != 4 || strspn(pin, "0123456789") != 4) {
		    printf("\n\t\t Invalid PIN. Please enter exactly 4 digits.\n");
		    getch();
		    continue;
		}
	    }

	    while(1) {
		clrscr();
		printf("\n\n\t\t+----------------------------------------+\n");
		printf("\t\t|           Confirm Payment              |\n");
		printf("\t\t+----------------------------------------+\n\n");
		printf("\t\t Payment Method: %s\n", movie.paymethod);
		printf("\t\t Amount: P%d\n\n", movie.price);
		printf("\t\t Confirm payment? (Y/N): ");
		scanf(" %c", &ch);
		getchar();

		if (ch == 'Y' || ch == 'y') {
		    FILE *filePtr = fopen("C:\\TURBOC3\\BIN\\MTS\\ticket.txt", "a");
		    if (filePtr == NULL) {
			printf("\n\t\t Error opening file for writing.\n");
			getch();
			return;
		    }

		    fprintf(filePtr, "Amount Paid: P%d \n", movie.price);
		    fprintf(filePtr, "Payment: %s\n", movie.paymethod);
		    fclose(filePtr);

		    printf("\n\t\t Payment of %d PHP via %s processed successfully.\n", movie.price, movie.paymethod);
		    confirm = 1;
		    valid = 1;
		    getch();
		    break;
		} else if (ch == 'N' || ch == 'n') {
		    UserMenu();
		    return;  // Go back to payment details
		}
		// If invalid choice, loop will continue and screen will clear
	    }
	}
    }
}
void BuyTicket() {
    clrscr();
    int movieChoice, numTickets;
    char paymethod[size];
    FILE *purchaseFile;
    FILE *movieFile;
    int movieCount = 0;
    int searchNumber;
    int matchingMovies[size];
    int matchCount = 0;
    int i, j;
    char confirm;

    movieFile = fopen("C:\\TURBOC3\\BIN\\MTS\\movie.txt", "r");
    if (movieFile == NULL) {
        printf("\n\n\t\t MOVIE.txt not found.\n");
        getch();
        return;
    }

    memset(movies, 0, sizeof(movies));

    char line[200];
    while (fgets(line, sizeof(line), movieFile) && movieCount < size) {
        if (strncmp(line, "Title: ", 7) == 0) {
            line[strcspn(line, "\n")] = 0;
            strcpy(movies[movieCount].title, line + 7);

            fgets(line, sizeof(line), movieFile);
            sscanf(line, "Rating: %[^\n]", movies[movieCount].ratings);

            fgets(line, sizeof(line), movieFile);
            sscanf(line, "Genre: %[^\n]", movies[movieCount].genre);

            fgets(line, sizeof(line), movieFile);
            sscanf(line, "Director: %[^\n]", movies[movieCount].director);

            fgets(line, sizeof(line), movieFile);
            sscanf(line, "Cinema: %d", &movies[movieCount].cinemanumber);

            fgets(line, sizeof(line), movieFile);
            sscanf(line, "Length: %[^\n]", movies[movieCount].duration);

            fgets(line, sizeof(line), movieFile);
            sscanf(line, "Star Rating: %d", &movies[movieCount].rating);

            fgets(line, sizeof(line), movieFile);
            sscanf(line, "Show Time: %[^\n]", movies[movieCount].showtime);

            fgets(line, sizeof(line), movieFile);
            sscanf(line, "Price: %d", &movies[movieCount].price);

            fgets(line, sizeof(line), movieFile); // skip empty line
            movieCount++;
        }
    }
    fclose(movieFile);

    if (movieCount == 0) {
        printf("\n\n\t\t No movies available.\n");
        getch();
        return;
    }

    while (1) {
        clrscr();
        printf("\n\n\t\t Available Movies:\n\n");
        for (i = 0; i < movieCount; i++) {
            printf("\t\t %d. %s\n", i + 1, movies[i].title);
        }

        printf("\n\t\t Enter movie number (1-%d): ", movieCount);
        scanf("%d", &searchNumber);
        fflush(stdin);

        if (searchNumber < 1 || searchNumber > movieCount) {
            printf("\n\t\t Invalid choice.\n");
            getch();
            continue;
        }
        break;
    }

    movieChoice = searchNumber - 1;
    clrscr();
    printf("\n\n\t\t+----------------------------------------------+\n");
    printf("\t\t|             Selected Movie Details           |\n");
    printf("\t\t+----------------------------------------------+\n\n");

    printf("\t\t Title    : %s\n", movies[movieChoice].title);
    printf("\t\t Rating   : %s\n", movies[movieChoice].ratings);
    printf("\t\t Genre    : %s\n", movies[movieChoice].genre);
    printf("\t\t Director : %s\n", movies[movieChoice].director);
    printf("\t\t Cinema   : %d\n", movies[movieChoice].cinemanumber);
    printf("\t\t Length   : %s\n", movies[movieChoice].duration);
    printf("\t\t Show Time: %s\n", movies[movieChoice].showtime);
    printf("\t\t Price    : %d\n", movies[movieChoice].price);
    printf("\t\t----------------------------------------\n\n");

    while (1) {
        printf("\t\tDo you want to purchase tickets for this movie? (Y/N): ");
        scanf(" %c", &confirm);
        fflush(stdin);

        if (confirm == 'Y' || confirm == 'y') {
            break;
        } else if (confirm == 'N' || confirm == 'n') {
            UserMenu();
            return;
        } else {
            printf("\n\t\tInvalid choice.\n");
            getch();
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|             Selected Movie Details           |\n");
            printf("\t\t+----------------------------------------------+\n\n");
            printf("\t\t Title    : %s\n", movies[movieChoice].title);
            printf("\t\t Rating   : %s\n", movies[movieChoice].ratings);
            printf("\t\t Genre    : %s\n", movies[movieChoice].genre);
            printf("\t\t Director : %s\n", movies[movieChoice].director);
            printf("\t\t Cinema   : %d\n", movies[movieChoice].cinemanumber);
            printf("\t\t Length   : %s\n", movies[movieChoice].duration);
            printf("\t\t Show Time: %s\n", movies[movieChoice].showtime);
            printf("\t\t Price    : %d\n", movies[movieChoice].price);
            printf("\t\t----------------------------------------\n\n");
        }
    }

    SeatSelect();
    movie = movies[movieChoice];
    strcpy(movie.seat, selectedSeat);
    ProcessPayment();

    purchaseFile = fopen("C:\\TURBOC3\\BIN\\MTS\\ticket.txt", "a");
    if (purchaseFile == NULL) {
        printf("\n\t\tUnable to open purchase file.\n");
        getch();
        return;
    }
    fprintf(purchaseFile, "Email: %s\n", user.email);
    fprintf(purchaseFile, "Title: %s\n", movie.title);
    fprintf(purchaseFile, "Rating: %s\n", movie.ratings);
    fprintf(purchaseFile, "Cinema: %d\n", movie.cinemanumber);
    fprintf(purchaseFile, "Show Time: %s\n", movie.showtime);
    fprintf(purchaseFile, "Price: %d\n", movie.price);
    fprintf(purchaseFile, "Seat: %s\n", movie.seat);
    fprintf(purchaseFile, "Amount Paid: P%d\n", movie.price);
    fprintf(purchaseFile, "----------------------------------------\n");

    fclose(purchaseFile);

    printf("\n\t\t Press any key to return to menu...");
    getch();
    UserMenu();
}

void DisplayMovies() {
    clrscr();
    int n = 0;
    char buffer[100];
    FILE *file_ptr;
    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\MOVIE.TXT", "r");

    if (file_ptr == NULL) {
        printf("File not found\n");
        getch();
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), file_ptr)) {
        if (strncmp(buffer, "Title: ", 7) != 0) continue;
        strcpy(movies[n].title, buffer + 7);
        movies[n].title[strcspn(movies[n].title, "\n")] = '\0';

        fgets(buffer, sizeof(buffer), file_ptr);
        strcpy(movies[n].ratings, buffer + 8);
        movies[n].ratings[strcspn(movies[n].ratings, "\n")] = '\0';

        fgets(buffer, sizeof(buffer), file_ptr);
        strcpy(movies[n].genre, buffer + 7);
        movies[n].genre[strcspn(movies[n].genre, "\n")] = '\0';

        fgets(buffer, sizeof(buffer), file_ptr);
        strcpy(movies[n].director, buffer + 10);
        movies[n].director[strcspn(movies[n].director, "\n")] = '\0';

        fgets(buffer, sizeof(buffer), file_ptr);
        sscanf(buffer, "Cinema: %d", &movies[n].cinemanumber);

        fgets(buffer, sizeof(buffer), file_ptr);
        strcpy(movies[n].duration, buffer + 8);
        movies[n].duration[strcspn(movies[n].duration, "\n")] = '\0';

        fgets(buffer, sizeof(buffer), file_ptr);
        sscanf(buffer, "Star Rating: %d", &movies[n].rating);

        fgets(buffer, sizeof(buffer), file_ptr);
        strcpy(movies[n].showtime, buffer + 11);
        movies[n].showtime[strcspn(movies[n].showtime, "\n")] = '\0';

        fgets(buffer, sizeof(buffer), file_ptr);
        sscanf(buffer, "Price: %d", &movies[n].price);

        fgets(buffer, sizeof(buffer), file_ptr); // Skip blank line

        n++;
        if (n >= size) break;
    }

    fclose(file_ptr);

    int moviesPerPage = 2;
    int totalPages = (n == 0) ? 1 : ((n - 1) / moviesPerPage + 1);
    int currentPage = 1;

    while (1) {
        int start = (currentPage - 1) * moviesPerPage;
        int end = start + moviesPerPage;
        if (end > n) end = n;

        clrscr();
        printf("\nPage %d/%d\n", currentPage, totalPages);
        printf("+----+--------------------+----------------+----------+--------+---------------+\n");
        printf("| No |       Title        |     Genre      |  Length  | Rating |    Showtime   |\n");
        printf("+----+--------------------+----------------+----------+--------+---------------+\n");

        for (int i = start; i < end; i++) {
            printf("| %2d | %-18s | %-14s | %-8s | %-6s | %-13s |\n",
                i + 1,
                movies[i].title,
                movies[i].genre,
                movies[i].duration,
                movies[i].ratings,
                movies[i].showtime);
            printf("+----+--------------------+----------------+----------+--------+---------------+\n");
        }

        printf("\n");
        printf("\t\t 1. Next Page\n");
        printf("\t\t 2. Previous Page\n");
        printf("\t\t 3. Proceed to Buy Ticket\n");
        printf("\t\t 4. Back to Main Menu\n");

        char option_str[5];
        printf("\n\t\t Enter your choice: ");
        scanf(" %s", option_str);
        fflush(stdin);

        int option = atoi(option_str);

        if (option == 1 && currentPage < totalPages) {
            currentPage++;
        } else if (option == 2 && currentPage > 1) {
            currentPage--;
        } else if (option == 3) {
            BuyTicket();
            break;
        } else if (option == 4) {
            UserMenu();
            break;
        } else {
            printf("\t\t Invalid option. Press any key to continue...\n");
            getch();
        }
    }
}
void UserMenu() {
    clrscr();
    int choice;
    do {
        clrscr();
        printf("\n\n\n\n\t\t+-------------------------------------------------+\n");
        printf("\t\t|                     M E N U                     |\n");
        printf("\t\t+-------------------------------------------------+\n\n");
        printf("\t\t 1. View Movies\n");
        printf("\t\t 2. View Recent Purchase\n");
        printf("\t\t 3. Buy Tickets\n");
        printf("\t\t 4. Cancellation of Ticket\n");
        printf("\t\t 5. Log Out\n\n");
        printf("\t\t Enter your choice: ");
        scanf("%d", &choice);
        fflush(stdin);
        switch (choice) {
            case 1:
                DisplayMovies();
                return;
            case 2:
                RecentPurchase();
                return;
            case 3:
                BuyTicket();
                return;
            case 4:
                CancelTicket();
                return;
            case 5:
                clrscr();
                printf("\n\n\n\n\t\t Are you sure you want to Log Out?\n");
                printf("\t\t Press Y if Yes and N if No: ");
                char confirm;
                scanf(" %c", &confirm);
                fflush(stdin);
                if(confirm == 'Y' || confirm == 'y')
                    Menu();
                break;
            default:
                printf("\n\t\tInvalid choice! Press any key to try again...");
                getch();
        }
    } while(1);
}
void AdminMenu(){
    int choice;

    clrscr();
    printf("\n\n\n\n\t\t+-------------------------------------------------+\n");
    printf("\t\t|                     M E N U                     |\n");
    printf("\t\t+-------------------------------------------------+\n\n");
    printf("\t\t 1. Add Movies\n");
    printf("\t\t 2. Edit Movies\n");
    printf("\t\t 3. Delete Movies\n");
    printf("\t\t 4. Log out\n\n");
    printf("\t\t Enter your choice: ");
    scanf("%d", &choice);
    fflush(stdin);

    switch (choice) {
        case 1:
	    AddMovie();
	    break;
	case 2:
	    EditMovieDetails();
	    break;
	case 3:
	    DeleteMovie();
            break;
        case 4: {
            clrscr();
            char choice2;
            printf("\n\n\n\n\t\t Are you sure you want to Log Out?\n\n\t\t   Press Y if Yes and N if No\n\n\n");
            printf("\t\t Enter your choice: ");
            scanf(" %c", &choice2);
            fflush(stdin);

            if (choice2 == 'Y' || choice2 == 'y') {
                Menu();
            } else if (choice2 == 'N' || choice2 == 'n') {
                AdminMenu();
            } else {
                printf("\t\t Invalid choice. Returning to Admin Menu.\n");
                getch();
                AdminMenu();
            }
            break;
        }
        default:
            printf("\t\t Invalid choice. Please try again.\n");
            getch();
            AdminMenu();
            break;
    }
}
void DeleteMovie() {
    FILE *file_ptr, *temp_ptr;
    char movieTitleToDelete[size];
    int found = 0;
    char line[200];
    struct MTS temp_movie;

    clrscr();
    printf("\n\n\n\n\n\n\t\t Enter the title of the movie to delete: ");
    gets(movieTitleToDelete);
    fflush(stdin);

    // Open files
    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\movie.txt", "r");
    temp_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\temp.txt", "w");
    
    if (file_ptr == NULL || temp_ptr == NULL) {
        printf("\n\t\t Error opening files!\n");
        getch();
        if (file_ptr) fclose(file_ptr);
        if (temp_ptr) fclose(temp_ptr);
        AdminMenu();
        return;
    }

    // Read and process each movie
    while (fgets(line, sizeof(line), file_ptr)) {
        if (strncmp(line, "Title: ", 7) == 0) {
            // Store the title line
            strcpy(temp_movie.title, line + 7);
            temp_movie.title[strcspn(temp_movie.title, "\n")] = 0;

            // Read other movie details
            fgets(line, sizeof(line), file_ptr);
            sscanf(line, "Rating: %[^\n]", temp_movie.ratings);
            
            fgets(line, sizeof(line), file_ptr);
            sscanf(line, "Genre: %[^\n]", temp_movie.genre);
            
            fgets(line, sizeof(line), file_ptr);
            sscanf(line, "Director: %[^\n]", temp_movie.director);
            
            fgets(line, sizeof(line), file_ptr);
            sscanf(line, "Cinema: %d", &temp_movie.cinemanumber);
            
            fgets(line, sizeof(line), file_ptr);
            sscanf(line, "Length: %[^\n]", temp_movie.duration);
            
            fgets(line, sizeof(line), file_ptr);
            sscanf(line, "Star Rating: %d", &temp_movie.rating);
            
            fgets(line, sizeof(line), file_ptr);
            sscanf(line, "Show Time: %[^\n]", temp_movie.showtime);
            
            fgets(line, sizeof(line), file_ptr);
            sscanf(line, "Price: %d", &temp_movie.price);
            
            fgets(line, sizeof(line), file_ptr); // Read blank line

            // Check if this is the movie to delete
            if (strcmp(temp_movie.title, movieTitleToDelete) == 0) {
                found = 1;
                
                // Display movie details
                printf("\n\t\t Found movie:\n");
                printf("\t\t Title: %s\n", temp_movie.title);
                printf("\t\t Rating: %s\n", temp_movie.ratings);
                printf("\t\t Genre: %s\n", temp_movie.genre);
                printf("\t\t Director: %s\n", temp_movie.director);
                
                // Get confirmation
                printf("\n\t\t Delete this movie? (Y/N): ");
                char confirm;
                scanf(" %c", &confirm);
                fflush(stdin);

                if (confirm != 'Y' && confirm != 'y') {
                    // If not deleting, write movie to temp file
                    fprintf(temp_ptr, "Title: %s\n", temp_movie.title);
                    fprintf(temp_ptr, "Rating: %s\n", temp_movie.ratings);
                    fprintf(temp_ptr, "Genre: %s\n", temp_movie.genre);
                    fprintf(temp_ptr, "Director: %s\n", temp_movie.director);
                    fprintf(temp_ptr, "Cinema: %d\n", temp_movie.cinemanumber);
                    fprintf(temp_ptr, "Length: %s\n", temp_movie.duration);
                    fprintf(temp_ptr, "Star Rating: %d\n", temp_movie.rating);
                    fprintf(temp_ptr, "Show Time: %s\n", temp_movie.showtime);
                    fprintf(temp_ptr, "Price: %d\n\n", temp_movie.price);
                    printf("\n\t\t Deletion cancelled.\n");
                } else {
                    printf("\n\t\t Movie deleted successfully!\n");
                }
            } else {
                // Not the movie to delete, write it to temp file
                fprintf(temp_ptr, "Title: %s\n", temp_movie.title);
                fprintf(temp_ptr, "Rating: %s\n", temp_movie.ratings);
                fprintf(temp_ptr, "Genre: %s\n", temp_movie.genre);
                fprintf(temp_ptr, "Director: %s\n", temp_movie.director);
                fprintf(temp_ptr, "Cinema: %d\n", temp_movie.cinemanumber);
                fprintf(temp_ptr, "Length: %s\n", temp_movie.duration);
                fprintf(temp_ptr, "Star Rating: %d\n", temp_movie.rating);
                fprintf(temp_ptr, "Show Time: %s\n", temp_movie.showtime);
                fprintf(temp_ptr, "Price: %d\n\n", temp_movie.price);
            }
        }
    }

    // Close files
    fclose(file_ptr);
    fclose(temp_ptr);

    // Update files if movie was found
    if (found) {
        remove("C:\\TURBOC3\\BIN\\MTS\\movie.txt");
        rename("C:\\TURBOC3\\BIN\\MTS\\temp.txt", "C:\\TURBOC3\\BIN\\MTS\\movie.txt");
    } else {
        remove("C:\\TURBOC3\\BIN\\MTS\\temp.txt");
        printf("\n\t\t Movie not found!\n");
    }

    printf("\n\t\t Press any key to continue...");
    getch();
    AdminMenu();
}
void EditMovieDetails() {
    FILE *file_ptr;
    char movieTitleSearch[size];
    int found = 0;
    struct MTS original_movie;  
    struct MTS edited_movie;
    char line[200];
    char temp_buffer[size];
    int temp_num;
    
    do {
        clrscr();
        printf("\n\n\n\n\n\t\t Enter the title of the movie to edit: ");
        fflush(stdin);
        gets(movieTitleSearch);
        
        if (strlen(movieTitleSearch) == 0) {
            printf("\t\t Title cannot be empty! Press any key to try again...\n");
            getch();
            continue;
        }

        // Open the original file for reading
        file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\movie.txt", "r");
        if (file_ptr == NULL) {
            printf("\n\t\t File MOVIE.txt not Found\n");
            getch();
            AdminMenu();
            return;
        }

        // Create a temporary file for writing
        FILE *temp_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\temp.txt", "w");
        if (temp_ptr == NULL) {
            printf("\n\t\t Error creating temporary file!\n");
            fclose(file_ptr);
            getch();
            AdminMenu();
            return;
        }

        // Search for the movie and copy other movies to temp file
        while (fgets(line, sizeof(line), file_ptr)) {
            if (strncmp(line, "Title: ", 7) == 0) {
                char current_title[size];
                strcpy(current_title, line + 7);
                current_title[strcspn(current_title, "\n")] = 0;

                if (strcmp(current_title, movieTitleSearch) == 0) {
                    found = 1;
                    strcpy(original_movie.title, current_title);
                    
                    // Read movie details
                    fgets(line, sizeof(line), file_ptr);
                    sscanf(line, "Rating: %[^\n]", original_movie.ratings);
                    
                    fgets(line, sizeof(line), file_ptr);
                    sscanf(line, "Genre: %[^\n]", original_movie.genre);
                    
                    fgets(line, sizeof(line), file_ptr);
                    sscanf(line, "Director: %[^\n]", original_movie.director);
                    
                    fgets(line, sizeof(line), file_ptr);
                    sscanf(line, "Cinema: %d", &original_movie.cinemanumber);
                    
                    fgets(line, sizeof(line), file_ptr);
                    sscanf(line, "Length: %[^\n]", original_movie.duration);
                    
                    fgets(line, sizeof(line), file_ptr);
                    sscanf(line, "Star Rating: %d", &original_movie.rating);
                    
                    fgets(line, sizeof(line), file_ptr);
                    sscanf(line, "Show Time: %[^\n]", original_movie.showtime);
                    
                    fgets(line, sizeof(line), file_ptr);
                    sscanf(line, "Price: %d", &original_movie.price);
                    
                    fgets(line, sizeof(line), file_ptr); // Skip blank line
                    
                    // Get edited details
                    edited_movie = original_movie; // Start with original values
                    
                    while(1) {
                        clrscr();
                        printf("\n\n\t\t+----------------------------------------------+\n");
                        printf("\t\t|               Edit Movie Details             |\n");
                        printf("\t\t+----------------------------------------------+\n");
                        printf("\n\t\t Movie found: %s\n", original_movie.title);

                        // Get new title
                        printf("\n\n\t\t New Movie Title (current: %s): ", original_movie.title);
                        printf("\n\t\t Press Enter to keep current title or input new one: ");
                        fflush(stdin);
                        gets(temp_buffer);
                        if (strlen(temp_buffer) > 0) {
                            strcpy(edited_movie.title, temp_buffer);
                        }

                        // Get new rating
                        printf("\n\t\t New Rating (G/PG/SPG) (current: %s): ", original_movie.ratings);
                        printf("\n\t\t Press Enter to keep current rating or input new one: ");
                        fflush(stdin);
                        gets(temp_buffer);
                        if (strlen(temp_buffer) > 0) {
                            strupr(temp_buffer);
                            if (strcmp(temp_buffer, "G") == 0 || strcmp(temp_buffer, "PG") == 0 || strcmp(temp_buffer, "SPG") == 0) {
                                strcpy(edited_movie.ratings, temp_buffer);
                            }
                        }

                        // Get new genre
                        printf("\n\t\t New Genre (current: %s): ", original_movie.genre);
                        printf("\n\t\t Press Enter to keep current genre or input new one: ");
                        fflush(stdin);
                        gets(temp_buffer);
                        if (strlen(temp_buffer) > 0) {
                            strcpy(edited_movie.genre, temp_buffer);
                        }

                        // Get new director
                        printf("\n\t\t New Director (current: %s): ", original_movie.director);
                        printf("\n\t\t Press Enter to keep current director or input new one: ");
                        fflush(stdin);
                        gets(temp_buffer);
                        if (strlen(temp_buffer) > 0) {
                            strcpy(edited_movie.director, temp_buffer);
                        }

                        // Get new duration
                        printf("\n\t\t New Length (e.g., 2h 30m) (current: %s): ", original_movie.duration);
                        printf("\n\t\t Press Enter to keep current length or input new one: ");
                        fflush(stdin);
                        gets(temp_buffer);
                        if (strlen(temp_buffer) > 0) {
                            int hours, minutes;
                            if (sscanf(temp_buffer, "%dh %dm", &hours, &minutes) == 2 && 
                                hours >= 0 && hours <= 5 && minutes >= 0 && minutes <= 59) {
                                sprintf(edited_movie.duration, "%dh %dm", hours, minutes);
                            }
                        }

                        // Get new rating
                        printf("\n\t\t New Star Rating (1-5) (current: %d): ", original_movie.rating);
                        printf("\n\t\t Press Enter to keep current rating or input new one: ");
                        fflush(stdin);
                        gets(temp_buffer);
                        if (strlen(temp_buffer) > 0) {
                            temp_num = atoi(temp_buffer);
                            if (temp_num >= 1 && temp_num <= 5) {
                                edited_movie.rating = temp_num;
                            }
                        }

                        // Get new showtime
                        printf("\n\t\t New Show Time (e.g., 10:00 AM) (current: %s): ", original_movie.showtime);
                        printf("\n\t\t Press Enter to keep current show time or input new one: ");
                        fflush(stdin);
                        gets(temp_buffer);
                        if (strlen(temp_buffer) > 0) {
                            int hour, minute;
                            char meridiem[3];
                            if (sscanf(temp_buffer, "%d:%d %2s", &hour, &minute, meridiem) == 3 &&
                                hour >= 1 && hour <= 12 && minute >= 0 && minute <= 59 &&
                                (strcmp(strupr(meridiem), "AM") == 0 || strcmp(meridiem, "PM") == 0)) {
                                strcpy(edited_movie.showtime, temp_buffer);
                            }
                        }

                        // Get new price
                        printf("\n\t\t New Price (100-1000) (current: %d): ", original_movie.price);
                        printf("\n\t\t Press Enter to keep current price or input new one: ");
                        fflush(stdin);
                        gets(temp_buffer);
                        if (strlen(temp_buffer) > 0) {
                            temp_num = atoi(temp_buffer);
                            if (temp_num >= 100 && temp_num <= 1000) {
                                edited_movie.price = temp_num;
                            }
                        }

                        printf("\n\t\t Are all details correct? (Y/N): ");
                        char confirm;
                        scanf(" %c", &confirm);
                        fflush(stdin);

                        if (confirm == 'Y' || confirm == 'y') {
                            // Write edited movie to temp file
                            fprintf(temp_ptr, "Title: %s\n", edited_movie.title);
                            fprintf(temp_ptr, "Rating: %s\n", edited_movie.ratings);
                            fprintf(temp_ptr, "Genre: %s\n", edited_movie.genre);
                            fprintf(temp_ptr, "Director: %s\n", edited_movie.director);
                            fprintf(temp_ptr, "Cinema: %d\n", edited_movie.cinemanumber);
                            fprintf(temp_ptr, "Length: %s\n", edited_movie.duration);
                            fprintf(temp_ptr, "Star Rating: %d\n", edited_movie.rating);
                            fprintf(temp_ptr, "Show Time: %s\n", edited_movie.showtime);
                            fprintf(temp_ptr, "Price: %d\n\n", edited_movie.price);
                            break;
                        }
                    }
                } else {
                    // Copy current movie to temp file
                    fputs(line, temp_ptr);
                    for (int i = 0; i < 9; i++) {
                        fgets(line, sizeof(line), file_ptr);
                        fputs(line, temp_ptr);
                    }
                }
            }
        }

        fclose(file_ptr);
        fclose(temp_ptr);

        if (!found) {
            remove("C:\\TURBOC3\\BIN\\MTS\\temp.txt");
            printf("\n\t\t Movie not found! Press any key to try again...\n");
            getch();
            continue;
        }

        // Replace original file with temp file
        if (remove("C:\\TURBOC3\\BIN\\MTS\\movie.txt") != 0) {
            printf("\n\t\t Error removing original file!\n");
            getch();
            AdminMenu();
            return;
        }
        if (rename("C:\\TURBOC3\\BIN\\MTS\\temp.txt", "C:\\TURBOC3\\BIN\\MTS\\movie.txt") != 0) {
            printf("\n\t\t Error updating movie file!\n");
            getch();
            AdminMenu();
            return;
        }

        printf("\n\t\t Movie details updated successfully!\n");
        break;
    } while (1);

    printf("\n\t\t Press any key to continue...\n");
    getch();
    AdminMenu();
}
void AddMovie() {
    FILE *file_ptr;
    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\movie.txt", "a");

    if (file_ptr == NULL) {
        printf("\n\t\tFile not Found!\n");
        getch();
        AdminMenu();
        return;
    }

    int n = 0;
    char q;

    do {
        clrscr();
        printf("\n\n\t\t+----------------------------------------------+\n");
        printf("\t\t|               Add New Movie                  |\n");
        printf("\t\t+----------------------------------------------+\n");
        printf("\n\t\t Movie No. %d\n", n + 1);

        do {
            printf("\n\t\t Movie Title: ");
            fflush(stdin);
            gets(movies[n].title);
            if (strlen(movies[n].title) == 0) {
                printf("\t\t Title cannot be empty! Press any key to try again...\n");
                getch();
                clrscr();
                printf("\n\n\t\t+----------------------------------------------+\n");
                printf("\t\t|               Add New Movie                  |\n");
                printf("\t\t+----------------------------------------------+\n");
                printf("\n\t\t Movie No. %d\n", n + 1);
            }
        } while (strlen(movies[n].title) == 0);

        do {
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|               Add New Movie                  |\n");
            printf("\t\t+----------------------------------------------+\n");
            printf("\n\t\t Movie No. %d\n", n + 1);
            printf("\n\t\t Title: %s\n", movies[n].title);
            printf("\t\t Rating (G/PG/SPG): ");
            fflush(stdin);
            gets(movies[n].ratings);
            strupr(movies[n].ratings);  // Convert to uppercase
            if (strcmp(movies[n].ratings, "G") != 0 && 
                strcmp(movies[n].ratings, "PG") != 0 && 
                strcmp(movies[n].ratings, "SPG") != 0) {
                printf("\t\t Invalid rating! Must be G, PG, or SPG. Press any key...\n");
                getch();
            }
        } while (strcmp(movies[n].ratings, "G") != 0 && 
                strcmp(movies[n].ratings, "PG") != 0 && 
                strcmp(movies[n].ratings, "SPG") != 0);

        do {
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|               Add New Movie                  |\n");
            printf("\t\t+----------------------------------------------+\n");
            printf("\n\t\t Movie No. %d\n", n + 1);
            printf("\n\t\t Title: %s\n", movies[n].title);
            printf("\t\t Rating: %s\n", movies[n].ratings);
            printf("\t\t Star Rating (1-5): ");
            fflush(stdin);
            if (scanf("%d", &movies[n].rating) != 1) {
                movies[n].rating = 0;  // Invalid input
                fflush(stdin);
            }
            if (movies[n].rating < 1 || movies[n].rating > 5) {
                printf("\t\t Invalid rating! Must be between 1 and 5. Press any key...\n");
                getch();
            }
        } while (movies[n].rating < 1 || movies[n].rating > 5);

        do {
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|               Add New Movie                  |\n");
            printf("\t\t+----------------------------------------------+\n");
            printf("\n\t\t Movie No. %d\n", n + 1);
            printf("\n\t\t Title: %s\n", movies[n].title);
            printf("\t\t Rating: %s\n", movies[n].ratings);
            printf("\t\t Star Rating: %d\n", movies[n].rating);
            printf("\t\t Genre: ");
            fflush(stdin);
            gets(movies[n].genre);
            if (strlen(movies[n].genre) == 0) {
                printf("\t\t Genre cannot be empty! Press any key to try again...\n");
                getch();
            }
        } while (strlen(movies[n].genre) == 0);

        do {
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|               Add New Movie                  |\n");
            printf("\t\t+----------------------------------------------+\n");
            printf("\n\t\t Movie No. %d\n", n + 1);
            printf("\n\t\t Title: %s\n", movies[n].title);
            printf("\t\t Rating: %s\n", movies[n].ratings);
            printf("\t\t Star Rating: %d\n", movies[n].rating);
            printf("\t\t Genre: %s\n", movies[n].genre);
            printf("\t\t Director: ");
            fflush(stdin);
            gets(movies[n].director);
            if (strlen(movies[n].director) == 0) {
                printf("\t\t Director name cannot be empty! Press any key to try again...\n");
                getch();
            }
        } while (strlen(movies[n].director) == 0);

        do {
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|               Add New Movie                  |\n");
            printf("\t\t+----------------------------------------------+\n");
            printf("\n\t\t Movie No. %d\n", n + 1);
            printf("\n\t\t Title: %s\n", movies[n].title);
            printf("\t\t Rating: %s\n", movies[n].ratings);
            printf("\t\t Star Rating: %d\n", movies[n].rating);
            printf("\t\t Genre: %s\n", movies[n].genre);
            printf("\t\t Director: %s\n", movies[n].director);
            printf("\t\t Length (e.g., 2h 30m): ");
            fflush(stdin);
            gets(movies[n].duration);
            
            int hours, minutes;
            int result = sscanf(movies[n].duration, "%dh %dm", &hours, &minutes);
            if (result != 2 || hours < 0 || hours > 5 || minutes < 0 || minutes > 59) {
                printf("\t\t Invalid format! Use format: #h #m (e.g., 2h 30m)\n");
                printf("\t\t Hours must be 0-5, minutes must be 0-59\n");
                printf("\t\t Press any key to try again...\n");
                getch();
                continue;
            }
            sprintf(movies[n].duration, "%dh %dm", hours, minutes);
            break;
        } while (1);

        do {
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|               Add New Movie                  |\n");
            printf("\t\t+----------------------------------------------+\n");
            printf("\n\t\t Movie No. %d\n", n + 1);
            printf("\n\t\t Title: %s\n", movies[n].title);
            printf("\t\t Rating: %s\n", movies[n].ratings);
            printf("\t\t Star Rating: %d\n", movies[n].rating);
            printf("\t\t Genre: %s\n", movies[n].genre);
            printf("\t\t Director: %s\n", movies[n].director);
            printf("\t\t Length: %s\n", movies[n].duration);
            printf("\t\t Cinema: 1\n");
            movies[n].cinemanumber = 1;
            break;
        } while (1);

        do {
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|               Add New Movie                  |\n");
            printf("\t\t+----------------------------------------------+\n");
            printf("\n\t\t Movie No. %d\n", n + 1);
            printf("\n\t\t Title: %s\n", movies[n].title);
            printf("\t\t Rating: %s\n", movies[n].ratings);
            printf("\t\t Star Rating: %d\n", movies[n].rating);
            printf("\t\t Genre: %s\n", movies[n].genre);
            printf("\t\t Director: %s\n", movies[n].director);
            printf("\t\t Length: %s\n", movies[n].duration);
            printf("\t\t Cinema: %d\n", movies[n].cinemanumber);
            printf("\t\t Show Time (e.g., 10:00 AM): ");
            fflush(stdin);
            gets(movies[n].showtime);
            
            int hour, minute;
            char meridiem[3];
            if (sscanf(movies[n].showtime, "%d:%d %2s", &hour, &minute, meridiem) != 3 ||
                hour < 1 || hour > 12 || minute < 0 || minute > 59 ||
                (strcmp(strupr(meridiem), "AM") != 0 && strcmp(meridiem, "PM") != 0)) {
                printf("\t\t Invalid time format! Use 12-hour format (HH:MM AM/PM)\n");
                printf("\t\t Press any key to try again...\n");
                getch();
            }
        } while (strlen(movies[n].showtime) < 7 || 
                !strchr(movies[n].showtime, ':') || 
                (!strstr(strupr(movies[n].showtime), "AM") && !strstr(strupr(movies[n].showtime), "PM")));

        do {
            clrscr();
            printf("\n\n\t\t+----------------------------------------------+\n");
            printf("\t\t|               Add New Movie                  |\n");
            printf("\t\t+----------------------------------------------+\n");
            printf("\n\t\t Movie No. %d\n", n + 1);
            printf("\n\t\t Title: %s\n", movies[n].title);
            printf("\t\t Rating: %s\n", movies[n].ratings);
            printf("\t\t Star Rating: %d\n", movies[n].rating);
            printf("\t\t Genre: %s\n", movies[n].genre);
            printf("\t\t Director: %s\n", movies[n].director);
            printf("\t\t Length: %s\n", movies[n].duration);
            printf("\t\t Cinema: %d\n", movies[n].cinemanumber);
            printf("\t\t Show Time: %s\n", movies[n].showtime);
            printf("\t\t Price (100-1000): ");
            fflush(stdin);
            if (scanf("%d", &movies[n].price) != 1) {
                movies[n].price = 0;  // Invalid input
                fflush(stdin);
            }
            if (movies[n].price < 100 || movies[n].price > 1000) {
                printf("\t\t Invalid price! Must be between 100 and 1000. Press any key...\n");
                getch();
            }
        } while (movies[n].price < 100 || movies[n].price > 1000);

        fprintf(file_ptr, "Title: %s\n", movies[n].title);
        fprintf(file_ptr, "Rating: %s\n", movies[n].ratings);
        fprintf(file_ptr, "Genre: %s\n", movies[n].genre);
        fprintf(file_ptr, "Director: %s\n", movies[n].director);
        fprintf(file_ptr, "Cinema: %d\n", movies[n].cinemanumber);
        fprintf(file_ptr, "Length: %s\n", movies[n].duration);
        fprintf(file_ptr, "Star Rating: %d\n", movies[n].rating);
        fprintf(file_ptr, "Show Time: %s\n", movies[n].showtime);
        fprintf(file_ptr, "Price: %d\n\n", movies[n].price);

        n++;

        if (n >= size) {
            printf("\n\t\t Maximum number of movies reached. Cannot add more.\n");
            break;
        }

        printf("\n\t\t Add another movie? (Y/N): ");
        fflush(stdin);
        scanf(" %c", &q);

    } while (q == 'y' || q == 'Y');

    clrscr();
    printf("\n\n\t\t Movies added successfully!\n");
    fclose(file_ptr);

    printf("\n\t\t Press any key to continue...\n");
    getch();
    AdminMenu();
}
void Menu() {
    int choice;
    clrscr();
    printf("\n\n\n\n\t\t+-------------------------------------------------+\n");
    printf("\t\t|   M O V I E   T I C K E T I N G   S Y S T E M   |\n");
    printf("\t\t+-------------------------------------------------+\n\n");
    printf("\t\t 1. Sign Up as User\n");
    printf("\t\t 2. Log In\n");
    printf("\t\t 3. Log In as Admin\n");
    printf("\t\t 4. Exit\n\n");
    printf("\t\t Enter your choice: ");
    scanf("%d", &choice);
    fflush(stdin);

    switch (choice) {
        case 1:
            SignUp(); break;
        case 2:
	    LogInUser(); break;
        case 3:
	    LogInAdmin(); break;
        case 4: exit(0);
        default: Menu();
    }
}
void SignUp() {
    struct UserInfo user;
    FILE *file_ptr;
    int i = 0;
    char ch;

    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\user.txt", "a");
    if (file_ptr == NULL) {
	printf("File not found.");
	getch();
	exit(1);
    }

    clrscr();
    printf("\n\n\n\t\t+---------------------------------------------+\n");
    printf("\t\t|               S I G N   U P                 |\n");
    printf("\t\t+---------------------------------------------+\n\n");

 repeat:
    
   while (1) {
    printf("\t\tEnter Full Name: ");
    fgets(user.fullname, sizeof(user.fullname), stdin);
    user.fullname[strcspn(user.fullname, "\n")] = '\0';

    int valid = 1;
    if (strlen(user.fullname) == 0) {
	valid = 0;
    } else {
	for (int j = 0; user.fullname[j] != '\0'; j++) {
	    if (!isalpha(user.fullname[j]) && user.fullname[j] != ' ') {
		valid = 0;
		break;
	    }
	}
    }
    if (!valid) {
	printf("\t\tInvalid Input!\n\n");
    } else {
	break;
    }
}

    
    char input[10];
    printf("\t\tDate of Birth\n");

 while (1) {
    printf("\t\tDay (dd): ");
    gets(input);
    if (!isValidNumber(input)) {
	printf("\t\tInvalid day input!\n\n");
    } else {
	user.day = atoi(input);
	if (user.day < 1 || user.day > 31) {
	    printf("\t\tDay must be between 1 and 31!\n\n");
	} else {
	    break;
	}
    }
}

 while (1) {
    printf("\t\tMonth (mm): ");
    gets(input);
    if (!isValidNumber(input)) {
	printf("\t\tInvalid month input!\n\n");
    } else {
	user.month = atoi(input);
	if (user.month < 1 || user.month > 12) {
	   printf("\t\tMonth must be between 1 and 12!\n\n");
	} else {
	    break;
	}
    }
}

 while (1) {
    printf("\t\tYear (yyyy): ");
    gets(input);
    if (!isValidNumber(input)) {
	printf("\t\tInvalid year input!\n\n");
    } else {
	user.year = atoi(input);
	if (user.year < 1600 ||user.year > 2007) {
	    printf("\t\tSorry! Invalid year must be between 1600 and 2007\n\n");
	} else {
	    break;
	}
    }
}

 while (1) {
    printf("\t\tEnter Username: ");
    gets(user.username);
    int valid = 1;
    for (int j = 0; user.username[j] != '\0'; j++) {
	if (!isalnum(user.username[j]) && user.username[j] != '_') {
	    valid = 0;
	    break;
	}
    }
    if (!valid || strlen(user.username) == 0) {
	printf("\t\tInvalid Username! Only letters, numbers, and _ allowed.\n\n");
    } else {
	break;
    }
}

 while(1) {
    printf("\t\tEnter Email: ");
    gets(user.email);
    strcpy(user.email, user.email);
    char *at = strchr(user.email, '@');
    char *dot = strrchr(user.email, '.');
    if (!at || !dot || at > dot) {
	printf("\t\tInvalid Email format!\n\n");
    } else {
	break;
    }
}

    // Password
 while (1) {
    i = 0;
    printf("\t\tEnter Password: ");
    while (1) {
	ch = getch();
	if (ch == 13) {
	    user.password[i] = '\0';
	    break;
	} else if (ch == 8 && i > 0) {
	    i--;
	    printf("\b \b");
	} else if (i < 49) {
	    user.password[i++] = ch;
	    printf("*");
	}
    }

    if (strlen(user.password) < 6) {
	printf("\t\tPassword must be at least 6 characters!\n\n");
    } else {
	break;
    }
}

    // Confirm password
 while (1) {
    i = 0;
    printf("\n\t\tConfirm Password: ");
    while (1) {
	ch = getch();
	if (ch == 13) {
	    user.password2[i] = '\0';
	    break;
	} else if (ch == 8 && i > 0) {
	    i--;
	    printf("\b \b");
	} else if (i < 49) {
	    user.password2[i++] = ch;
	    printf("*");
	}
    }

    if (strcmp(user.password, user.password2) != 0) {
	printf("\n\n\t\tPasswords do not match!\n");
    } else {
	break;
    }
}

    fprintf(file_ptr, "Name: %s\n", user.fullname);
    fprintf(file_ptr, "DOB: %d/%d/%d\n", user.day, user.month, user.year);
    fprintf(file_ptr, "Username: %s\n", user.username);
    fprintf(file_ptr, "Email: %s\n", user.email);
    fprintf(file_ptr, "Password: %s\n", user.password);
    fprintf(file_ptr, "------------------------\n");
    fclose(file_ptr);

    printf("\n\n\t\tAccount created successfully!");
    printf("\n\t\tPress any key to return to menu...");
    getch();
    Menu();
}
void LogInUser() {
    FILE *file_ptr, *file_ptr2;
    char input_email[size];
    char input_password[size];
    char line[200];
    char file_email[size], file_password[size];
    int found = 0, i = 0;
    char ch;

    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\user.txt", "r");
    file_ptr2 = fopen("C:\TURBOC3\BIN\\MTS\\ticket.txt", "a");
    if (file_ptr == NULL) {
        printf("File not found.");
        getch();
        Menu();
        return;
    }

    // Input email
    do {
	clrscr();
        printf("\n\n\n\n\t\t+-------------------------------------------------+\n");
        printf("\t\t|                  L O G   I N                    |\n");
        printf("\t\t+-------------------------------------------------+\n\n");

        printf("\t\tEnter Email: ");
        fgets(input_email, sizeof(input_email), stdin);
        input_email[strcspn(input_email, "\n")] = '\0';

        if (strlen(input_email) == 0) {
            printf("\n\t\tEmail cannot be empty. Try again.\n");
            getch();
        }
    } while (strlen(input_email) == 0);

    // Input password
    printf("\t\tEnter Password: ");
    i = 0;
    while (1) {
        ch = getch();
        if (ch == 13) {
            input_password[i] = '\0';
            break;
        } else if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (ch == 0) {
            getch();
        } else {
            input_password[i++] = ch;
            printf("*");
        }
    }

    // Search file
    while (fgets(line, sizeof(line), file_ptr)) {
        if (strncmp(line, "Username:", 9) == 0) {
            strcpy(user.username, line + 10);
            user.username[strcspn(user.username, "\n")] = '\0';
        }
        else if (strncmp(line, "Email:", 6) == 0) {
            strcpy(file_email, line + 7);
            file_email[strcspn(file_email, "\n")] = '\0';
        }
        else if (strncmp(line, "Password:", 9) == 0) {
            strcpy(file_password, line + 10);
            file_password[strcspn(file_password, "\n")] = '\0';

            if (strcmp(input_email, file_email) == 0 && strcmp(input_password, file_password) == 0) {
                found = 1;
                strcpy(user.email, file_email);
                break;
            }
        }
    }
    fclose(file_ptr);
    fclose(file_ptr2);

    // Result
    if (found) {
        do {
            clrscr();
            printf("\n\n\n\n\t\tHello %s!\n", user.username);
            printf("\t\tPress 1 for Menu\n");
            printf("\t\tPress 2 for Exit\n");
            printf("\t\tChoice: ");
            scanf("%d", &ch);
            fflush(stdin);
            
            switch (ch) {
                case 1:
                    UserMenu();
                    return;
                case 2:
                    Menu();
                    return;
                default:
                    printf("\n\t\tInvalid choice! Press any key to try again...");
                    getch();
            }
        } while (1);
    } else {
        printf("\n\t\tInvalid Email or Password!\n");
        printf("\n\t\tPress 1 to try again");
        printf("\n\t\tPress 2 to return to Menu");
        printf("\n\t\tChoice: ");
        char retry;
        scanf(" %c", &retry);
        fflush(stdin);
        
        switch(retry) {
            case '1':
                LogInUser();
                break;
            case '2':
                Menu();
                break;
            default:
                Menu();
                break;
        }
    }
}
void LogInAdmin() {
    clrscr();
    FILE *file_ptr;
    int i = 0;
    char ch;

    char stored_email[size];
    char stored_password[size];
    char email_input[size];
    char password_input[size];

    file_ptr = fopen("C:\\TURBOC3\\BIN\\MTS\\admin.txt", "r");
    if (file_ptr == NULL) {
        printf("\nAdmin information file not found.\n");
        getch();
        Menu();
        return;
    }

    // Read the email
    if (fgets(stored_email, sizeof(stored_email), file_ptr) == NULL) {
        printf("\nError reading email from file.\n");
        fclose(file_ptr);
        getch();
        Menu();
        return;
    }
    stored_email[strcspn(stored_email, "\n")] = '\0';

    // Read the password
    if (fgets(stored_password, sizeof(stored_password), file_ptr) == NULL) {
	printf("\nError reading password from file.\n");
	fclose(file_ptr);
        getch();
        Menu();
        return;
    }
    stored_password[strcspn(stored_password, "\n")] = '\0';

    fclose(file_ptr);

    do {
        clrscr();
        printf("\n\n\n\n\t\t+-------------------------------------------------+\n");
        printf("\t\t|                  L O G   I N                    |\n");
        printf("\t\t+-------------------------------------------------+\n\n");

        printf("\t\t Enter Email: ");
        fgets(email_input, size, stdin);
        email_input[strcspn(email_input, "\n")] = '\0';
        fflush(stdin);
        if (email_input[0] == '\0') {
            printf("\n\t\t Email cannot be empty. Try again.\n");
            getch();
            continue;
        }

        printf("\t\t Enter your Password: ");
        i = 0;
        while (1) {
            ch = getch();
            if (ch == 13) {
                password_input[i] = '\0';
                break;
            } else if (ch == 8) {
                if (i > 0) {
                    i--;
                    printf("\b \b");
                }
            } else if (ch == 0) {
                getch();
            } else {
                password_input[i++] = ch;
                printf("*");
            }
        }
        printf("\n\n");  // Replace single newline with double newline for better spacing

        if (strcmp(stored_email, email_input) == 0 && strcmp(stored_password, password_input) == 0) {
            do {
                clrscr();
                printf("\n\n\n\n\t\t Hello Admin!\n");
                printf("\n\t\t Press 1 for Menu\n\t\t Press 2 for Exit\n\t\t Choice: ");
                scanf("%d", &ch);
                fflush(stdin);
                
                switch (ch) {
                    case 1:
                        AdminMenu();
                        return;
                    case 2:
                        Menu();
                        return;
                    default:
                        printf("\n\t\t Invalid choice! Press any key to try again...");
                        getch();
                }
            } while (1);
        } else {
            printf("\n\t\t Invalid Email or Password!\n");
            printf("\n\t\t Press 1 to try again");
            printf("\n\t\t Press 2 to return to Menu");
            printf("\n\t\t Choice: ");
            char retry;
            scanf(" %c", &retry);
            fflush(stdin);
            
            switch(retry) {
                case '1':
                    LogInAdmin();
                    break;
                case '2':
                    Menu();
                    break;
                default:
                    Menu();
                    break;
            }
        }

    } while (1);
}

void main() {
    clrscr();
    Menu();
    getch();
}
