// Gabriel Wynne, 1002184660

// To run on Linux-based Omega
//
// gcc -o lab4 driver.c bst.c -std=c99 -Wall
//
// ./lab4 < bst.a.dat > bst.a.out
// ./lab4 < bst.b.dat > bst.b.out
// ./lab4 < bst.c.dat > bst.c.out

#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

int main()
{
    int op, key, rank;
    Item pt;

    STinit();            // Initialize binary search tree
    STverifyProperties(); // Audit the tree

    scanf("%d", &op);
    while (op)
    {
        switch (op)
        {
            // Inserts key into the bst if its not already present
            case 1:
                scanf("%d", &key);
                pt = STsearch(key);
                if (pt == NULLitem)
                {
                    STinsert(key);
                    printf("1 %d successfully inserted\n", key);
                }
                else
                    printf("1 %d duplicate key\n", key);
                break;
            // finds and prints the rank of a given key in the bst    
            case 2:
                scanf("%d", &key);
                printf("2 %d\n", key);
                rank = STinvSelect(key);
                if (rank == (-1))
                    printf("Key %d is not in tree\n", key);
                else
                    printf("Key %d has rank %d\n", key, rank);
                break;
            // finds and prints the key at a given rank in the bst
            case 3:
                scanf("%d", &rank);
                printf("3 %d\n", rank);
                pt = STselect(rank);
                if (pt == NULLitem)
                    printf("Bad rank\n");
                else
                    printf("Rank %d has key %d\n", rank, key(pt));
                break;
            // prints the current structure of the bst
            case 4:
                printf("4\n");
                STprintTree();
                break;
            // verifies that the bst properties hold
            case 5:
                printf("5\n");
                STverifyProperties();
                printf("clean\n");
                break;
            default:
                printf("Bad operation %d\n", op);
        }
        scanf("%d", &op);
    }
    printf("0\n");
    return 0;
}
