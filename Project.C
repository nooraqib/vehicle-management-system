#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <graphics.h>

struct Vehicle
{
	char cnic[15];
	char vno[15];
	char type[10];
	int persons;
	char slot[3];
	char entry[20];
	char exit[20];
	float charges;
	int status;
};

char slots[6][5] = {"A1", "A2", "A3", "A4", "A5", "A6"};
int slotStatus[6] = {0, 0, 0, 0, 0, 0};
int total, cars, bikes, trucks;

void showDashboard();
void viewAllVehicle();
void addVehicle();
void viewVehicle(struct Vehicle v, int showMenu);
void getDateTime(char *t);
void searchVehicle();
void exitVehicle();
void toLower(char *s);
void getVehicleStats(int *total, int *cars, int *bikes, int *trucks, int slotStatus[]);

int main()
{
	int ch;

	getVehicleStats(&total, &cars, &bikes, &trucks, slotStatus);
	while (1)
	{
		clrscr();

		printf("--------------------------------\n");
		printf("Vehicle Parking Management System\n");
		printf("--------------------------------\n");

		printf("1. Dashboard\n");
		printf("2. Add Vehicle\n");
		printf("3. Search Vehicle\n");
		printf("4. View all Vehicle\n");
		printf("5. Exit Vehicle\n");
		printf("6. Exit Program\n");
		printf("Enter Choice: ");
		scanf("%d", &ch);

		switch (ch)
		{
		case 1:
			showDashboard();
			getch();
			break;
		case 2:
			addVehicle();
			break;
		case 3:
			searchVehicle();
			break;
		case 4:
			viewAllVehicle();
			break;
		case 5:
			exitVehicle();
			break;
		case 6:
			printf("Exiting program...\n");
			return 0;
		default:
			printf("Invalid choice!\n");
			getch();
			break;
		}
	}
}

void showDashboardGraph(int total, int bikes, int cars, int trucks, int slotStatus[])
{
	int gd = DETECT, gm;
	int x = 50;
	int baseY = 330;
	int i;
	char slotName[10];
	char totalStr[50];
	char countStr[10];

	initgraph(&gd, &gm, "C:\\TURBOC3\\BGI");

	settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
	outtextxy(180, 20, "VEHICLE PARKING DASHBOARD");

	sprintf(totalStr, "Total Vehicles: %d", total);
	outtextxy(30, 60, totalStr);

	outtextxy(30, 100, "Vehicle Count Chart:");

	setfillstyle(SOLID_FILL, BLUE);
	bar(100, baseY, 150, baseY - bikes * 25);

	outtextxy(110, baseY + 10, "Bike");

	sprintf(countStr, "%d", bikes);
	outtextxy(115, baseY - bikes * 25 - 20, countStr);

	setfillstyle(SOLID_FILL, GREEN);
	bar(200, baseY, 250, baseY - cars * 25);

	outtextxy(210, baseY + 10, "Car");

	sprintf(countStr, "%d", cars);
	outtextxy(215, baseY - cars * 25 - 20, countStr);

	setfillstyle(SOLID_FILL, RED);
	bar(300, baseY, 350, baseY - trucks * 25);

	outtextxy(305, baseY + 10, "Truck");

	sprintf(countStr, "%d", trucks);
	outtextxy(315, baseY - trucks * 25 - 20, countStr);

	outtextxy(30, 380, "Parking Slots Status:");

	for (i = 0; i < 6; i++)
	{
		if (slotStatus[i] == 1)
			setfillstyle(SOLID_FILL, RED);
		else
			setfillstyle(SOLID_FILL, GREEN);

		bar(x, 430, x + 40, 470);
		outtextxy(x + 8, 405, slots[i]);

		x += 70;
	}

	getch();
	closegraph();
}

void showDashboard()
{

	getVehicleStats(&total, &cars, &bikes, &trucks, slotStatus);

	showDashboardGraph(total, bikes, cars, trucks, slotStatus);
}

void viewAllVehicle()
{
	FILE *fp;
	struct Vehicle v;

	clrscr();
	fp = fopen("vehicle.txt", "r");
	if (fp == NULL)
	{
		printf("No vehicles found!\n");
		getch();
		return;
	}

	printf("Current Parked Vehicles in Parking:\n");
	printf("----------------------------------------------------------\n");
	printf("Slot  VehicleNo   Type   Persons   CNIC         Entry Time\n");
	printf("----------------------------------------------------------\n");

	while (fscanf(fp, "%s %s %s %d %s %s %f %d",
				  v.slot, v.vno, v.type, &v.persons,
				  v.cnic, v.entry, &v.charges, &v.status) != EOF)
	{
		if (v.status == 1)

			printf("%-4s %-9s %-4s %-7d %-13s %-10s\n",
				   v.slot, v.vno, v.type, v.persons,
				   v.cnic, v.entry);
	}

	fclose(fp);
	getch();
}

