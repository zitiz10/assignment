#include <bits/stdc++.h>
using namespace std;

class Graph {
public:
    int V;
    vector<vector<pair<int,int>>> adj;

    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v, int cost=1) {
        adj[u].push_back({v, cost});
        adj[v].push_back({u, cost});
    }

    void BFS(int start) {
        vector<bool> visited(V,false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        while(!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";
            for(auto &p : adj[u]) {
                int v = p.first;
                if(!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        cout << endl;
    }

    void DFSUtil(int u, vector<bool>& visited) {
        visited[u] = true;
        cout << u << " ";
        for(auto &p : adj[u]) {
            int v = p.first;
            if(!visited[v])
                DFSUtil(v, visited);
        }
    }

    void DFS(int start) {
        vector<bool> visited(V,false);
        DFSUtil(start, visited);
        cout << endl;
    }

    bool DLSUtil(int u, int goal, int depth, vector<bool>& visited) {
        if(u == goal) {
            cout << u << " ";
            return true;
        }
        if(depth <= 0)
            return false;
        visited[u] = true;
        cout << u << " ";
        for(auto &p : adj[u]) {
            int v = p.first;
            if(!visited[v]) {
                if(DLSUtil(v, goal, depth-1, visited))
                    return true;
            }
        }
        return false;
    }

    void DLS(int start, int goal, int depth) {
        vector<bool> visited(V,false);
        DLSUtil(start, goal, depth, visited);
        cout << endl;
    }

    void IDDFS(int start, int goal, int maxDepth) {
        for(int d = 0; d <= maxDepth; d++) {
            vector<bool> visited(V,false);
            if(DLSUtil(start, goal, d, visited))
                break;
        }
        cout << endl;
    }

    void UCS(int start) {
        vector<int> dist(V, INT_MAX);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[start] = 0;
        pq.push({0, start});
        while(!pq.empty()) {
            auto cur = pq.top();
            pq.pop();
            int u = cur.second;
            cout << u << " ";
            for(auto &p : adj[u]) {
                int v = p.first;
                int w = p.second;
                if(dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }
        cout << endl;
    }

    void Greedy(int start, vector<int>& h) {
        vector<bool> visited(V,false);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        pq.push({h[start], start});
        while(!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            if(visited[u]) continue;
            visited[u] = true;
            cout << u << " ";
            for(auto &p : adj[u]) {
                int v = p.first;
                if(!visited[v])
                    pq.push({h[v], v});
            }
        }
        cout << endl;
    }

    void AStar(int start, vector<int>& h) {
        vector<int> g(V, INT_MAX);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        g[start] = 0;
        pq.push({h[start], start});
        while(!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            cout << u << " ";
            for(auto &p : adj[u]) {
                int v = p.first;
                int w = p.second;
                if(g[v] > g[u] + w) {
                    g[v] = g[u] + w;
                    pq.push({g[v] + h[v], v});
                }
            }
        }
        cout << endl;
    }
};

int main() {
    Graph g(6);

    g.addEdge(0,1,2);
    g.addEdge(0,2,4);
    g.addEdge(1,3,1);
    g.addEdge(2,3,3);
    g.addEdge(3,4,2);
    g.addEdge(4,5,1);

    vector<int> heuristic = {7,6,2,1,0,0};

    g.BFS(0);
    g.DFS(0);
    g.DLS(0,5,3);
    g.IDDFS(0,5,5);
    g.UCS(0);
    g.Greedy(0, heuristic);
    g.AStar(0, heuristic);

    return 0;
}