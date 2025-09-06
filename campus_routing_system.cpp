
#include <bits/stdc++.h>
using namespace std;

class CampusRoutingSystem {
private:
    unordered_map<string, vector<pair<string, int>>> graph;

public:
    void addPath(string u, string v, int w) {
        graph[u].push_back({v, w});
        graph[v].push_back({u, w}); // undirected graph
    }

    void removePath(string u, string v) {
        auto &neighborsU = graph[u];
        neighborsU.erase(remove_if(neighborsU.begin(), neighborsU.end(),
                                   [&](pair<string, int> p) { return p.first == v; }),
                         neighborsU.end());

        auto &neighborsV = graph[v];
        neighborsV.erase(remove_if(neighborsV.begin(), neighborsV.end(),
                                   [&](pair<string, int> p) { return p.first == u; }),
                         neighborsV.end());
    }

    void shortestPath(string src, string dest) {
        unordered_map<string, int> dist;
        unordered_map<string, string> parent;
        for (auto &kv : graph)
            dist[kv.first] = INT_MAX;

        dist[src] = 0;
        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;
        pq.push({0, src});

        while (!pq.empty()) {
            pair<int, string> top = pq.top();
            int d = top.first;
            string u = top.second;
            pq.pop();

            if (d > dist[u])
                continue;

            for (auto &edge : graph[u]) {
                string v = edge.first;
                int w = edge.second;

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[dest] == INT_MAX) {
            cout << "No path from " << src << " to " << dest << endl;
            return;
        }

        cout << "Shortest distance from " << src << " to " << dest << " is " << dist[dest] << endl;
        vector<string> path;
        for (string v = dest; v != src; v = parent[v])
            path.push_back(v);
        path.push_back(src);
        reverse(path.begin(), path.end());

        cout << "Path: ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i != path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }

    void multiDestinationRoute(string src, vector<string> stops) {
        string current = src;
        int totalDist = 0;

        cout << "Multi-destination route starting at " << src << ":" << endl;
        for (string stop : stops) {
            shortestPath(current, stop);
            cout << "------------------------" << endl;
            current = stop;
        }
    }

    void loadFromFile(string filename) {
        ifstream infile(filename);
        string u, v;
        int w;
        while (infile >> u >> v >> w) {
            addPath(u, v, w);
        }
    }
};

int main() {
    CampusRoutingSystem crs;
    crs.loadFromFile("campus_map.txt");

    int choice;
    while (true) {
        cout << "\n--- Campus Routing System Menu ---\n";
        cout << "1. Find Shortest Path\n";
        cout << "2. Add Path\n";
        cout << "3. Remove Path\n";
        cout << "4. Multi-Destination Routing\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string src, dest;
            cout << "Enter source and destination: ";
            cin >> src >> dest;
            crs.shortestPath(src, dest);
        } else if (choice == 2) {
            string u, v;
            int w;
            cout << "Enter u, v and distance: ";
            cin >> u >> v >> w;
            crs.addPath(u, v, w);
        } else if (choice == 3) {
            string u, v;
            cout << "Enter u and v: ";
            cin >> u >> v;
            crs.removePath(u, v);
        } else if (choice == 4) {
            string src;
            int n;
            cout << "Enter source: ";
            cin >> src;
            cout << "Enter number of stops: ";
            cin >> n;
            vector<string> stops(n);
            cout << "Enter stops: ";
            for (int i = 0; i < n; i++) cin >> stops[i];
            crs.multiDestinationRoute(src, stops);
        } else if (choice == 5) {
            break;
        } else {
            cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}
