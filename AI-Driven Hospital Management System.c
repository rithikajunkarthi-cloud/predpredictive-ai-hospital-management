/*
 * Project: Predictive & AI-Driven Hospital Management System
 * Course : C Programming (U25RCSG01)
 * Institution: KPR Institute of Engineering and Technology
 *
 * Educational C prototype:
 * - Bed occupancy estimate
 * - Appointment no-show indicator
 * - Clinical review alert simulation
 * - Pharmacy stock forecast
 * - Staff workload planning
 *
 * IMPORTANT:
 * This program uses sample inputs and simple rule-based calculations.
 * It is not a trained AI system, medical device, diagnostic tool, or
 * validated clinical decision-support system.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LENGTH 60
#define LOG_FILE "hospital_records.txt"

typedef enum {
    BED_OCCUPANCY = 1,
    APPOINTMENT_ANALYSIS,
    CLINICAL_ALERT,
    PHARMACY_FORECAST,
    STAFF_PLANNING,
    EXIT_PROGRAM
} MenuChoice;

typedef struct {
    char patientName[NAME_LENGTH];
    int previousAppointments;
    int missedAppointments;
} Appointment;

typedef struct {
    char medicineName[NAME_LENGTH];
    int currentStock;
    int averageDailyUse;
} Medicine;

typedef struct {
    char staffName[NAME_LENGTH];
    int workingHours;
    int expectedPatients;
    int availableStaff;
} StaffInfo;

/* Read a line of text safely, including spaces. */
void readText(const char prompt[], char destination[], size_t size)
{
    printf("%s", prompt);

    if (fgets(destination, (int)size, stdin) != NULL) {
        destination[strcspn(destination, "\n")] = '\0';
    } else {
        destination[0] = '\0';
    }
}

/* Read an integer and reject non-numeric input. */
int readInteger(const char prompt[])
{
    char line[100];
    char *end;
    long value;

    for (;;) {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("Input error. Please try again.\n");
            clearerr(stdin);
            continue;
        }

        value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t' || *end == '\n') {
            end++;
        }

        if (end == line || *end != '\0') {
            printf("Please enter a whole number.\n");
            continue;
        }

        if (value < -2147483647L || value > 2147483647L) {
            printf("Number is outside the supported range.\n");
            continue;
        }

        return (int)value;
    }
}

/* Append a simple activity record to a text file. */
void saveRecord(const char message[])
{
    FILE *file = fopen(LOG_FILE, "a");

    if (file == NULL) {
        printf("Note: Could not open the activity log file.\n");
        return;
    }

    fprintf(file, "%s\n", message);
    fclose(file);
}

/* Module 1: Estimate near-term bed occupancy from supplied figures. */
void predictBedOccupancy(void)
{
    int totalBeds;
    int occupiedBeds;
    int expectedAdmissions;
    int expectedDischarges;
    int estimatedOccupancy;

    printf("\n--- PREDICTIVE BED OCCUPANCY ---\n");

    totalBeds = readInteger("Enter total beds: ");
    occupiedBeds = readInteger("Enter currently occupied beds: ");
    expectedAdmissions = readInteger("Enter expected admissions: ");
    expectedDischarges = readInteger("Enter expected discharges: ");

    if (totalBeds <= 0 || occupiedBeds < 0 ||
        occupiedBeds > totalBeds || expectedAdmissions < 0 ||
        expectedDischarges < 0) {
        printf("Invalid data. Please check the values entered.\n");
        return;
    }

    estimatedOccupancy = occupiedBeds + expectedAdmissions
                         - expectedDischarges;

    if (estimatedOccupancy < 0) {
        estimatedOccupancy = 0;
    }

    printf("\nEstimated occupancy: %d beds\n", estimatedOccupancy);
    printf("Total bed capacity:   %d beds\n", totalBeds);

    if (estimatedOccupancy > totalBeds) {
        printf("PLANNING ALERT: Estimated demand exceeds capacity by %d beds.\n",
               estimatedOccupancy - totalBeds);
    } else {
        printf("Estimated unused capacity: %d beds\n",
               totalBeds - estimatedOccupancy);
    }

    saveRecord("Bed occupancy estimate completed.");
}

/* Module 2: Calculate a simple historical missed-appointment percentage. */
void analyzeAppointments(void)
{
    Appointment appointment;
    double noShowPercentage;

    printf("\n--- SMART APPOINTMENT ANALYSIS ---\n");

    readText("Enter patient name: ",
             appointment.patientName, sizeof(appointment.patientName));

    appointment.previousAppointments =
        readInteger("Enter number of previous appointments: ");
    appointment.missedAppointments =
        readInteger("Enter number of missed appointments: ");

    if (appointment.patientName[0] == '\0' ||
        appointment.previousAppointments <= 0 ||
        appointment.missedAppointments < 0 ||
        appointment.missedAppointments > appointment.previousAppointments) {
        printf("Invalid appointment information.\n");
        return;
    }

    noShowPercentage =
        (double)appointment.missedAppointments /
        appointment.previousAppointments * 100.0;

    printf("\nPatient: %s\n", appointment.patientName);
    printf("Historical missed-appointment rate: %.1f%%\n",
           noShowPercentage);

    if (noShowPercentage >= 50.0) {
        printf("Suggestion: Consider sending an additional appointment reminder.\n");
    } else if (noShowPercentage >= 25.0) {
        printf("Suggestion: Send a standard reminder before the appointment.\n");
    } else {
        printf("Suggestion: Continue the normal reminder process.\n");
    }

    printf("This percentage is a simple demonstration, not a validated prediction.\n");
    saveRecord("Appointment analysis completed.");
}

