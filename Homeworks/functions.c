#include <stdio.h>



void Intro( void ) {
    printf("This program calculates the batting average for a baseball\n");
    printf("player after reading the #atbats and #hits for the player.\n\n");
}

void ReadData(int *atbats, int *hits, int *walks) {
    printf("Please enter the number of atbats for the player: ");
    scanf("%d", atbats); /* no & needed — atbats IS already an address */
    printf("Please enter the number of hits for the player: ");
    scanf("%d", hits);
    printf("Please enter the number of walks for the player: ");
    scanf("%d", walks);
}

float CalcAverage(int atbats, int hits) {
    float theaverage;
    theaverage = (float) hits / atbats;
    return theaverage; /* return is required to hand the value back */
}

float CalcOBP(int atbats, int hits, int walks)
{
    float obp;

    obp = ((float)hits + walks) / ((float)atbats + walks);

    return obp;
}

int main() {
    int numatbats = 0;
    int numhits = 0;
    int numwalks = 0;

    float avg;
    float obp;
    Intro();
    ReadData(&numatbats, &numhits, &numwalks);
    avg = CalcAverage(numatbats, numhits);
    obp = CalcOBP(numatbats, numhits, numwalks);
    printf("Batting average is %1.3f\n", avg);
    printf("On-base percentage is %1.3f\n", obp);
}