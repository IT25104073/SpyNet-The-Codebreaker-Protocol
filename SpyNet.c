#include<stdio.h>

int main(){

    int gridSize;

    printf("**** SpyNet - The Codebreaker Protocol ****\n\n");

    printf("Enter N to generate the grid(5<=N<=15)\n");
    printf("Grid will be N*N square\n\n");
    printf("Enter N: ");
    scanf("%d", &gridSize);

    if(gridSize < 5 || gridSize > 15){
        printf("Invalid N! Must be(5<=N<=15)");
        return 1;

    }

    //loop for rows
    for(int i=0; i<gridSize; i++){

        //printing top border of row
        for(int j=0; j<gridSize; j++){
            printf("+---");
        }
        printf("+\n");

        //printing columns
        for(int k=0; k<gridSize; k++){
            printf("|   ");
        }
        printf("|\n");

    }

    //printing bottom border
    for(int m=0; m<gridSize; m++){
        printf("+---");
    }
    printf("+\n");

    return 0;
}
