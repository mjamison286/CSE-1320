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

    int maxResults = 5;

    char* results[maxResults];

    //printf("The amount of vowel in the string is: %d\n", vowelCount(str2));
    //printf("The new string is %s\n", strToLower(str2));
    //printf("The middle characters of the string are: %s\n", getMiddleCharacter(str1));
    //printf("The string rotated by 5 is %s", rotateStringLeft(str1, 5));
    //if(isDigitString(str1)) { printf("The string is a digit string.\n"); } else { printf("The string is not a digit string.\n"); }
    //printf("There are %d gerunds within the string.\n", getTheGerunds(str1, results, maxResults));
    //printf("The interleaved string is %s\n", interleave(str1, str2));
    //if(sameChars(str1, str2)) { printf("The strings have the same characters.\n"); } else { printf("The strings do not have the same characters.\n"); }
    //if(hasBalancedParentheses(str1)) { printf("The strings has balanced parantheses.\n"); } else { printf("The strings do not have balanced parantheses.\n"); }
    //printf("The largest number in the text is %d.\n", largestNumberInText(str1));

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
    int length = strlen(string);

    char* builtString = malloc(sizeof(char) * length + 1);

    if(builtString == NULL)
    {
        printf("There was a problem when allocating the memory for the built string.\n");
        return NULL;
    }

    int trueInterval = interval % length;

    for(int i = trueInterval; i < length; i++)
    {
        builtString[i - trueInterval] = string[i];
    }

    for(int i = 0; i < trueInterval; i++)
    {
        builtString[i + length] = string[i];
    }

    return builtString;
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
    int length = strlen(string);
    int gerundCount = 0;

    char text[length + 1];

    for(int i = 0; i < length; i++)
    {
        text[i] = string[i];
    }

    text[length] = '\0';

    char* strArr[100];
    int count = 1;

    char* tok;

    tok = strtok(text, " ");
    strArr[0] = tok;

    while(tok != 0)
    {
        tok = strtok(0, " ");
        strArr[count] = tok;

        count++;
    }

    for(int i = 0; i < count - 1; i++)
    {
        char* str = strArr[i];

        int strLength = strlen(str);

        if(strLength <= 3)
        {
            continue;
        }

        char temp[4];

        for(int j = 0; j < 3; j++)
        {
            temp[j] = str[strLength - 3 + j];
        }

        temp[3] = '\0';

        if(strcmp(temp, "ing") == 0)
        {
            if(gerundCount + 1 <= maxResults)
            {
                results[gerundCount] = str;
            }

            gerundCount++;
        }
    }

    return gerundCount;
}

char* interleave(const char* string1, const char* string2)
{
    int length1 = strlen(string1);
    int length2 = strlen(string2);

    char* str = malloc(length1 + length2 + 1);

    if(str == NULL)
    {
        printf("There was a problem when allocating the memory for the interleaved string.\n");
        return NULL;
    }

    int count = 0;

    if(length1 == length2)
    {
        for(int i = 0; i < length1; i++)
        {
            str[count] = string1[i];
            count++;
            str[count] = string2[i];
            count++;
        }
    }
    else if(length1 > length2)
    {
        for(int i = 0; i < length2; i++)
        {
            str[count] = string1[i];
            count++;
            str[count] = string2[i];
            count++;
        }

        for(int i = count; i < length1; i++)
        {
            str[i] = string1[i];
        }
    }
    else
    {
        for(int i = 0; i < length1; i++)
        {
            str[count] = string1[i];
            count++;
            str[count] = string2[i];
            count++;
        }

        for(int i = count; i < length2; i++)
        {
            str[i] = string2[i];
        }
    }

    str[length1 + length2] = '\0';

    return str;
}

int sameChars(const char* string1, const char* string2)
{
    if(string1 == NULL || string2 == NULL)
    {
        return 0;
    }

    int length1 = strlen(string1);
    int length2 = strlen(string2);

    if(length1 == 0 && length2 == 0)
    {
        return 1;
    }

    int letters1[128] = {0};
    int letters2[128] = {0};

    for(int i = 0; i < length1; i++)
    {
        if(letters1[string1[i]] == 0)
        {
            letters1[string1[i]] = 1;
        }
    }

    for(int i = 0; i < length2; i++)
    {
        if(letters2[string2[i]] == 0)
        {
            letters2[string2[i]] = 1;
        }
    }

    for(int i = 0; i < 128; i++)
    {
        if(letters1[i] != letters2[i])
        {
            return 0;
        }
    }

    return 1;
}

int hasBalancedParentheses(const char* string)
{
    int length = strlen(string);

    int unopenedCount = 0;

    for(int i = 0; i < length; i++)
    {
        if(string[i] == '(')
        {
            unopenedCount++;
        }
        else if(string[i] == ')')
        {
            unopenedCount--;
        }
    }

    if(unopenedCount == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int largestNumberInText(const char* text)
{
    int length = strlen(text);

    char string[length + 1];

    for(int i = 0; i < length; i++)
    {
        string[i] = text[i];
    }

    string[length] = '\0';

    char* strArr[100];
    int numArr[100];

    char* tok;

    int strCount = 1;
    int numCount = 0;

    tok = strtok(string, ",. ");

    strArr[0] = tok;

    while(tok != 0)
    {
        tok = strtok(0, " ");

        strArr[strCount] = tok;

        strCount++;
    }

    for(int i = 0; i < strCount; i++)
    {
        if(isDigitString(strArr[i]))
        {
            int num = atoi(strArr[i]);

            numArr[numCount] = num;

            numCount++;
        }
    }

    if(numCount == 0)
    {
        return -1;
    }

    int highest = numArr[0];

    for(int i = 1; i < numCount; i++)
    {
        if(numArr[i] > highest)
        {
            highest = numArr[i];
        }
    }

    return highest;

}