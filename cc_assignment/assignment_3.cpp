#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>
using namespace std;

/* -------------------- SELECTION SORT -------------------- */
void selectionSort() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements:\n";
    for(int i = 0; i < n; i++)
        cin >> arr[i];

    for(int i = 0; i < n-1; i++) {
        int minIndex = i;
        for(int j = i+1; j < n; j++) {
            if(arr[j] < arr[minIndex])
                minIndex = j;
        }
        swap(arr[i], arr[minIndex]);
    }

    cout << "Sorted Array:\n";
    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

/* -------------------- JOB SCHEDULING -------------------- */
struct Job {
    int id, deadline, profit;
};

bool compareJob(Job a, Job b) {
    return a.profit > b.profit;
}




#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Job {
    int id, deadline, profit;
};

// Comparator: sort by profit descending
bool cmp(Job a, Job b) {
    return a.profit > b.profit;
}

void jobScheduling(vector<Job> &jobs) {
    int n = jobs.size();

    // Step 1: Sort by profit
    sort(jobs.begin(), jobs.end(), cmp);

    // Find max deadline
    int maxDeadline = 0;
    for (auto job : jobs)
        maxDeadline = max(maxDeadline, job.deadline);

    // Create slots
    vector<int> slot(maxDeadline + 1, -1);

    int totalProfit = 0;

    // Step 2: Assign jobs
    for (auto job : jobs) {
        for (int j = job.deadline; j > 0; j--) {
            if (slot[j] == -1) {
                slot[j] = job.id;
                totalProfit += job.profit;
                break;
            }
        }
    }

    // Output
    cout << "Jobs done: ";
    for (int i = 1; i <= maxDeadline; i++) {
        if (slot[i] != -1)
            cout << slot[i] << " ";
    }
    cout << "\nTotal Profit: " << totalProfit << endl;
}

int main() {
    vector<Job> jobs = {
        {1, 2, 100},
        {2, 1, 50},
        {3, 2, 10},
        {4, 1, 20},
        {5, 3, 30}
    };

    jobScheduling(jobs);

    return 0;
}







void jobScheduling() {
    int n;
    cout << "Enter number of jobs: ";
    cin >> n;

    vector<Job> jobs(n);
    cout << "Enter job details (id deadline profit):\n";
    for(int i = 0; i < n; i++)
        cin >> jobs[i].id >> jobs[i].deadline >> jobs[i].profit;

    sort(jobs.begin(), jobs.end(), compareJob);

    int maxDeadline = 0;
    for(int i = 0; i < n; i++)
        maxDeadline = max(maxDeadline, jobs[i].deadline);

    vector<int> slot(maxDeadline, -1);
    int totalProfit = 0;

    for(int i = 0; i < n; i++) {
        for(int j = jobs[i].deadline - 1; j >= 0; j--) {
            if(slot[j] == -1) {
                slot[j] = jobs[i].id;
                totalProfit += jobs[i].profit;
                break;
            }
        }
    }

    cout << "Selected Jobs: ";
    for(int i = 0; i < maxDeadline; i++)
        if(slot[i] != -1)
            cout << slot[i] << " ";

    cout << "\nTotal Profit: " << totalProfit << endl;
}

/* -------------------- KRUSKAL MST -------------------- */
struct Edge {
    int u, v, weight;
};

bool compareEdge(Edge a, Edge b) {
    return a.weight < b.weight;
}

int findParent(int node, vector<int>& parent) {
    if(parent[node] == node)
        return node;
    return parent[node] = findParent(parent[node], parent);
}

void unionSet(int u, int v, vector<int>& parent) {
    parent[u] = v;
}

void kruskal() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<Edge> edges(E);
    cout << "Enter edges (u v weight):\n";
    for(int i = 0; i < E; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;

    sort(edges.begin(), edges.end(), compareEdge);

    vector<int> parent(V);
    for(int i = 0; i < V; i++)
        parent[i] = i;

    int totalCost = 0;
    cout << "Edges in MST:\n";

    for(int i = 0; i < E; i++) {
        int u = findParent(edges[i].u, parent);
        int v = findParent(edges[i].v, parent);

        if(u != v) {
            cout << edges[i].u << " - " << edges[i].v 
                 << " : " << edges[i].weight << endl;
            totalCost += edges[i].weight;
            unionSet(u, v, parent);
        }
    }

    cout << "Total MST Cost: " << totalCost << endl;
}

/* -------------------- DIJKSTRA (LINK STATE) -------------------- */
void dijkstra() {
    int V;
    cout << "Enter number of routers (vertices): ";
    cin >> V;

    vector<vector<int>> graph(V, vector<int>(V));
    cout << "Enter adjacency matrix (0 if no link):\n";
    for(int i = 0; i < V; i++)
        for(int j = 0; j < V; j++)
            cin >> graph[i][j];

    int src;
    cout << "Enter source router: ";
    cin >> src;

    vector<int> dist(V, INT_MAX);
    vector<bool> visited(V, false);
    dist[src] = 0;

    for(int count = 0; count < V-1; count++) {
        int u = -1, minDist = INT_MAX;
        for(int i = 0; i < V; i++) {
            if(!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if(u == -1) break;

        visited[u] = true;

        for(int v = 0; v < V; v++) {
            if(graph[u][v] && !visited[v] &&
               dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "Shortest distances from Router " << src << ":\n";
    for(int i = 0; i < V; i++)
        cout << "To Router " << i << " cost = " << dist[i] << endl;
}

/* -------------------- MAIN MENU -------------------- */
int main() {
    int choice;

    do {
        cout << "\n----- GREEDY ALGORITHMS MENU -----\n";
        cout << "1. Selection Sort\n";
        cout << "2. Job Scheduling\n";
        cout << "3. Kruskal's MST\n";
        cout << "4. Dijkstra (Link-State Routing)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: selectionSort(); break;
            case 2: jobScheduling(); break;
            case 3: kruskal(); break;
            case 4: dijkstra(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while(choice != 5);

    return 0;
}
