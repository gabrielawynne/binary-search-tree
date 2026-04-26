// Gabriel Wynne, 1002184660

// To run on Linux-based Omega
//
// gcc -o lab2 lab2.c
//
// ./lab2 < lab2a.dat > lab2a.out
// ./lab2 < lab2b.dat > lab2b.out

#include <stdio.h>
#include <stdlib.h>

int *keys;  // Array to store the input numbers
int *link;  // Array to store the "next" pointer for each element

// Merge two sorted lists, returning the top index of the merged list
int mergeLists(int left, int right) {
    int top, bottom;
    
    // Pick the starting element
    if (keys[left] <= keys[right]) {
        top = left;
        left = link[left];
    } else {
        top = right;
        right = link[right];
    }
    bottom = top;
    
    // Merge the two lists until one of them is empty
    while (left != -1 && right != -1) {
        if (keys[left] <= keys[right]) {
            link[bottom] = left;
            bottom = left;
            left = link[left];
        } else {
            link[bottom] = right;
            bottom = right;
            right = link[right];
        }
    }
    
    // Append the rest of the list that is not empty
    if (left != -1) {
        link[bottom] = left;
    } else {
        link[bottom] = right;
    }
    return top;
}

// Recursively sort the list using merge sort.
int mergeSort(int start, int count) {
    if (count == 1) {
        link[start] = -1;  // End of list marker
        return start;
    }
    
    int middle = count / 2;
    int leftHead = mergeSort(start, middle);
    int rightHead = mergeSort(start + middle, count - middle);
    
    return mergeLists(leftHead, rightHead);
}

int main(void) {
    int n;
    int i;
    
    // Readtotal number of elements
    if (scanf("%d", &n) != 1) {
        fprintf(stderr, "Error reading number of elements.\n");
        return 1;
    }
    
    // Allocate memory for keys and link arrays
    keys = (int *)malloc(n * sizeof(int));
    link = (int *)malloc(n * sizeof(int));
    if (keys == NULL || link == NULL) {
        fprintf(stderr, "Allocation error\n");
        return 1;
    }
    
    // Read  keys and initialize each link to -1
    for (i = 0; i < n; i++) {
        if (scanf("%d", &keys[i]) != 1) {
            fprintf(stderr, "Error reading key %d.\n", i);
            free(keys);
            free(link);
            return 1;
        }
        link[i] = -1;  // Set link to -1 for single-element list
    }
    
    // Sort the list and get the top index of the sorted linked list
    int top = mergeSort(0, n);
    
    // Print the top index and then each element with its key and link value
    printf("First element is at subscript %d\n", top);
    for (i = 0; i < n; i++) {
        printf("%d %d %d\n", i, keys[i], link[i]);
        //printf("working");
    }
    
    //free(keys);
    //free(link);
    
    free(keys);
    free(link);
    return 0;
}
