
#include <stdio.h>
#include <string.h>

#define MAX 50
#define FILE_NAME "hospital_records.txt"

typedef enum
{
    BED = 1,
    APPOINTMENT,
    CLINICAL,
    PHARMACY,
    STAFF,
    EXIT
} Menu;

typedef struct
{
    int totalBeds;
    int occupiedBeds;
    int admissions;
    int discharges;
} Bed;

typedef struct
{
    char name[MAX];
    int totalAppointments;
    int missedAppointments;
} Appointment;

typedef struct
{
    char medicine[MAX];
    int stock;
    int dailyUsage;
} Pharmacy;

typedef struct
{
    char name[MAX];
    int workingHours;
    int patientCount;
} Staff;

// Function to save activity in a file
void saveRecord(const char message[])
{
    FILE *fp = fopen(FILE_NAME, "a");

    if (fp == NULL)
    {
        printf("File opening error!\n");
        return;
    }

    fprintf(fp, "%s\n", message);
    fclose(fp);
}

// MODULE 1: BED OCCUPANCY PREDICTION
void bedPrediction()
{
    Bed b;
    int futureOccupancy;
    float occupancyRate;

    printf("\n--- BED OCCUPANCY PREDICTION ---\n");

    printf("Enter Total Beds: ");
    scanf("%d", &b.totalBeds);

    printf("Enter Occupied Beds: ");
    scanf("%d", &b.occupiedBeds);

    printf("Enter Expected Admissions: ");
    scanf("%d", &b.admissions);

    printf("Enter Expected Discharges: ");
    scanf("%d", &b.discharges);

    if (b.totalBeds <= 0 ||
        b.occupiedBeds < 0 ||
        b.occupiedBeds > b.totalBeds ||
        b.admissions < 0 ||
        b.discharges < 0)
    {
        printf("Invalid input!\n");
        return;
    }

    futureOccupancy =
        b.occupiedBeds + b.admissions - b.discharges;

    printf("\nEstimated Future Occupancy: %d\n",
           futureOccupancy);

    occupancyRate =
        (float)futureOccupancy / b.totalBeds * 100;

    printf("Estimated Occupancy Rate: %.2f%%\n",
           occupancyRate);

    if (futureOccupancy > b.totalBeds)
        printf("ALERT: Possible Bed Shortage!\n");
    else
        printf("Bed Availability is Sufficient.\n");

    saveRecord("Bed occupancy analysis completed.");
}

// MODULE 2: APPOINTMENT PREDICTION
void appointmentPrediction()
{
    Appointment a;
    float risk;

    printf("\n--- APPOINTMENT PREDICTION ---\n");

    printf("Enter Patient Name: ");
    scanf(" %49[^\n]", a.name);

    printf("Enter Total Appointments: ");
    scanf("%d", &a.totalAppointments);

    printf("Enter Missed Appointments: ");
    scanf("%d", &a.missedAppointments);

    if (a.totalAppointments <= 0 ||
        a.missedAppointments < 0 ||
        a.missedAppointments > a.totalAppointments)
    {
        printf("Invalid appointment data!\n");
        return;
    }

    risk = (float)a.missedAppointments /
           a.totalAppointments * 100;

    printf("\nPatient Name: %s\n", a.name);
    printf("No-Show Risk Score: %.2f%%\n", risk);

    if (risk >= 50)
        printf("High Risk: Send Appointment Reminder.\n");
    else
        printf("Low Risk: Normal Reminder Schedule.\n");

    saveRecord("Appointment prediction completed.");
}

// MODULE 3: CLINICAL WARNING SIMULATION
void clinicalAlert()
{
    int concern;

    printf("\n--- CLINICAL WARNING SYSTEM ---\n");

    printf("Has a healthcare professional identified\n");
    printf("a concern requiring clinical review?\n");

    printf("1. Yes\n");
    printf("0. No\n");

    printf("Enter Choice: ");
    scanf("%d", &concern);

    if (concern == 1)
    {
        printf("HIGH PRIORITY ALERT!\n");
        printf("Notify qualified clinical staff for review.\n");
    }
    else if (concern == 0)
    {
        printf("No demonstration alert generated.\n");
    }
    else
    {
        printf("Invalid Choice!\n");
        return;
    }

    saveRecord("Clinical warning simulation completed.");
}

// MODULE 4: PHARMACY FORECASTING
void pharmacyForecast()
{
    Pharmacy p;
    int requiredStock;

    printf("\n--- PHARMACY STOCK FORECAST ---\n");

    printf("Enter Medicine Name: ");
    scanf(" %49[^\n]", p.medicine);

    printf("Enter Current Stock: ");
    scanf("%d", &p.stock);

    printf("Enter Daily Usage: ");
    scanf("%d", &p.dailyUsage);

    if (p.stock < 0 || p.dailyUsage < 0)
    {
        printf("Invalid stock details!\n");
        return;
    }

    requiredStock = p.dailyUsage * 7;

    printf("\nMedicine: %s\n", p.medicine);
    printf("Current Stock: %d\n", p.stock);
    printf("Seven-Day Requirement: %d\n",
           requiredStock);

    if (p.stock < requiredStock)
        printf("ALERT: Medicine Replenishment Required!\n");
    else
        printf("Medicine Stock is Sufficient.\n");

    saveRecord("Pharmacy stock analysis completed.");
}

// MODULE 5: STAFF MANAGEMENT
void staffManagement()
{
    Staff s;
    int requiredStaff;

    printf("\n--- STAFF WORKLOAD MANAGEMENT ---\n");

    printf("Enter Staff Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Working Hours: ");
    scanf("%d", &s.workingHours);

    printf("Enter Expected Patient Count: ");
    scanf("%d", &s.patientCount);

    if (s.workingHours < 0 ||
        s.workingHours > 24 ||
        s.patientCount < 0)
    {
        printf("Invalid staff information!\n");
        return;
    }

    // Demonstration planning assumption:
    // One staff member per five patients.
    requiredStaff = (s.patientCount + 4) / 5;

    printf("\nStaff Name: %s\n", s.name);
    printf("Working Hours: %d\n", s.workingHours);
    printf("Expected Patients: %d\n", s.patientCount);

    printf("Estimated Staff Requirement: %d\n",
           requiredStaff);

    if (s.workingHours >= 12)
        printf("Workload Alert: Review rest and shift allocation.\n");

    if (requiredStaff > 1)
        printf("Recommendation: Review additional staff availability.\n");
    else
        printf("Current demonstration staffing requirement is low.\n");

    saveRecord("Staff workload analysis completed.");
}

// MAIN FUNCTION
int main()
{
    int choice;

    do
    {
        printf("\n========================================\n");
        printf(" PREDICTIVE & AI-DRIVEN HOSPITAL SYSTEM\n");
        printf("========================================\n");

        printf("1. Predict Bed Occupancy\n");
        printf("2. Appointment No-Show Prediction\n");
        printf("3. Clinical Warning Alert Simulation\n");
        printf("4. Pharmacy Stock Forecast\n");
        printf("5. Staff Workload Management\n");
        printf("6. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch ((Menu)choice)
        {
            case BED:
                bedPrediction();
                break;

            case APPOINTMENT:
                appointmentPrediction();
                break;

            case CLINICAL:
                clinicalAlert();
                break;

            case PHARMACY:
                pharmacyForecast();
                break;

            case STAFF:
                staffManagement();
                break;

            case EXIT:
                printf("Thank you for using Hospital Management System!\n");
                break;

            default:
                printf("Invalid Choice! Try Again.\n");
        }

    } while (choice != EXIT);

    return 0;
}
