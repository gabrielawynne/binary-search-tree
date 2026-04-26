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
#include <limits.h>
#include "bst.h"

// Root of the binary search tree
static link root = NULL;

// Special value representing a null item
Item NULLitem = 0;

// Function prototypes for internal helper functions
static link newNode(Item item);
static link insertR(link h, Item item);
static link searchR(link h, Key v);
static link selectR(link h, int k);
static int invSelectR(link h, Key v, int acc);
static int verifyNode(link h, Key min, Key max);
static void printR(link h, int indent);


// Create a new node with given item
static link newNode(Item item)
{
    link x = malloc(sizeof(struct STnode)); // allocate memory for the new node
    if (x == NULL) // check for memory allocation failure
    {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    x->item = item; // Set the item
    x->l = x->r = NULL; // Initialize left and right children to NULL
    x->N = 1; // Set node size to 1
    return x; // Return the new node
}

// initialize the bst
void STinit(void)
{
    root = NULL;
}

Item STsearch(Key v)
{
    link x = searchR(root, v);
    return (x == NULL ? NULLitem : x->item);
}

// recursive search function
static link searchR(link h, Key v)
{
    if (h == NULL) //return null
        return NULL;
    if (eq(v, h->item)) //if found retun the node 
        return h;
    else if (less(v, h->item)) //if smaller search left
        return searchR(h->l, v);
    else //if larger search right
        return searchR(h->r, v);
}

// insert an item into the tree
void STinsert(Item item)
{
    root = insertR(root, item);
}

// recursive insert function
static link insertR(link h, Item item)
{
    if (h == NULL)
        return newNode(item);
    if (less(item, h->item))
    {
        h->l = insertR(h->l, item);
        h->N++;  
    }
    else if (eq(item, h->item))
    {
        return h;
    }
    else
    {
        h->r = insertR(h->r, item);
    }
    return h;
}
//select the k-th smallest item
Item STselect(int k)
{
    link x = selectR(root, k);
    return (x == NULL ? NULLitem : x->item);
}


//recursive select function
static link selectR(link h, int k)
{
    if (h == NULL)
        return NULL;
    int leftCount = h->N - 1;
    
    if (k == leftCount + 1)
        return h;
    else if (k <= leftCount)
        return selectR(h->l, k);
    else
        return selectR(h->r, k - leftCount - 1);
}

//return the rank of a key in the tree
int STinvSelect(Key v)
{
    return invSelectR(root, v, 0);
}

//recursive function to find the rank of a key
static int invSelectR(link h, Key v, int acc)
{
    if (h == NULL)
        return -1;
    if (eq(v, h->item))
        return acc + h->N;
    else if (less(v, h->item))
        return invSelectR(h->l, v, acc);
    else
        return invSelectR(h->r, v, acc + h->N);
}

//print the tree in a readable format
static void printR(link h, int indent)
{
    if (h == NULL)
        return;
    printR(h->r, indent + 6);
    printf("%*s%d %d\n", indent, "", h->item, h->N);
    printR(h->l, indent + 6);
}
//print the entire tree starting from the root
void STprintTree(void)
{
    printR(root, 0);
}

//verify that the bst properties are valid
void STverifyProperties(void)
{
    if (verifyNode(root, INT_MIN, INT_MAX) < 0)
    {
        fprintf(stderr, "BST invariant violated\n");
        exit(0);
    }
}

//recursive function to verify bst properties
static int verifyNode(link h, Key min, Key max)
{
    if (h == NULL)
        return 0;
    if (!(min < h->item && h->item < max))
    {
        fprintf(stderr, "Error: BST invariant violated at key %d\n", h->item);
        exit(0);
    }
    int leftCount = verifyNode(h->l, min, h->item);
    int rightCount = verifyNode(h->r, h->item, max);
    int computedRank = leftCount + 1;
    if (h->N != computedRank)
    {
        fprintf(stderr, "Error: node key %d has stored rank %d, computed rank %d\n", h->item, h->N, computedRank);
        exit(0);
    }
    return leftCount + rightCount + 1;
}