/* Module 3: Demonstrate escalation of a concern entered by clinical staff. */
void simulateClinicalAlert(void)
{
    int concern;

    printf("\n--- CLINICAL REVIEW ALERT SIMULATION ---\n");
    printf("This module does not diagnose or calculate medical risk.\n");
    printf("A qualified healthcare professional must assess patients.\n\n");

    printf("Has a healthcare professional identified a concern\n");
    concern = readInteger("that requires prompt review? (1 = Yes, 0 = No): ");

    if (concern == 1) {
        printf("\nPRIORITY NOTICE: Notify the responsible clinical team for review.\n");
    } else if (concern == 0) {
        printf("\nNo demonstration alert was generated.\n");
    } else {
        printf("\nPlease enter 1 for Yes or 0 for No.\n");
        return;
    }

    saveRecord("Clinical review alert simulation completed.");
}

/* Module 4: Estimate how many days the current medicine stock may last. */
void forecastPharmacyStock(void)
{
    Medicine medicine;
    double estimatedDays;

    printf("\n--- PHARMACY STOCK FORECAST ---\n");

    readText("Enter medicine/item name: ",
             medicine.medicineName, sizeof(medicine.medicineName));
    medicine.currentStock = readInteger("Enter current stock quantity: ");
    medicine.averageDailyUse = readInteger("Enter average daily usage: ");

    if (medicine.medicineName[0] == '\0' ||
        medicine.currentStock < 0 || medicine.averageDailyUse < 0) {
        printf("Invalid inventory information.\n");
        return;
    }

    printf("\nItem: %s\n", medicine.medicineName);
    printf("Current stock: %d\n", medicine.currentStock);

    if (medicine.averageDailyUse == 0) {
        printf("Daily usage is zero; days of stock cannot be estimated.\n");
    } else {
        estimatedDays = (double)medicine.currentStock /
                        medicine.averageDailyUse;
        printf("Estimated stock duration: %.1f days\n", estimatedDays);

        if (estimatedDays < 7.0) {
            printf("STOCK NOTICE: Review replenishment requirements.\n");
        } else {
            printf("Stock is estimated to cover at least seven days.\n");
        }
    }

    saveRecord("Pharmacy stock forecast completed.");
}

/* Module 5: Apply simple workload-planning indicators. */
void manageStaffWorkload(void)
{
    StaffInfo staff;

    printf("\n--- STAFF WORKLOAD PLANNING ---\n");

    readText("Enter staff member name: ",
             staff.staffName, sizeof(staff.staffName));
    staff.workingHours = readInteger("Enter hours worked in the current shift: ");
    staff.expectedPatients = readInteger("Enter expected patient count: ");
    staff.availableStaff = readInteger("Enter available staff count: ");

    if (staff.staffName[0] == '\0' ||
        staff.workingHours < 0 || staff.workingHours > 24 ||
        staff.expectedPatients < 0 || staff.availableStaff <= 0) {
        printf("Invalid staff or workload information.\n");
        return;
    }

    printf("\nStaff member: %s\n", staff.staffName);
    printf("Shift hours: %d\n", staff.workingHours);
    printf("Expected patients: %d\n", staff.expectedPatients);
    printf("Available staff: %d\n", staff.availableStaff);

    if (staff.workingHours >= 12) {
        printf("Workload notice: Review working hours and appropriate rest.\n");
    }

    if (staff.expectedPatients > staff.availableStaff * 5) {
        printf("Planning suggestion: Review whether additional staff are needed.\n");
    } else {
        printf("Planning indicator: Current sample staffing level meets the\n");
        printf("project's simple planning assumption of five patients per staff member.\n");
    }

    printf("This is a simplified planning example, not a staffing standard.\n");
    saveRecord("Staff workload analysis completed.");
}

void displayMenu(void)
{
    printf("\n====================================================\n");
    printf(" PREDICTIVE & AI-DRIVEN HOSPITAL MANAGEMENT SYSTEM\n");
    printf("====================================================\n");
    printf("1. Predict Bed Occupancy\n");
    printf("2. Appointment No-Show Analysis\n");
    printf("3. Clinical Review Alert Simulation\n");
    printf("4. Pharmacy Stock Forecast\n");
    printf("5. Staff Workload Planning\n");
    printf("6. Exit\n");
}

int main(void)
{
    int choice;

    do {
        displayMenu();
        choice = readInteger("Enter your choice: ");

        switch ((MenuChoice)choice) {
            case BED_OCCUPANCY:
                predictBedOccupancy();
                break;

            case APPOINTMENT_ANALYSIS:
                analyzeAppointments();
                break;

            case CLINICAL_ALERT:
                simulateClinicalAlert();
                break;

            case PHARMACY_FORECAST:
                forecastPharmacyStock();
                break;

            case STAFF_PLANNING:
                manageStaffWorkload();
                break;

            case EXIT_PROGRAM:
                printf("\nThank you for using the Hospital Management System.\n");
                break;

            default:
                printf("\nInvalid choice. Please select 1 to 6.\n");
        }

    } while (choice != EXIT_PROGRAM);

    return 0;
}
