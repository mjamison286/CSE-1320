#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee
{
    char name[50];
    int salary;
    char department[50];
};

int readEmployees(const char*, struct Employee[], int);
int filterAndSortEmployees(struct Employee[], int count, struct Employee[]);
void writeEmployees(const char*, struct Employee[], int);

int comp(const void* a, const void* b)
{
    struct Employee x = *(struct Employee*) a;
    struct Employee y = *(struct Employee*) b;

    if(x.salary < y.salary)
    {
        return -1;
    }

    if(x.salary > y.salary)
    {
        return 1;
    }

    return 0;
}

int main()
{
    int max = 10;

    struct Employee employees[max];
    struct Employee sorted[max];

    int numProcessed = readEmployees("employees.txt", employees, max);
    int numberFiltered = filterAndSortEmployees(employees, numProcessed, sorted);
    writeEmployees("high_salary.txt", sorted, numberFiltered);

    return 0;
}

int readEmployees(const char* filename, struct Employee employees[], int max)
{
    FILE* fptr = fopen(filename, "r");

    if(fptr == NULL)
    {
        printf("There was a problem when opening the file for reading.\n");
        return 0;
    }

    int count = 0;
    int brokenCount = 0;

    struct Employee e;

    int res;

    do
    {
        res = fscanf(fptr, "%s %d %s", e.name, &e.salary, e.department);

        if(res == EOF)
        {
            break;
        }
        else if(res == 3)
        {
            if(e.salary <= 0)
            {
                printf("Entry salary is invalid. Skipping entry.\n");
                brokenCount++;
            }
            else
            {
                strcpy(employees[count].department, e.department);
                employees[count].salary = e.salary;
                strcpy(employees[count].name, e.name);

                count++;
            }
        }
        else
        {
            printf("Entry had invalid input. Skipping entry.\n");
            brokenCount++;
        }
    }
    while(count + brokenCount < max);

    printf("Total records processed: %d\n", count + brokenCount);
    printf("Valid records: %d\n", count);
    printf("Invalid records: %d\n", brokenCount);

    fclose(fptr);

    return count;
}

int filterAndSortEmployees(struct Employee employees[], int count, struct Employee result[])
{
    int filteredCount = 0;

    for(int i = 0; i < count; i++)
    {
        if(employees[i].salary > 50000)
        {
            result[filteredCount] = employees[i];

            filteredCount++;
        }
    }

    qsort(result, filteredCount, sizeof(struct Employee), comp);

    return filteredCount;
}

void writeEmployees(const char* filename, struct Employee employees[], int count)
{
    FILE* fptr = fopen(filename, "w");

    if(fptr == NULL)
    {
        printf("There was a problem when opening the file for writing.\n");
        return;
    }

    for(int i = 0; i < count; i++)
    {
        fprintf(fptr, "%s %d %s\n", employees[i].name, employees[i].salary, employees[i].department);
    }

    printf("Filtered records written to '%s': %d\n", filename, count);
}