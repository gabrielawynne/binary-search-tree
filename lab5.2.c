// Gabriel Wynne, 1002184660

// To run on Linux-based Omega
//
// gcc -std=c99 -Wall -lm -o lab5 lab5.c
//
// ./lab5 < lab5.a.dat > lab5.a.out
// ./lab5 < lab5.b.dat > lab5.b.out
// ./lab5 < lab5.c.dat > lab5.c.out

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    int u, v; // the endpoints
    double w; // this will be the distance between u and v
} Edge;

int *parent, *sz;

int findRoot(int x) {
    if (parent[x] != x)
        parent[x] = findRoot(parent[x]);
    return parent[x];
}

// Uunion by its size
void unite(int a, int b) {
    if (sz[a] < sz[b]) {
        parent[a] = b;
        sz[b] += sz[a];
    } else {
        parent[b] = a;
        sz[a] += sz[b];
    }
}

// qsort comparing
int cmpEdge(const void *A, const void *B) {
    double diff = ((Edge*)A)->w - ((Edge*)B)->w;
    return (diff < 0 ? -1 : diff > 0);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    Point *pts = malloc(n * sizeof(Point));
    parent = malloc(n * sizeof(int));
    sz     = malloc(n * sizeof(int));

    // read and repeat the points
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &pts[i].x, &pts[i].y);
        printf("%d %d %d\n", i, pts[i].x, pts[i].y);
    }

    // build the edges
    int m = n*(n-1)/2;
    Edge *E = malloc(m * sizeof(Edge));
    int idx = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            double dx = pts[i].x - pts[j].x;
            double dy = pts[i].y - pts[j].y;
            E[idx].u = i;
            E[idx].v = j;
            E[idx].w = sqrt(dx*dx + dy*dy);
            idx++;
        }
    }

    // sort the edges by their weight
    qsort(E, m, sizeof(Edge), cmpEdge);

    for (int i = 0; i < n; i++) {
        parent[i] = i;
        sz[i]     = 1;
    }

    // implementation of kruskals algorithm
    int used = 0;
    double total = 0.0;
    for (int i = 0; i < m && used < n-1; i++) {
        int ru = findRoot(E[i].u);
        int rv = findRoot(E[i].v);
        if (ru != rv) {
            unite(ru, rv);
            total += E[i].w;
            printf("%d %d %7.3f included\n",
                   E[i].u, E[i].v, E[i].w);
            used++;
        } else {
            printf("%d %d %7.3f discarded\n",
                   E[i].u, E[i].v, E[i].w);
        }
    }

    printf("Sum of weights of spanning edges     %.3f\n", total);

    free(pts);
    free(E);
    free(parent);
    free(sz);
    return 0;
}
