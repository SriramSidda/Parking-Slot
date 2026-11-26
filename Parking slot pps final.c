
#include <stdio.h>
#include <string.h>

#define TOTAL_SLOTS 50
#define RATE 20

/*
   PROJECT: PARKING SLOT FINDER
   PURPOSE: To manage parking slots, search vehicles
            and calculate parking charges.
   CONCEPTS: Arrays, Strings, Structures, Functions,
             Loops, Switch and File Handling.
*/

// Structure to store parking details
struct Parking
{
    int slotNo;
    char vehicleNo[20];
    int entryHour;
    int entryMin;
    int occupied;
};

struct Parking slots[TOTAL_SLOTS];

// Function declarations
int convertTime(int hour, int min);
void initializeSlots();
void loadParkingState();
int saveParkingState();
void displayTotalSlots();
void displayAvailableSlots();
void allocateSlot();
void searchVehicle();
void calculateCharges();

// Convert time into minutes
int convertTime(int hour, int min)
{
    return hour * 60 + min;
}

// Initialize all parking slots
void initializeSlots()
{
    int i;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        slots[i].slotNo = i + 1;
        slots[i].occupied = 0;
        strcpy(slots[i].vehicleNo, "");
        slots[i].entryHour = 0;
        slots[i].entryMin = 0;
    }
}

// Load previously saved parking details
void loadParkingState()
{
    FILE *fp;
    int slotNo, occupied, hour, min;
    char vehicleNo[20];

    fp = fopen("parking_state.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo previous parking data found. Starting fresh.\n");
        return;
    }

    while (fscanf(fp, "%d %d %19s %d %d",
                  &slotNo, &occupied, vehicleNo,
                  &hour, &min) == 5)
    {
        if (slotNo >= 1 && slotNo <= TOTAL_SLOTS)
        {
            slots[slotNo - 1].occupied = occupied;
            slots[slotNo - 1].entryHour = hour;
            slots[slotNo - 1].entryMin = min;

            if (occupied == 1)
                strcpy(slots[slotNo - 1].vehicleNo, vehicleNo);
            else
                strcpy(slots[slotNo - 1].vehicleNo, "");
        }
    }

    fclose(fp);

    printf("\nPrevious parking data loaded successfully!\n");
}

// Save current parking details into a file
int saveParkingState()
{
    FILE *fp;
    int i;

    fp = fopen("parking_state.txt", "w");

    if (fp == NULL)
    {
        printf("\nUnable to save parking data!\n");
        return 0;
    }

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 1)
        {
            fprintf(fp, "%d %d %s %d %d\n",
                    slots[i].slotNo,
                    slots[i].occupied,
                    slots[i].vehicleNo,
                    slots[i].entryHour,
                    slots[i].entryMin);
        }
        else
        {
            fprintf(fp, "%d 0 - 0 0\n", slots[i].slotNo);
        }
    }

    fclose(fp);
    return 1;
}

// Display total parking slots
void displayTotalSlots()
{
    printf("\nTotal Parking Slots: %d\n", TOTAL_SLOTS);
}

// Display available parking slots
void displayAvailableSlots()
{
    int count = 0;
    int i;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 0)
            count++;
    }

    printf("\nAvailable Parking Slots: %d\n", count);
}

// Allocate parking slot
void allocateSlot()
{
    char vehicleNo[20];
    int hour, min;
    int i;

    printf("\nEnter Vehicle Number: ");
    scanf("%19s", vehicleNo);

    // Check whether vehicle is already parked
    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 1 &&
            strcmp(slots[i].vehicleNo, vehicleNo) == 0)
        {
            printf("Vehicle is already parked!\n");
            return;
        }
    }

    printf("Enter Entry Time (HH:MM): ");

    if (scanf("%d:%d", &hour, &min) != 2)
    {
        printf("Invalid time format!\n");
        while (getchar() != '\n');
        return;
    }

    if (hour < 0 || hour > 23 || min < 0 || min > 59)
    {
        printf("Invalid time!\n");
        return;
    }

    // Find an available slot
    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 0)
        {
            slots[i].occupied = 1;
            strcpy(slots[i].vehicleNo, vehicleNo);
            slots[i].entryHour = hour;
            slots[i].entryMin = min;

            // Save the updated parking state
            if (saveParkingState() == 0)
            {
                slots[i].occupied = 0;
                strcpy(slots[i].vehicleNo, "");
                slots[i].entryHour = 0;
                slots[i].entryMin = 0;

                printf("Parking allocation could not be saved.\n");
                return;
            }

            printf("\nParking Slot Allocated Successfully!\n");
            printf("Slot Number: %d\n", slots[i].slotNo);

            return;
        }
    }

    printf("\nParking is Full!\n");
}

