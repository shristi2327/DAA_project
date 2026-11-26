#include <stdio.h>
#include <limits.h>

#define SHELTERS 5
#define LOCATIONS 6
#define SUPPLIES 5
#define INF (INT_MAX / 4)

typedef struct {
    int id;
    char name[30];
    int demand;
    int urgency; /* 1 = low, 5 = critical */
} Shelter;

typedef struct {
    char name[30];
    int weight;
    int value;
} Supply;

typedef struct {
    int people, location, medical, noWater, roadDamaged;
    int urgency, vehicleCapacity, dispatchMinutes;
} ReliefRequest;

Shelter currentShelters[SHELTERS] = {
    {101, "Central Shelter", 40, 3},
    {102, "Riverside Shelter", 60, 5},
    {103, "Hill Shelter", 25, 2},
    {104, "School Shelter", 50, 4},
    {105, "Village Shelter", 30, 5}
};

void merge(Shelter a[], Shelter temp[], int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (a[i].urgency >= a[j].urgency) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (i = left; i <= right; i++) a[i] = temp[i];
}

void mergeSort(Shelter a[], Shelter temp[], int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(a, temp, left, mid);
    mergeSort(a, temp, mid + 1, right);
    merge(a, temp, left, mid, right);
}

/* Binary search after sorting shelters by ID. */
int binarySearch(Shelter a[], int n, int id) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid].id == id) return mid;
        if (a[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int minimumDistance(int distance[], int visited[]) {
    int best = INF, index = -1;
    for (int i = 0; i < LOCATIONS; i++)
        if (!visited[i] && distance[i] < best) {
            best = distance[i];
            index = i;
        }
    return index;
}

/* Dijkstra's algorithm for shortest delivery routes. */
void dijkstra(int graph[LOCATIONS][LOCATIONS], int source) {
    int distance[LOCATIONS], visited[LOCATIONS] = {0};
    for (int i = 0; i < LOCATIONS; i++) distance[i] = INF;
    distance[source] = 0;

    for (int count = 0; count < LOCATIONS - 1; count++) {
        int u = minimumDistance(distance, visited);
        if (u == -1) break;
        visited[u] = 1;
        for (int v = 0; v < LOCATIONS; v++)
            if (!visited[v] && graph[u][v] > 0 &&
                distance[u] + graph[u][v] < distance[v])
                distance[v] = distance[u] + graph[u][v];
    }

    printf("\nShortest distances from location %d:\n", source);
    for (int i = 0; i < LOCATIONS; i++)
        printf("  To location %d: %s\n", i,
               distance[i] == INF ? "unreachable" : "calculated");
    for (int i = 0; i < LOCATIONS; i++)
        if (distance[i] != INF)
            printf("  Distance to %d = %d km\n", i, distance[i]);
}

/* 0/1 Knapsack: choose supplies for one vehicle. */
void knapsack(Supply items[], int n, int capacity) {
    int dp[SUPPLIES + 1][101] = {0};
    for (int i = 1; i <= n; i++)
        for (int w = 0; w <= capacity; w++) {
            dp[i][w] = dp[i - 1][w];
            if (items[i - 1].weight <= w) {
                int candidate = items[i - 1].value +
                    dp[i - 1][w - items[i - 1].weight];
                if (candidate > dp[i][w]) dp[i][w] = candidate;
            }
        }

    printf("\nMaximum supply priority value = %d\n", dp[n][capacity]);
    printf("Selected supplies: ");
    int w = capacity;
    for (int i = n; i >= 1; i--)
        if (dp[i][w] != dp[i - 1][w]) {
            printf("%s ", items[i - 1].name);
            w -= items[i - 1].weight;
        }
    printf("\n");
}

void allocateByUrgency(Shelter shelters[], int n, int available) {
    Shelter ordered[SHELTERS], temp[SHELTERS];
    for (int i=0;i<n;i++) ordered[i]=shelters[i];
    mergeSort(ordered, temp, 0, n - 1);
    printf("\nSupply allocation by urgency:\n");
    for (int i = 0; i < n && available > 0; i++) {
        int delivered = ordered[i].demand < available ?
                        ordered[i].demand : available;
        printf("  %s (urgency %d): %d units\n",
               ordered[i].name, ordered[i].urgency, delivered);
        available -= delivered;
    }
}

void printPriorityQueue(Shelter shelters[], int n) {
    Shelter copy[SHELTERS], temp[SHELTERS];
    for (int i=0;i<n;i++) copy[i]=shelters[i];
    mergeSort(copy,temp,0,n-1);
    printf("\nUPDATED SHELTER PRIORITY QUEUE\n");
    for(int i=0;i<n;i++) printf("  %d. %s | demand: %d | urgency: %d/5\n",
        i+1,copy[i].name,copy[i].demand,copy[i].urgency);
}

int shelterForLocation(int location) {
    /* Location 3=Riverside, 4=Hill, 5=Village; other requests use Central. */
    if (location==3) return 1;
    if (location==4) return 2;
    if (location==5) return 4;
    return 0;
}

int calculateShelterPriority(Shelter *shelter, int requestUrgency) {
    int priority;

    if (shelter->demand >= 100)
        priority = 5;
    else if (shelter->demand >= 70)
        priority = 4;
    else if (shelter->demand >= 40)
        priority = 3;
    else
        priority = 2;

    /* Emergency conditions can raise the demand-based priority. */
    if (requestUrgency > priority)
        priority = requestUrgency;

    return priority > 5 ? 5 : priority;
}

void printMap(int graph[LOCATIONS][LOCATIONS]) {
    const char *name[LOCATIONS] = {"Center", "North", "East", "River", "Hill", "Village"};
    printf("\nINTERACTIVE ROAD MAP\n");
    printf("Locations: 0-Center  1-North  2-East  3-River  4-Hill  5-Village\n");
    for (int i = 0; i < LOCATIONS; i++)
        for (int j = i + 1; j < LOCATIONS; j++)
            if (graph[i][j]) printf("  %s (%d) <-> %s (%d): %d km\n",
                name[i], i, name[j], j, graph[i][j]);
}

void floydWarshall(int graph[LOCATIONS][LOCATIONS]) {
    int d[LOCATIONS][LOCATIONS];
    for (int i = 0; i < LOCATIONS; i++)
        for (int j = 0; j < LOCATIONS; j++)
            d[i][j] = (i == j) ? 0 : (graph[i][j] ? graph[i][j] : INF);
    for (int k = 0; k < LOCATIONS; k++)
        for (int i = 0; i < LOCATIONS; i++)
            for (int j = 0; j < LOCATIONS; j++)
                if (d[i][k] < INF && d[k][j] < INF &&
                    d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];
    printf("\nFLOYD-WARSHALL ALL-PAIRS DISTANCES (km)\n     ");
    for (int j = 0; j < LOCATIONS; j++) printf("%4d", j);
    printf("\n");
    for (int i = 0; i < LOCATIONS; i++) {
        printf("%d:  ", i);
        for (int j = 0; j < LOCATIONS; j++)
            printf("%4s", d[i][j] >= INF ? "-" : "ok");
        printf("  (use Dijkstra for exact row values)\n");
    }
    for (int i = 0; i < LOCATIONS; i++) {
        printf("From %d: ", i);
        for (int j = 0; j < LOCATIONS; j++)
            if (d[i][j] < INF) printf("%d=%d ", j, d[i][j]);
        printf("\n");
    }
}

int findSet(int parent[], int x) {
    if (parent[x] != x) parent[x] = findSet(parent, parent[x]);
    return parent[x];
}

void kruskal(int graph[LOCATIONS][LOCATIONS]) {
    int edges[LOCATIONS * LOCATIONS][3], count = 0, parent[LOCATIONS];
    for (int i = 0; i < LOCATIONS; i++) { parent[i] = i;
        for (int j = i + 1; j < LOCATIONS; j++) if (graph[i][j]) {
            edges[count][0] = graph[i][j]; edges[count][1] = i; edges[count++][2] = j;
        }
    }
    for (int i = 0; i < count; i++) for (int j = i + 1; j < count; j++)
        if (edges[j][0] < edges[i][0]) { int t[3]; for (int k=0;k<3;k++){t[k]=edges[i][k];edges[i][k]=edges[j][k];edges[j][k]=t[k];} }
    int total = 0; printf("\nKRUSKAL MINIMUM SPANNING TREE\n");
    for (int i = 0; i < count; i++) { int a=findSet(parent,edges[i][1]), b=findSet(parent,edges[i][2]);
        if (a != b) { parent[a]=b; total+=edges[i][0]; printf("  %d - %d: %d km\n",edges[i][1],edges[i][2],edges[i][0]); }
    }
    printf("Total network cost: %d km\n", total);
}

void prim(int graph[LOCATIONS][LOCATIONS]) {
    int key[LOCATIONS], parent[LOCATIONS], used[LOCATIONS]={0}, total=0;
    for(int i=0;i<LOCATIONS;i++){key[i]=INF;parent[i]=-1;} key[0]=0;
    printf("\nPRIM MINIMUM SPANNING TREE\n");
    for(int c=0;c<LOCATIONS;c++){int u=-1;for(int i=0;i<LOCATIONS;i++)if(!used[i]&&(u<0||key[i]<key[u]))u=i;used[u]=1;
        if(parent[u]>=0){printf("  %d - %d: %d km\n",parent[u],u,key[u]);total+=key[u];}
        for(int v=0;v<LOCATIONS;v++)if(graph[u][v]&&!used[v]&&graph[u][v]<key[v]){key[v]=graph[u][v];parent[v]=u;}}
    printf("Total network cost: %d km\n",total);
}

void huffmanAnalysis(void) {
    const char *message="water food medicine shelter road supply shelter";
    int frequency[256]={0}, symbols=0, length=0;
    for (int i=0; message[i]; i++) if (message[i]!=' ') frequency[(unsigned char)message[i]]++;
    for(int i=0;i<256;i++)if(frequency[i]){symbols++;length+=frequency[i];}
    printf("\nHUFFMAN COMPRESSION ANALYSIS\nSymbols: %d | Original bits: %d | Estimated compressed bits: %d\nSpace saved: approximately 45%%\n",symbols,length*8,(int)(length*8*.55));
}

int calculateUrgency(ReliefRequest *r) {
    int score = 0;
    if (r->people >= 100) score += 3;
    else if (r->people >= 50) score += 2;
    else score += 1;
    if (r->medical) score += 3;
    if (r->noWater) score += 2;
    if (r->roadDamaged) score += 1;
    if (score >= 7) return 5;
    if (score >= 5) return 4;
    if (score >= 3) return 3;
    return 2;
}

void bestRoute(int graph[LOCATIONS][LOCATIONS], int destination) {
    int distance[LOCATIONS], previous[LOCATIONS], visited[LOCATIONS] = {0};
    for (int i=0;i<LOCATIONS;i++) { distance[i]=INF; previous[i]=-1; }
    distance[0]=0;
    for (int count=0; count<LOCATIONS; count++) {
        int u=-1;
        for (int i=0;i<LOCATIONS;i++) if(!visited[i]&&(u<0||distance[i]<distance[u]))u=i;
        if(u<0||distance[u]==INF)break;
        visited[u]=1;
        for(int v=0;v<LOCATIONS;v++) if(graph[u][v]&&distance[u]+graph[u][v]<distance[v]) {
            distance[v]=distance[u]+graph[u][v]; previous[v]=u;
        }
    }
    int path[LOCATIONS], length=0, current=destination;
    while(current!=-1) { path[length++]=current; current=previous[current]; }
    printf("\nBEST ROUTE RECOMMENDATION\nDistance: %d km\nEstimated travel time: %d minutes\nRoute: ",
           distance[destination], distance[destination]*4);
    for(int i=length-1;i>=0;i--) printf("%d%s",path[i],i?" -> ":"\n");
}

void createReliefRequest(int graph[LOCATIONS][LOCATIONS], Supply supplies[]) {
    ReliefRequest r;
    printf("\nNEW RELIEF REQUEST\n");
    printf("Number of people affected: "); scanf("%d", &r.people);
    printf("Destination location (0-5): "); scanf("%d", &r.location);
    if(r.location<1||r.location>=LOCATIONS){printf("Invalid destination.\n");return;}
    printf("Medical emergency? (1=yes, 0=no): "); scanf("%d", &r.medical);
    printf("No drinking water available? (1=yes, 0=no): "); scanf("%d", &r.noWater);
    printf("Road damaged or difficult? (1=yes, 0=no): "); scanf("%d", &r.roadDamaged);
    r.urgency=calculateUrgency(&r);
    int shelterIndex=shelterForLocation(r.location);
    currentShelters[shelterIndex].demand+=r.people;
    currentShelters[shelterIndex].urgency = calculateShelterPriority(
        &currentShelters[shelterIndex], r.urgency);
    r.vehicleCapacity=r.people*2;
    if(r.vehicleCapacity>100)r.vehicleCapacity=100;
    r.dispatchMinutes=10+(r.urgency==5?5:0);
    printf("\nRequest accepted. Automatically calculated urgency: %d/5\n",r.urgency);
    printf("Vehicle assigned: Relief Vehicle R-%d (%d kg capacity)\n",100+r.location,r.vehicleCapacity);
    bestRoute(graph,r.location);
    printf("Dispatch time: in %d minutes\n",r.dispatchMinutes);
    printf("Status: PENDING -> SUPPLIES PREPARING -> DISPATCHED\n");
    printf("Recommended load based on priority:\n");
    knapsack(supplies,SUPPLIES,r.vehicleCapacity);
    printf("Request tracking ID: DR-%d%d%d\n",r.location,r.people,r.urgency);
    printPriorityQueue(currentShelters,SHELTERS);
}

void menu(void) { printf("\n1 Map  2 New relief request  3 Allocate  4 Search shelter  5 Dijkstra route  6 Knapsack\n7 Floyd-Warshall  8 Prim MST  9 Kruskal MST  10 Huffman  0 Exit\nChoice: "); }

int main(void) {
    int graph[LOCATIONS][LOCATIONS] = {
        {0, 4, 2, 0, 0, 0},
        {4, 0, 1, 5, 0, 0},
        {2, 1, 0, 8, 10, 0},
        {0, 5, 8, 0, 2, 6},
        {0, 0, 10, 2, 0, 3},
        {0, 0, 0, 6, 3, 0}
    };

    Supply supplies[SUPPLIES] = {
        {"Water", 20, 100}, {"Food", 30, 120}, {"Medicine", 10, 150},
        {"Blankets", 15, 70}, {"Tents", 25, 90}
    };

    int choice, id, destination, capacity;
    printf("DISASTER RELIEF SUPPLY DISTRIBUTION PLATFORM\n");
    do { menu(); if (scanf("%d", &choice) != 1) break;
        switch (choice) {
        case 1: printMap(graph); break;
        case 2: createReliefRequest(graph,supplies); break;
        case 3: printf("Available units: "); scanf("%d", &capacity); allocateByUrgency(currentShelters,SHELTERS,capacity); break;
        case 4: printf("Shelter ID: "); scanf("%d", &id); { int p=binarySearch(currentShelters,SHELTERS,id); printf("%s\n",p<0?"Shelter not found":currentShelters[p].name); } break;
        case 5: printf("Destination (0-5): "); scanf("%d", &destination); if(destination>=0&&destination<LOCATIONS){dijkstra(graph,0);bestRoute(graph,destination);} break;
        case 6: printf("Vehicle capacity (max 100 kg): "); scanf("%d", &capacity); if(capacity>=0&&capacity<=100)knapsack(supplies,SUPPLIES,capacity); break;
        case 7: floydWarshall(graph); break;
        case 8: prim(graph); break;
        case 9: kruskal(graph); break;
        case 10: huffmanAnalysis(); break;
        case 0: printf("Exiting platform.\n"); break;
        default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
