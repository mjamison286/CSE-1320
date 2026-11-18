#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int vowelCount(const char*);
char* strToLower(const char*);
char* getMiddleCharacter(const char*);
char* rotateStringLeft(const char*, int);
int isDigitString(const char*);
int getTheGerunds(const char*, char**, int);
char* interleave(const char*, const char*);
int sameChars(const char*, const char*);
int hasBalancedParentheses(const char*);
int largestNumberInText(const char*);

int main()
{
    char str1[] = "abcdijab";
    char str2[] = "abcdijab";

    

    //printf("The amount of vowel in the string is: %d\n", vowelCount(str2));
    //printf("The new string is %s\n", strToLower(str2));
    //printf("The middle characters of the string are: %s\n", getMiddleCharacter(str1));

    //if(isDigitString(str1)) { printf("The string is a digit string.\n"); } else { printf("The string is not a digit string.\n"); }

    //printf("The interleaved string is %s\n", interleave(str1, str2));
    if(sameChars(str1, str2)) { printf("The strings have the same characters.\n"); } else { printf("The strings do not have the same characters.\n"); }

    return 0;
}

int vowelCount(const char* string)
{
    int count;

    int length = strlen(string) + 1;

    for(int i = 0; i < length; i++)
    {
        switch(tolower(string[i]))
        {
            case 'a':
            case 'e':
            case 'i':
            case 'o':
            case 'u':
                count++;
                break;
            default:
                break;
        }
    }

    return count;
}

char* strToLower(const char* string)
{
    int length = strlen(string) + 1;

    char* str = malloc(sizeof(char) * length);

    if(str == NULL)
    {
        printf("There was a problem when allocating the memory to build a new string.\n");
        return NULL;
    }

    for(int i = 0; i < length; i++)
    {
        str[i] = tolower(string[i]);
    }

    return str;
}

char* getMiddleCharacter(const char* string)
{
    int length = strlen(string);

    char* str;

    if(length % 2 == 0)
    {
        str = malloc(sizeof(char) * 2);

        if(str == NULL)
        {
            printf("There was a problem when allocating the memory for returning the middle characters.\n");
            return NULL;
        }

        str[0] = string[(length / 2) - 1];
        str[1] = string[length / 2];
    }
    else
    {
        str = malloc(sizeof(char));

        if(str == NULL)
        {
            printf("There was a problem when allocating the memory for returning the middle characters.\n");
            return NULL;
        }

        str[0] = string[length / 2];
    }

    return str;
}

char* rotateStringLeft(const char* string, int interval)
{

}

int isDigitString(const char* string)
{
    int length = strlen(string);

    for(int i = 0; i < length; i++)
    {
        if(isdigit(string[i]) == 0)
        {
            return 0;
        }
    }

    return 1;
}

int getTheGerunds(const char* string, char* results[], int maxResults)
{

}

char* interleave(const char* string1, const char* string2)
{

}

int sameChars(const char* string1, const char* string2)
{
    int length1 = strlen(string1);
    int length2 = strlen(string2);

    for(int i = 0; i < length1; i++)
    {
        for(int j = 0; j < length2; j++)
        {

        }
    }
}


