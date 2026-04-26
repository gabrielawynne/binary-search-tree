// driver.c
// Driver for unbalanced binary search tree with subtree root ranks.
// Compilation command used on OMEGA: gcc -o driver driver.c bst.c

#include <stdlib.h>
#include <stdio.h>
#include "bst.h"  // Use the provided bst.h file

int main()
{
    int op, key_val, rank;
    Item pt;  // Note: Item is typedef'd to int in bst.h

    // Initialize binary search tree (with the sentinel)
    STinit();  
    STverifyProperties();   // Optional: verifies initially that the tree is “clean”

    scanf("%d", &op);
    while (op)
    {
        switch (op)
        {
            case 1:  // Insert key x if not already present.
                scanf("%d", &key_val);
                pt = STsearch(key_val);
                if (pt == NULLitem)
                {
                    STinsert(key_val);
                    // STinsert is expected to update the N field (subtree root rank)
                    printf("1 %d successfully inserted\n", key_val);
                }
                else
                    printf("1 %d duplicate key\n", key_val);
                break;
            case 2:  // Find the rank (number of keys <= x) of key x.
                scanf("%d", &key_val);
                printf("2 %d\n", key_val);
                rank = STinvSelect(key_val);
                if (rank == -1)
                    printf("Key %d is not in tree\n", key_val);
                else
                    printf("Key %d has rank %d\n", key_val, rank);
                break;
            case 3:  // Find the key with rank k.
                scanf("%d", &rank);
                printf("3 %d\n", rank);
                pt = STselect(rank);
                if (pt == NULLitem)
                    printf("Bad rank\n");
                else
                    // Instead of using key(pt), we directly print pt
                    printf("Rank %d has key %d\n", rank, pt);
                break;
            case 4:  // Print the tree.
                printf("4\n");
                STprintTree();
                break;
            case 5:  // Audit: check each node's stored subtree root rank.
                printf("5\n");
                STverifyProperties();
                printf("clean\n");
                break;
            default:
                printf("Bad operation %d\n", op);
        }
        // Read the next operation.
        scanf("%d", &op);
    }
    printf("0\n");
    return 0;
}