void addVehicle()
{
	struct Vehicle v, parked;
	FILE *fp;
	int i, slotFound = -1, vehicleExists = 0;
	char choiceChar;

	clrscr();
	printf("----------- Add Vehicle -----------\n\n");

	for (i = 0; i < 6; i++)
	{
		if (slotStatus[i] == 0)
		{
			slotFound = i;
			break;
		}
	}

	if (slotFound == -1)
	{
		printf("Parking Full!");
		getch();
		return;
	}

	printf("Enter driver CNIC: ");
	scanf("%s", v.cnic);

	while (1)
	{
		printf("Enter Vehicle No: ");
		scanf("%s", v.vno);

		fp = fopen("vehicle.txt", "r");
		vehicleExists = 0;

		if (fp != NULL)
		{
			while (fscanf(fp, "%s %s %s %d %s %s %f %d",
						  parked.slot, parked.vno, parked.type, &parked.persons,
						  parked.cnic, parked.entry, &parked.charges, &parked.status) != EOF)
			{
				if (strcmp(v.vno, parked.vno) == 0 && parked.status == 1)
				{
					vehicleExists = 1;
					break;
				}
			}
			fclose(fp);
		}

		if (vehicleExists)
		{
			printf("\nVehicle %s is already parked!\n", parked.vno);
			printf("Do you want to add another vehicle? (y/n): ");
			scanf(" %c", &choiceChar);
			if (choiceChar == 'y' || choiceChar == 'Y')
			{
				addVehicle();
				return;
			}
			else
			{
				showDashboard();
				return;
			}
		}
		else
			break;
	}

	while (1)
	{
		printf("Enter vehicle type (bike/car/truck): ");
		scanf("%s", v.type);
		toLower(v.type);

		if (strcmp(v.type, "bike") == 0 ||
			strcmp(v.type, "car") == 0 ||
			strcmp(v.type, "truck") == 0)
			break;

		printf("Invalid type! Please enter bike/car/truck.\n");
	}

	while (1)
	{
		printf("Enter persons in vehicle: ");
		scanf("%d", &v.persons);

		if (strcmp(v.type, "bike") == 0 && v.persons <= 5)
			break;
		if (strcmp(v.type, "car") == 0 && v.persons <= 15)
			break;
		if (strcmp(v.type, "truck") == 0 && v.persons <= 30)
			break;

		printf("Person limit exceeded for %s!\n", v.type);
	}

	strcpy(v.slot, slots[slotFound]);
	slotStatus[slotFound] = 1;

	getDateTime(v.entry);
	v.charges = 0;
	v.status = 1;

	fp = fopen("vehicle.txt", "a+");
	fprintf(fp, "%s %s %s %d %s %s %.2f %d\n",
			v.slot, v.vno, v.type, v.persons,
			v.cnic, v.entry, v.charges, v.status);
	fclose(fp);

	viewVehicle(v, 1);
}

void viewVehicle(struct Vehicle v, int showMenu)
{
	int choice;
	clrscr();
	printf("============================================\n");
	printf("        VEHICLE PARKING CONFIRMATION        \n");
	printf("============================================\n");
	printf("  Driver CNIC        : %s\n", v.cnic);
	printf("  Vehicle Number     : %s\n", v.vno);
	printf("  Vehicle Type       : %s\n", v.type);
	printf("  Persons Count      : %d\n", v.persons);
	printf("  Assigned Slot      : %s\n", v.slot);
	printf("  Entry Date & Time  : %s\n", v.entry);
	printf("============================================\n");

	if (showMenu == 1)
	{
		printf("     Vehicle Parked Successfully\n");
		printf("--------------------------------------------\n\n");
		printf(" What do you want to do next?\n");
		printf("  1. Add another vehicle\n");
		printf("  2. Go to Dashboard\n");
		printf("--------------------------------------------\n");
		printf(" Enter choice: ");
		scanf("%d", &choice);

		if (choice == 1)
			addVehicle();
		else
			showDashboard();
	}
	else
	{
		getch();
	}
}

