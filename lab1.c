// Gabriel Wynne, 1002184660

// To run on linux based Omega
//
// gcc -o lab1 lab1.c
//
// ./lab1 < lab1a.dat > lab1a.out
// ./lab1 < lab1b.dat > lab1b.out

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value; //value of the integers
    int index; //value of the index position of the original array
} IndexedValue;

//typedef struct {
    //int temp1;
    //int index_value;
//} temp;

// Compare function for sorting by index (ascending order)
int compare_index(const void *a, const void *b) {
    IndexedValue *first_pair = (IndexedValue *)a;
    IndexedValue *second_pair = (IndexedValue *)b;
    return first_pair->index - second_pair->index;
}

int main() {
    // Input
    int n;
    //printf("Please enter the amount of elements in the array you would like: ");
    scanf("%d", &n); 
    IndexedValue arr[n];

    // a. Array of pairs
    for (int i = 0; i < n; i++) {
        //printf("Please enter element %d for the array", i+1);
        scanf("%d", &arr[i].value);
        arr[i].index = i;
    }

    // b. After sorting, removing the duplicates but keeping the same order as they were inputed
    int unique_count = 0;
    IndexedValue unique_arr[n];  // This is a temporary array to store unique elements
    for (int i = 0; i < n; i++) {
        int is_duplicate = 0;
        // Check if value already exists in the unique_arr
        for (int j = 0; j < unique_count; j++) {
            if (arr[i].value == unique_arr[j].value) {
                is_duplicate = 1;
                break;
            }
        }
        if (!is_duplicate) {
            unique_arr[unique_count] = arr[i];  // Add unique element
            unique_count++;
        }
    }

    // c. Remove extras, then sort by their original index
    qsort(unique_arr, unique_count, sizeof(IndexedValue), compare_index);

    // d. Output the results
    printf("%d\n", unique_count);
    for (int i = 0; i < unique_count; i++) {
        printf("%d\n", unique_arr[i].value);
    }
    return 0;
}
