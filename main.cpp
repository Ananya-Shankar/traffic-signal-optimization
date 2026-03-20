#include <iostream>
#include <queue>
#include <vector>
#include <climits>   // <-- ADD THIS
using namespace std;

// ---------------- VEHICLE ----------------
struct Vehicle {
    int id;
    int arrival_time;
    bool is_emergency;

    Vehicle(int i, int t, bool e) {
        id = i;
        arrival_time = t;
        is_emergency = e;
    }
};

// ---------------- COMPARATOR ----------------
struct Compare {
    bool operator()(Vehicle a, Vehicle b) {
        if (a.is_emergency != b.is_emergency)
            return !a.is_emergency;

        return a.arrival_time > b.arrival_time;
    }
};

vector<int> dijkstra(int src, vector<vector<pair<int,int>>> &adj) {
    int n = adj.size();
    vector<int> dist(n, INT_MAX);

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        pair<int,int> temp = pq.top();
        pq.pop();

        int d = temp.first;
        int u = temp.second;

        for (auto &edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;

            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

double run_simulation(bool dynamic_mode) {
    vector<priority_queue<Vehicle, vector<Vehicle>, Compare>> lanes(4);

    int vehicle_id = 1;
    int total_wait_time = 0;
    int total_vehicles = 0;

    for (int t = 0; t < 8; t++) {  // increased time for more load

        // 🔥 HEAVY TRAFFIC ARRIVALS (THIS IS THE KEY CHANGE)

        if (t == 0) {
            lanes[0].push(Vehicle(vehicle_id++, t, false));
            lanes[0].push(Vehicle(vehicle_id++, t, false));
            lanes[1].push(Vehicle(vehicle_id++, t, true));  // emergency
        }

        if (t == 1) {
            lanes[0].push(Vehicle(vehicle_id++, t, false));
            lanes[1].push(Vehicle(vehicle_id++, t, false));
        }

        if (t == 2) {
            lanes[2].push(Vehicle(vehicle_id++, t, false));
            lanes[2].push(Vehicle(vehicle_id++, t, false));
            lanes[0].push(Vehicle(vehicle_id++, t, false));
        }

        if (t == 3) {
            lanes[1].push(Vehicle(vehicle_id++, t, false));
            lanes[1].push(Vehicle(vehicle_id++, t, false));
        }

        if (t == 4) {
            lanes[3].push(Vehicle(vehicle_id++, t, false));
            lanes[3].push(Vehicle(vehicle_id++, t, false));
        }

        // 🚦 Signal logic
        int lane = t % 4;

        int queue_size = lanes[lane].size();
        int limit;

        if (dynamic_mode) {
            limit = 1 + queue_size / 2;  // adaptive
        } else {
            limit = 1;  // fixed system
        }

        int processed = 0;

        while (!lanes[lane].empty() && processed < limit) {
            Vehicle v = lanes[lane].top();
            lanes[lane].pop();

            int wait_time = t - v.arrival_time;
            total_wait_time += wait_time;
            total_vehicles++;

            processed++;
        }
    }

    return (double)total_wait_time / total_vehicles;
}

int total_wait_time = 0;
int total_vehicles = 0;

// ---------------- MAIN ----------------
int main() {

    // 🔥 DIJKSTRA PART (ADD HERE)

    vector<vector<pair<int,int>>> adj(4);

    adj[0].push_back({1, 4});
    adj[0].push_back({2, 1});
    adj[2].push_back({1, 2});
    adj[1].push_back({3, 1});
    adj[2].push_back({3, 5});

    vector<int> dist = dijkstra(0, adj);

    cout << "Shortest distances from node 0:\n";
    for (int i = 0; i < dist.size(); i++) {
        cout << "To " << i << " = " << dist[i] << endl;
    }
    cout << endl;

    // 🔥 YOUR EXISTING SIMULATION

    double fixed_avg = run_simulation(false);
    double dynamic_avg = run_simulation(true);

    cout << "===== COMPARISON =====\n";
    cout << "Fixed Avg Wait: " << fixed_avg << endl;
    cout << "Dynamic Avg Wait: " << dynamic_avg << endl;

    double improvement = ((fixed_avg - dynamic_avg) / fixed_avg) * 100;

    cout << "Improvement: " << improvement << "%" << endl;

    return 0;
}