// Search vehicle details
void searchVehicle()
{
    char vehicleNo[20];
    int i;

    printf("\nEnter Vehicle Number to Search: ");
    scanf("%19s", vehicleNo);

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 1 &&
            strcmp(slots[i].vehicleNo, vehicleNo) == 0)
        {
            printf("\nVehicle Found!\n");
            printf("Vehicle Number: %s\n", slots[i].vehicleNo);
            printf("Slot Number: %d\n", slots[i].slotNo);
            printf("Entry Time: %02d:%02d\n",
                   slots[i].entryHour,
                   slots[i].entryMin);

            return;
        }
    }

    printf("\nVehicle Not Found!\n");
}

// Calculate parking charges and release slot
void calculateCharges()
{
    char vehicleNo[20];
    int hour, min;
    int i;

    printf("\nEnter Vehicle Number: ");
    scanf("%19s", vehicleNo);

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 1 &&
            strcmp(slots[i].vehicleNo, vehicleNo) == 0)
        {
            printf("Enter Exit Time (HH:MM): ");

            if (scanf("%d:%d", &hour, &min) != 2)
            {
                printf("Invalid time format!\n");
                while (getchar() != '\n');
                return;
            }

            if (hour < 0 || hour > 23 || min < 0 || min > 59)
            {
                printf("Invalid time!\n");
                return;
            }

            int entryTime = convertTime(
                slots[i].entryHour, slots[i].entryMin);

            int exitTime = convertTime(hour, min);

            int duration = exitTime - entryTime;

            // Handle parking across midnight
            if (duration < 0)
                duration += 1440;

            // Convert minutes into hours
            int parkingHours = duration / 60;

            if (duration % 60 != 0)
                parkingHours++;

            // Minimum charge is one hour
            if (parkingHours == 0)
                parkingHours = 1;

            int charge = parkingHours * RATE;

            printf("\n========== PARKING BILL ==========\n");
            printf("Vehicle Number : %s\n", vehicleNo);
            printf("Slot Number    : %d\n", slots[i].slotNo);
            printf("Entry Time     : %02d:%02d\n",
                   slots[i].entryHour,
                   slots[i].entryMin);
            printf("Exit Time      : %02d:%02d\n", hour, min);
            printf("Parking Hours  : %d\n", parkingHours);
            printf("Rate Per Hour  : Rs.%d\n", RATE);
            printf("Total Charge   : Rs.%d\n", charge);
            printf("=================================\n");

            // Save completed parking details
            FILE *fp;

            fp = fopen("parking_records.txt", "a");

            if (fp == NULL)
            {
                printf("\nUnable to save parking record!\n");
                printf("Slot has not been released. Please try again.\n");
                return;
            }

            fprintf(fp,
                    "Vehicle: %s | Slot: %d | Entry: %02d:%02d | "
                    "Exit: %02d:%02d | Hours: %d | Charge: Rs.%d\n",
                    vehicleNo, slots[i].slotNo,
                    slots[i].entryHour, slots[i].entryMin,
                    hour, min, parkingHours, charge);

            fclose(fp);

            // Release parking slot
            slots[i].occupied = 0;
            strcpy(slots[i].vehicleNo, "");
            slots[i].entryHour = 0;
            slots[i].entryMin = 0;

            // Save the updated parking state
            saveParkingState();

            printf("\nParking Record Saved Successfully!\n");
            printf("Parking Slot Released Successfully!\n");

            return;
        }
    }

    printf("\nVehicle Not Found!\n");
}

// Main function
int main()
{
    int choice;

    // Initialize slots and load previous parking data
    initializeSlots();
    loadParkingState();

    do
    {
        printf("\n========================================\n");
        printf("          PARKING SLOT FINDER\n");
        printf("========================================\n");
        printf("1. Display Total Parking Slots\n");
        printf("2. Display Available Parking Slots\n");
        printf("3. Allocate Parking Slot\n");
        printf("4. Search Vehicle Details\n");
        printf("5. Calculate Parking Charges\n");
        printf("6. Exit\n");
        printf("========================================\n");
        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid Input! Please Enter a Number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                displayTotalSlots();
                break;

            case 2:
                displayAvailableSlots();
                break;

            case 3:
                allocateSlot();
                break;

            case 4:
                searchVehicle();
                break;

            case 5:
                calculateCharges();
                break;

            case 6:
                printf("\nThank You for Using Parking Slot Finder!\n");
                break;

            default:
                printf("\nInvalid Choice! Please Try Again.\n");
        }

    } while (choice != 6);

    return 0;
}
