#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 50

struct Employee {
    int id;
    char name[NAME_SIZE];
    float hours;
    float rate;
    float salary;
};


void addEmployee(struct Employee *e);
void calculateSalary(struct Employee *e);
void saveToFile(struct Employee e);

int main() {
    struct Employee emp;
    int choice;

    while(1) {
        printf("\n====== Mini Payroll System ======\n");
        printf("1. Add Employee\n");
        printf("2. Exit\n");
        printf("Enter choice: ");

        if(scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 0;
        }

        getchar();

        if(choice == 1) {
            addEmployee(&emp);
            calculateSalary(&emp);
            saveToFile(emp);
        }
        else if(choice == 2) {
            printf("Exiting...\n");
            break;
        }
        else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

void addEmployee(struct Employee *e) {
    char buffer[100];

    printf("Enter Employee ID: ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%d", &e->id);

    printf("Enter Name: ");
    fgets(e->name, sizeof(e->name), stdin);
    e->name[strcspn(e->name, "\n")] = '\0';

    printf("Enter Working Hours: ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%f", &e->hours);

    printf("Enter Rate per Hour: ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%f", &e->rate);
}

void calculateSalary(struct Employee *e) {
    e->salary = e->hours * e->rate;
    printf("\nSalary Calculated Successfully!\n");
    printf("Employee: %s | Salary: %.2f\n", e->name, e->salary);
}

void saveToFile(struct Employee e) {
    FILE *file = fopen("payroll.txt", "a");

    if(file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(file, "ID: %d\n", e.id);
    fprintf(file, "Name: %s\n", e.name);
    fprintf(file, "Hours Worked: %.2f\n", e.hours);
    fprintf(file, "Rate per Hour: %.2f\n", e.rate);
    fprintf(file, "Salary: %.2f\n", e.salary);
    fprintf(file, "-----------------------------\n");

    fclose(file);

    printf("✔ Payroll saved to payroll.txt\n");
}