void searchVehicle()
{
	FILE *fp;
	struct Vehicle v;
	char searchTerm[15];
	int found = 0, choice;

	clrscr();
	printf("----------- Search Vehicle -----------\n\n");

	printf("Enter vehicle number (or CNIC) to search: ");
	scanf("%s", searchTerm);

	fp = fopen("vehicle.txt", "r");
	if (fp == NULL)
	{
		printf("No records found!\n");
		getch();
		return;
	}

	while (fscanf(fp, "%s %s %s %d %s %s %f %d",
				  v.slot, v.vno, v.type, &v.persons,
				  v.cnic, v.entry, &v.charges, &v.status) != EOF)
	{
		if ((strcmp(v.vno, searchTerm) == 0 || strcmp(v.cnic, searchTerm) == 0) && v.status == 1)
		{
			found = 1;
			viewVehicle(v, 0);
			break;
		}
	}

	fclose(fp);

	if (!found)
	{
		printf("\nVehicle not found!\n");
		printf("\n1. Search again\n");
		printf("2. Go to Dashboard\n");
		printf("Enter choice: ");
		scanf("%d", &choice);

		if (choice == 1)
			searchVehicle();
		else
			showDashboard();
	}
}

void exitVehicle()
{
	char vehicleNo[15];
	struct Vehicle v;
	FILE *fp, *tempFp;
	int found = 0;

	clrscr();
	printf("----------- Exit Vehicle -----------\n\n");
	printf("Enter Vehicle Number to Exit: ");
	scanf("%s", vehicleNo);

	fp = fopen("vehicle.txt", "r");
	tempFp = fopen("temp.txt", "w");

	if (!fp || !tempFp)
	{
		printf("Error opening files!\n");
		getch();
		return;
	}

	while (fscanf(fp, "%s %s %s %d %s %s %f %d",
				  v.slot, v.vno, v.type, &v.persons,
				  v.cnic, v.entry, &v.charges, &v.status) != EOF)
	{
		if (strcmp(v.vno, vehicleNo) == 0 && v.status == 1)
		{
			getDateTime(v.exit);

			if (strcmp(v.type, "bike") == 0)
				v.charges = 20;
			else if (strcmp(v.type, "car") == 0)
				v.charges = 40;
			else if (strcmp(v.type, "truck") == 0)
				v.charges = 100;

			printf("\nVehicle %s exited from slot %s.\n", v.vno, v.slot);
			printf("\n--- BILL RECEIPT ---");
			printf("\nVehicle No : %s", v.vno);
			printf("\nSlot       : %s", v.slot);
			printf("\nEntry Time : %s", v.entry);
			printf("\nExit Time  : %s", v.exit);
			printf("\nCharges    : Rs %.2f\n", v.charges);

			found = 1;
			continue;
		}

		fprintf(tempFp, "%s %s %s %d %s %s %.2f %d\n",
				v.slot, v.vno, v.type, v.persons,
				v.cnic, v.entry, v.charges, v.status);
	}

	fclose(fp);
	fclose(tempFp);

	remove("vehicle.txt");
	rename("temp.txt", "vehicle.txt");

	if (!found)
		printf("\nVehicle not found or already exited.\n");

	getch();
}

void getDateTime(char *t)
{
	time_t now;
	struct tm *tm;

	time(&now);
	tm = localtime(&now);

	sprintf(t, "%02d-%02d-%04d/%02d:%02d",
			tm->tm_mday,
			tm->tm_mon + 1,
			tm->tm_year + 1900,
			tm->tm_hour,
			tm->tm_min);
}

void getVehicleStats(int *total, int *cars, int *bikes, int *trucks, int slotStatus[])
{
	FILE *fp = fopen("vehicle.txt", "r");
	struct Vehicle v;
	int i;
	*total = *cars = *bikes = *trucks = 0;
	for (i = 0; i < 6; i++)
		slotStatus[i] = 0;

	if (!fp)
		return;

	while (fscanf(fp, "%s %s %s %d %s %s %f %d",
				  v.slot, v.vno, v.type, &v.persons,
				  v.cnic, v.entry, &v.charges, &v.status) != EOF)
	{
		if (v.status == 1)
		{
			(*total)++;
			if (strcmp(v.type, "car") == 0)
				(*cars)++;
			else if (strcmp(v.type, "bike") == 0)
				(*bikes)++;
			else if (strcmp(v.type, "truck") == 0)
				(*trucks)++;

			for (i = 0; i < 6; i++)
			{
				if (strcmp(v.slot, slots[i]) == 0)
					slotStatus[i] = 1;
			}
		}
	}

	fclose(fp);
}

void toLower(char *s)
{
	int i;
	for (i = 0; s[i]; i++)
	{
		if (s[i] >= 'A' && s[i] <= 'Z')
			s[i] += 32;
	}
}
