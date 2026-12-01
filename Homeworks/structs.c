#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Person 
{
    char* firstName;
    char* lastName;
    int id;
    int isStudent;    
};

struct UTAclass
{
    char* department;
    int courseNumber;
    struct Person* instructor;
    int capacity;
    struct Person* students[500];
    int count;
};

// I decided to use a dynamically sized array using a linked list because I did not know exactly how many 
// classes were going to be present within a given schedule, and did not want to allocate memory for 1000 classes.
struct Node
{
    struct Node* next;
    struct UTAclass class;
};

void printperson(struct Person);
void printutaclass(struct UTAclass);
void printschedule(struct Person, struct Node*);
int enroll(struct Person, struct UTAclass);

int main()
{
    struct Person p;
    p.firstName = "Marika";
    p.lastName = "Apostolova";
    p.id = 100;
    p.isStudent = 0;

    struct UTAclass class;
    class.department = "CSE";
    class.courseNumber = 1320;
    class.capacity = 500;
    class.instructor = &p;
    class.count = 0;

    printperson(p);

    struct Node* fall2026;

    return 0;
}

struct Node* append(struct Node* head, struct UTAclass course)
{
    struct Node* node = malloc(sizeof(struct Node));

    if(node == NULL)
    {
        printf("There was a problem when allocating memory for the new node.\n");
        return NULL;
    }

    node->class = course;
    node->next = NULL;

    if(head == NULL)
    {
        return node;
    }

    struct Node* next = head;

    while(next->next != NULL)
    {
        if(strcmp(next->class.department, node->class.department) == 0 && next->class.courseNumber == node->class.courseNumber)
        {
            printf("Class already present within current schedule.\n");
            return NULL;
        }

        next = next->next;
    }

    next->next = node;

    return head;
}

void printperson(struct Person person)
{
    if(person.isStudent)
    {
        printf("%s %s\n", person.firstName, person.lastName);
    }
    else
    {
        printf("Prof. %s %s\n", person.firstName, person.lastName);
    }
}

void printutaclass(struct UTAclass class)
{
    printf("%s %d\n", class.department, class.courseNumber);
}

int enroll(struct Person person, struct UTAclass course)
{
    if(!person.isStudent)
    {
        return 1;
    }

    if(course.count >= course.capacity)
    {
        return 2;
    }

    course.students[course.count] = &person;

    course.count++;

    return 0;
}

void printschedule(struct Person student, struct Node* head)
{
    if(head == NULL)
    {
        return;
    }

    struct Node* next = head;

    while(next != NULL)
    {
        int count = next->class.count;

        for(int i = 0; i < count; i++)
        {
            int id = next->class.students[i]->id;

            if(id == student.id)
            {
                printf("%s %d\n", next->class.department, next->class.courseNumber);
            }
        }
    }
}