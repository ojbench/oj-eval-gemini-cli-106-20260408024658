#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);

    queue<int> q;
    q.push(1);
    parent[1] = -1; // Mark as visited

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            if (parent[v] == 0 && v != 1) {
                parent[v] = u;
                q.push(v);
            }
        }
    }

    vector<int> sz(n + 1, 1);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        if (parent[u] != -1) {
            sz[parent[u]] += sz[u];
        }
    }

    vector<int> valid_nodes;
    for (int u = 1; u <= n; ++u) {
        bool is_valid = true;
        if (n - sz[u] > k) {
            is_valid = false;
        } else {
            for (int v : adj[u]) {
                if (v != parent[u]) {
                    if (sz[v] > k) {
                        is_valid = false;
                        break;
                    }
                }
            }
        }
        if (is_valid) {
            valid_nodes.push_back(u);
        }
    }

    if (valid_nodes.empty()) {
        cout << "None\n";
    } else {
        sort(valid_nodes.rbegin(), valid_nodes.rend());
        for (size_t i = 0; i < valid_nodes.size(); ++i) {
            cout << valid_nodes[i] << (i + 1 == valid_nodes.size() ? "" : " ");
        }
        cout << "\n";
    }

    return 0;
}
