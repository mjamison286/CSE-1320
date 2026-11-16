// Author: Marshall Jamison
// Program: HR's Last Paper Filing Cabinet
// Purpose: This program allows for you to save employee data to a file, and read back that file to do some basic operations.
// Reflection: The hardest part of this program to get right would be making sure that I read all of the data back in properly from the file.

#include <stdio.h>
#include <string.h>

#define PATH "./corrupted.txt"

struct Employee
{
    int id;
    char name[50];
    float salary;
};

void addEmployee(FILE*);
void displayEmployees(FILE*);
void calculateAverageSalary(FILE*);
void searchEmployeeByID(FILE*);
int countEmployees(FILE*);

int main()
{
    FILE* file;

    while(1)
    {
        int choice;

        printf("-- Employee Management System --\n");

        printf("1 - Add an employee\n");
        printf("2 - Display employees\n");
        printf("3 - Calculate average salary\n");
        printf("4 - Count Employees\n");
        printf("5 - Search for an employee\n");
        printf("6 - Exit\n\n");

        scanf("%d", &choice);
        while(getchar() != '\n');

        switch (choice)
        {
            case 1:
                addEmployee(file);
                break;
            case 2:
                displayEmployees(file);
                break;
            case 3:
                calculateAverageSalary(file);
                break;
            case 4:
                printf("The total number of employees is: %d\n", countEmployees(file));
                break;
            case 5:
                searchEmployeeByID(file);
                break;
            case 6:
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    }

    return 0;
}

void addEmployee(FILE* file)
{
    struct Employee employee;

    file = fopen(PATH, "a");

    if(file == NULL)
    {
        printf("There was a problem when opening the file. Nothing was added.\n");
        return;
    }

    printf("Enter the ID of the employee you want to add: ");
    scanf("%d", &(employee.id));
    while(getchar() != '\n');

    printf("Enter the name of the employee you want to add: ");
    fgets(employee.name, sizeof(employee.name), stdin);
    employee.name[strcspn(employee.name, "\n")] = '\0';

    printf("Enter the salary of the employee you want to add: ");
    scanf("%f", &(employee.salary));
    while(getchar() != '\n');

    fprintf(file, "%d %f %s\n", employee.id, employee.salary, employee.name);

    fclose(file);
}

void displayEmployees(FILE* file)
{
    file = fopen(PATH, "r");

    if(file == NULL)
    {
        printf("Failed to open the file for reading.\n");
        return;
    }

    struct Employee emp;

    while(fscanf(file, "%d %f %s", &(emp.id), &(emp.salary), emp.name) != EOF)
    {
        printf("ID: %d Name: %s Salary: %f\n", emp.id, emp.name, emp.salary);
    }

    fclose(file);
}

void calculateAverageSalary(FILE* file)
{
    double sum = 0;
    int count = countEmployees(file);

    file = fopen(PATH, "r");

    if(file == NULL)
    {
        printf("Failed to open the file for reading. Nothing was calculated.\n");
        return;
    }

    struct Employee emp;

    while(fscanf(file, "%d %f %s", &(emp.id), &(emp.salary), emp.name) != EOF)
    {
        sum += emp.salary;
    }

    if(count == 0)
    {
        printf("There were no employees within the file. No average calculated.\n");
    }
    else
    {
        printf("The average salary of the employees is %lf.\n", sum / count);
    }

    fclose(file);
}

void searchEmployeeByID(FILE* file)
{
    int idToSearch;

    printf("Enter the id of the employee you want to search for: ");
    scanf("%d", &idToSearch);
    while(getchar() != '\n');

    file = fopen(PATH, "r");

    if(file == NULL)
    {
        printf("Failed to open the file for reading.\n");
        return;
    }

    struct Employee emp;
    
    while(fscanf(file, "%d %f %s", &(emp.id), &(emp.salary), emp.name) != EOF)
    {
        if(emp.id == idToSearch)
        {
            printf("ID: %d Name: %s Salary: %f\n", emp.id, emp.name, emp.salary);

            fclose(file);

            return;
        }
    }

    printf("No employee found with the matching ID.\n");

    fclose(file);
}

int countEmployees(FILE* file)
{
    int count = 0;

    file = fopen(PATH, "r");

    if(file == NULL)
    {
        printf("Failed to open the file for reading.\n");
        return -1;
    }

    struct Employee emp;

    while(fscanf(file, "%d %f %s", &(emp.id), &(emp.salary), emp.name) != EOF)
    {
        count++;
    }

    fclose(file);

    return count;
}