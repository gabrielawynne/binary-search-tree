// Gabriel Wynne, 1002184660

// To run on Linux-based Omega
//
// gcc -o lab3 lab3.c
//
// ./lab3 < lab3a.dat > lab3a.out
// ./lab3 < lab3b.dat > lab3b.out
// ./lab3 < lab3c.dat > lab3c.out


// Description of the program:
// This program reads a set of integers and a sum from a .dat file. it then uses dynamic programming to build a table that records which elements are for each sum for every cardinality. it then prints the data into a dynamic programming table, (i used DP) and then will reverse order the solutions that adds to a target sum


#include <stdio.h>
#include <stdlib.h>

#define INF(total) (total)

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) {
        fprintf(stderr, "Error reading n and m\n");
        return 1;
    }
    
    int total = n + 1;
    int *S = (int *)malloc(total * sizeof(int));
    if (!S) {
        perror("malloc");
        return 1;
    }
    S[0] = 0;
    for (int i = 1; i < total; i++) {
        if (scanf("%d", &S[i]) != 1) {
            fprintf(stderr, "Error reading S[%d]\n", i);
            free(S);
            return 1;
        }
    }
    
    printf("m is %d\n", m);
    printf("  i   S\n");
    printf("-------\n");
    for (int i = 0; i < total; i++) {
        printf("%3d  %3d\n", i, S[i]);
    }

    int **dp = (int **)malloc((m+1) * sizeof(int *));
    for (int sum = 0; sum <= m; sum++) {
        dp[sum] = (int *)malloc(total * sizeof(int));
        for (int card = 0; card < total; card++) {
            dp[sum][card] = INF(total);
        }
    }

    dp[0][0] = -1;
/*
    for (int i = 1; i < total; i++) {
        printf("loop1");
        for (int card = total - 2; card >= 0; card--) {
            printf("loop2");
            for (int sum = m; sum >= S[i]; sum--) {


                printf("loop3");
                if (dp[sum - S[i]][card] != INF(total)) {
                    if (dp[sum][card+1] == INF(total))
                        dp[sum][card+1] = i;
                        
                }
            }
        }
    }
*/

    for (int i = 1; i < total; i++) {
        for (int card = total - 2; card >= 0; card--) {
            for (int sum = m; sum >= S[i]; sum--) {
                if (dp[sum - S[i]][card] != INF(total)) {
                    if (dp[sum][card+1] == INF(total))
                        dp[sum][card+1] = i;
                }
            }
        }
    }
    
    printf("   i   card  C\n");
    printf("-----------------\n");
    for (int sum = 0; sum <= m; sum++) {
        for (int card = 1; card < total; card++) {
            printf("%4d  %4d  %4d\n", sum, card, dp[sum][card]);
        }
    }
    
    for (int card = 1; card < total; card++) {
        if (dp[m][card] == INF(total)) {
            printf("No solution with %d elements\n", card);
        } else {

            int *solution = (int *)malloc(card * sizeof(int));
            int currentSum = m;
            int currentCard = card;
            int solutionIndex = card - 1;
            while (currentCard > 0) {
                int idx = dp[currentSum][currentCard];
                solution[solutionIndex--] = idx;  
                currentSum -= S[idx];
                currentCard--;
            }


            //print the solution
            printf("Solution with %d elements\n", card);
            printf("  i   S\n");
            printf("-------\n");
            for (int k = card - 1; k >= 0; k--) {
                int idx = solution[k];
                printf("%3d  %3d\n", idx, S[idx]);
                //printf("test");
            }
            free(solution);
        }
    }
    
    // Free allocated memory
    for (int sum = 0; sum <= m; sum++) {
        free(dp[sum]);
    }
    free(dp);
    free(S);
    
    return 0;
}
