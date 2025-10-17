#include <stdio.h>
#include <stdbool.h>

//add function prototypes at the top so the compiler knows the types of the parameters
float to_C(float temp, char ogscale);
float to_F(float temp, char ogscale);
float to_K(float temp, char ogscale);
float convert(float temp, char ogscale, char newscale);

float convert (float temp, char ogscale, char newscale) { //convert helper function
    if (newscale == 'C') {
        return to_C(temp, ogscale);
    } else if (newscale == 'F') {
        return to_F(temp, ogscale);
    } else if (newscale == 'K') {
        return to_K(temp, ogscale);
    }
}

float to_C (float temp, char ogscale) { //converting to C equations
    if (ogscale == 'C') {
        return temp;
    } else if (ogscale == 'F') {
        return ((temp-32.0)*(5.0/9.0)); 
    } else if (ogscale == 'K') {
        return (temp-273.15);
    }
}

float to_F (float temp, char ogscale) { //converting to F equations
    if (ogscale == 'C') {
        return ((temp*(9.0/5.0))+32.0);
    } else if (ogscale == 'F') {
        return temp;
    } else if (ogscale == 'K') {
        return (((temp-273.15)*(9.0/5.0))+32);
    }
}

float to_K (float temp, char ogscale) { //converting to K equations
    if (ogscale == 'C') {
        return (temp+273.15);
    } else if (ogscale == 'F') {
        return (((temp-32)*(5.0/9.0))+273.15);
    } else if (ogscale == 'K') {
        return temp;
    }
}

int main() {
    while (true){
        float temp;
        char ogscale;
        char newscale;

        printf("Enter the temperature value: ");
        if (scanf("%f", &temp) != 1){ //check to see if the user inputted a valid number
            printf("Please enter a valid temperature value\n");
            while (getchar() != '\n'); //clear invalid input from stdin so it doesnt infinitely loop the invalid type
            continue; //loop back and try again
        }
        printf("Enter the original scale (C, F, or K): ");
        if (scanf(" %c", &ogscale) != 1 || (ogscale != 'C' && ogscale != 'F' && ogscale != 'K')) { //check to see if the input was anything besides C,F,or K
            printf("Please enter a valid temperature scale\n");
            while (getchar() != '\n'); //clear invalid input from stdin so it doesnt infinitely loop the invalid type
            continue; //loop back and try again
        }
        printf("Enter the scale to convert to (C, F, or K): ");
        if (scanf(" %c", &newscale) != 1 || (newscale != 'C' && newscale != 'F' && newscale != 'K')) { //check to see if the input was anything besides C,F,or K
            printf("Please enter a valid temperature scale\n");
            while (getchar() != '\n'); //clear invalid input from stdin so it doesnt infinitely loop the invalid type
            continue; //loop back and try again
        };


        float result = convert(temp, ogscale, newscale); //call conversion function
        printf("Converted temperature: %f\n",result);

        float result_inC = convert(temp, ogscale, 'C'); //get result in C to generate weather categories

        if (result_inC < 0) {
            printf("Temperature Category: Freezing\nWeather advisory: Stay indoors\n");
        } else if (result_inC >= 0 && result_inC < 10) {
            printf("Temperature Category: Cold\nWeather advisory: Wear a jacket\n");
        } else if (result_inC >= 10 && result_inC < 25) {
            printf("Temperature Category: Comfortable\nWeather advisory: Enjoy the weather\n");
        } else if (result_inC >= 25 && result_inC < 35) {
            printf("Temperature Category: Hot\nWeather advisory: Drink lots of water\n");
        } else if (result_inC >= 35) {
            printf("Temperature Category: Extreme Heat\nWeather advisory: Stay indoors\n");
        }

        return 0; //end loop
    }
}