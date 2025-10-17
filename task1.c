#include <stdio.h>
#include <stdbool.h>

#define MAX_RESULTS 100
#define MAX_COMBO_LEN 100

void findCombinations(int scores[], int n, int target, int index, int combination[], int comboSize, int results[MAX_RESULTS][MAX_COMBO_LEN], int comboSizes[MAX_RESULTS], int *resultCount) {
    // Base case: found a valid combination
    if (target == 0) {
        for (int i = 0; i < comboSize; i++)
            results[*resultCount][i] = combination[i];
        comboSizes[*resultCount] = comboSize;
        (*resultCount)++;
        return;
    }

    // Base case: target negative or no more scores left
    if (target < 0 || index == n)
        return;

    // Option 1: include the current score (can reuse it again)
    combination[comboSize] = scores[index];
    findCombinations(scores, n, target - scores[index], index, combination, comboSize + 1, results, comboSizes, resultCount);

    // Option 2: move to next score
    findCombinations(scores, n, target, index + 1, combination, comboSize, results, comboSizes, resultCount);
}

int main(){
    while (true) {
        int nums[] = {6,3,2,8,7};
        int n = sizeof(nums) / sizeof(nums[0]);
        int score;
        int combination[100]; //holds one possible combination (temp array)
        int results[100][100]; //2D array that holds all of the answers (max 100 combinations w/ max 100 elements per combination)
        int comboSizes[100]; //keeps track of how many elements the current combination has
        int resultCount = 0; //keeps track of the number of combination results

        printf("Enter the NFL score (Enter 1 to stop): ");
        if (scanf("%d", &score) != 1) { //if the user inputs something other than an int
            printf("Please enter a valid integer\n"); //print error message
            while (getchar() != '\n'); //clear invalid input from stdin so it doesnt infinitely loop the invalid type
            continue;
        }
        if (score > 1){
            printf("Possible combinations of scoring plays if a team's score is %d:\n", score);
            findCombinations(nums, n, score, 0, combination, 0, results, comboSizes, &resultCount); //call recursive function --returns all possible combinations w/ repetitions allowed
            for (int i = 0; i < resultCount; i++) {
                int TD_count = 0;
                int FG_count = 0;
                int safety_count = 0;
                int TD2_count = 0;
                int TDFG_count = 0;
                for (int j = 0; j < comboSizes[i]; j++){
                    if (results[i][j] == 2) {
                        safety_count +=1;
                    } else if (results[i][j] == 3) {
                        FG_count +=1;
                    } else if (results[i][j] == 6) {
                        TD_count +=1;
                    } else if (results[i][j] == 7) {
                        TDFG_count +=1;
                    } else if (results[i][j] == 8) {
                        TD2_count +=1;
                    }
                }
                printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n", TD2_count, TDFG_count, TD_count, FG_count, safety_count);
            }
        } else if (score < 1) {
            printf("Please enter a valid score.\n");
        } else if (score == 1) {
            return 0;
        } 
    }
}