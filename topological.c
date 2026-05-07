#include <stdio.h>

#define MAX 20

int main() {
    int n, i, j;
    int adj[MAX][MAX];
    int indegree[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;
    int topo[MAX], k = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    /* Calculate indegree of each vertex */
    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            if(adj[i][j] == 1) {
                indegree[j]++;
            }
        }
    }

    /* Insert all vertices with indegree 0 into queue */
    for(i = 0; i < n; i++) {
        if(indegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    /* Source Removal Method */
    while(front < rear) {
        int v = queue[front++];
        topo[k++] = v;

        for(j = 0; j < n; j++) {
            if(adj[v][j] == 1) {
                indegree[j]--;

                if(indegree[j] == 0) {
                    queue[rear++] = j;
                }
            }
        }
    }

    /* Check for cycle */
    if(k != n) {
        printf("Topological ordering is not possible (Graph contains a cycle).\n");
    } else {
        printf("Topological Ordering:\n");
        for(i = 0; i < n; i++) {
            printf("%d ", topo[i]);
        }
    }

    return 0;
}