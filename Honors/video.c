#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int value;
    struct Node* left;
    struct Node* right;
};

struct Node* append(struct Node*, int);
void printTraversal(struct Node*);
struct Node* removeByValue(struct Node*, int);
void fillTraversal(struct Node*, int[], int*);
int countTree(struct Node*);
void countTraversal(struct Node*, int*);
struct Node* freeTree(struct Node*);
void freeTraversal(struct Node*);

int main()
{
    struct Node* head = NULL;

    int numValues;

    printf("Enter the amount of values: ");
    scanf("%d", &numValues);

    for(int i = 0; i < numValues; i++)
    {
        int val;

        printf("Enter the %d value: ", i + 1);
        scanf("%d", &val);

        head = append(head, val);
    }

    printTraversal(head);

    removeByValue(head, 123);

    printTraversal(head);

    head = freeTree(head);

    printTraversal(head);

    return 0;
}

struct Node* append(struct Node* head, int val)
{
    struct Node* node = malloc(sizeof(struct Node));

    if(node == NULL)
    {
        printf("Failed to allocate the memory for a new node.\n");

        if(head != NULL)
        {
            freeTree(head);
        }

        exit(1);
    }

    node->value = val;
    node->left = NULL;
    node->right = NULL;

    if(head == NULL)
    {
        return node;
    }

    struct Node* current = head;
    
    while(current != NULL)
    {
        if(current->value < node->value)
        {
            if(current->right == NULL)
            {
                current->right = node;
                return head;
            }
            else
            {
                current = current->right;
            }
        }
        else
        {
            if(current->left == NULL)
            {
                current->left = node;
                return head;
            }
            else
            {
                current = current->left;
            }
        }
    }

    return head;
}

void printTraversal(struct Node* node)
{
    if(node == NULL)
    {
        printf("There is nothing to print.\n");
        return;
    }

    if(node->left != NULL)
    {
        printTraversal(node->left);
    }

    printf("The value of the node is: %d\n", node->value);

    if(node->right != NULL)
    {
        printTraversal(node->right);
    }
}

struct Node* removeByValue(struct Node* head, int value)
{
    int count = 0;

    if(head == NULL)
    {
        printf("There is nothing to remove.\n");
        return NULL;
    }

    int array[countTree(head)];

    fillTraversal(head, array, &count);

    head = freeTree(head);

    for(int i = 0; i < count; i++)
    {
        if(array[i] != value)
        {
            head = append(head, array[i]);
        }
    }

    return head;
}

void fillTraversal(struct Node* node, int arr[], int* cptr)
{
    if(node->left != NULL)
    {
        fillTraversal(node->left, arr, cptr);
    }

    arr[*cptr] = node->value;
    *cptr = *cptr + 1;

    if(node->right != NULL)
    {
        fillTraversal(node->right, arr, cptr);
    }
}

int countTree(struct Node* head)
{
    int count = 0;

    if(head == NULL)
    {
        return 0;
    }

    countTraversal(head, &count);

    return count;
}

void countTraversal(struct Node* node, int* cptr)
{
    if(node->left != NULL)
    {
        countTraversal(node->left, cptr);
    }

    *cptr = *cptr + 1; 

    if(node->right != NULL)
    {
        countTraversal(node->right, cptr);
    }
}

struct Node* freeTree(struct Node* head)
{
    if(head != NULL)
    {
        freeTraversal(head);
    }

    printf("Successfully freed the tree.\n");

    return NULL;
}

void freeTraversal(struct Node* node)
{
    if(node->left != NULL)
    {
        freeTraversal(node->left);
    }
    if(node->right != NULL)
    {
        freeTraversal(node->right);
    }

    free(node);
}