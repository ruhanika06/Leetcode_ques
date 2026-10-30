// class BIT {
// private:
//     vector<int> tree;
//     int n;

// public:
//     BIT(int _n) : n(_n), tree(_n + 1) {}

//     static int lowbit(int x) { return x & -x; }

//     void update(int x, int v) {
//         while (x <= n) {
//             tree[x] ^= v;
//             x += lowbit(x);
//         }
//     }

//     int query(int x) {
//         int ret = 0;
//         while (x) {
//             ret ^= tree[x];
//             x -= lowbit(x);
//         }
//         return ret;
//     }

//     void updateRange(int l, int r, int v) {
//         update(l, v);
//         update(r + 1, v);
//     }
// };

// class Solution {
// public:
//     vector<bool> palindromePath(int n, vector<vector<int>>& edges, string s,
//                                 vector<string>& queries) {
//         vector<vector<int>> g(n);
//         for (auto& e : edges) {
//             g[e[0]].push_back(e[1]);
//             g[e[1]].push_back(e[0]);
//         }

//         int LOG = 32 - __builtin_clz(n);
//         vector<vector<int>> fa(n, vector<int>(LOG));
//         vector<int> dep(n), l(n), r(n);
//         int timer = 0;

//         auto dfs = [&](auto&& dfs, int u, int p) -> void {
//             l[u] = ++timer;
//             fa[u][0] = p;
//             for (int v : g[u]) {
//                 if (v == p) {
//                     continue;
//                 }
//                 dep[v] = dep[u] + 1;
//                 dfs(dfs, v, u);
//             }
//             r[u] = timer;
//         };
//         dfs(dfs, 0, 0);

//         for (int j = 1; j < LOG; ++j) {
//             for (int i = 0; i < n; ++i) {
//                 fa[i][j] = fa[fa[i][j - 1]][j - 1];
//             }
//         }

//         auto lca = [&](int u, int v) {
//             if (dep[u] < dep[v]) {
//                 swap(u, v);
//             }
//             int diff = dep[u] - dep[v];
//             for (int i = 0; i < LOG; ++i) {
//                 if ((diff >> i) & 1) {
//                     u = fa[u][i];
//                 }
//             }
//             if (u == v) {
//                 return u;
//             }
//             for (int i = LOG - 1; i >= 0; --i) {
//                 if (fa[u][i] != fa[v][i]) {
//                     u = fa[u][i];
//                     v = fa[v][i];
//                 }
//             }
//             return fa[u][0];
//         };

//         BIT bit(n + 1);
//         for (int i = 0; i < n; ++i) {
//             bit.updateRange(l[i], r[i], 1 << (s[i] - 'a'));
//         }

//         vector<bool> ans;
//         for (string& q : queries) {
//             stringstream ss(q);
//             string op;
//             ss >> op;
//             if (op == "update") {
//                 int u;
//                 char c;
//                 ss >> u >> c;
//                 bit.updateRange(l[u], r[u],
//                                 (1 << (s[u] - 'a')) ^ (1 << (c - 'a')));
//                 s[u] = c;
//             } else {
//                 int u, v;
//                 ss >> u >> v;
//                 int w = lca(u, v);
//                 int mask =
//                     bit.query(l[u]) ^ bit.query(l[v]) ^ (1 << (s[w] - 'a'));
//                 ans.push_back(__builtin_popcount(mask) <= 1);
//             }
//         }
//         return ans;
//     }
// };

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    unordered_map<int, vector<int>> adj;

    int n;
    vector<int> tin, tout, eulerTour;
    int time;

    vector<int> segmentTree;
    vector<vector<int>> ancestorTable;
    vector<int> depth;
    int cols;

    // DFS + Euler Tour + Binary Lifting
    void dfs(int node, int parent, int d, string& s) {
        depth[node] = d;
        ancestorTable[node][0] = parent;

        tin[node] = time;
        eulerTour[time] = (1 << (s[node] - 'a'));
        time++;

        for (int& child : adj[node]) {
            if (child == parent) {
                continue;
            }

            dfs(child, node, d + 1, s);
        }

        tout[node] = time;
        eulerTour[time] = (1 << (s[node] - 'a'));
        time++;
    }

    // Segment Tree: Build (XOR)
    void buildSegmentTree(int i, int l, int r, vector<int>& nums) {
        if (l == r) {
            segmentTree[i] = nums[l];
            return;
        }

        int mid = l + (r - l) / 2;

        buildSegmentTree(2 * i + 1, l, mid, nums);
        buildSegmentTree(2 * i + 2, mid + 1, r, nums);

        segmentTree[i] =
            segmentTree[2 * i + 1] ^ segmentTree[2 * i + 2];
    }

    // Segment Tree: Point Update (XOR)
    void updateSegTree(int index, int val, int i, int l, int r) {
        if (l == r) {
            segmentTree[i] = val;
            return;
        }

        int mid = l + (r - l) / 2;

        if (index <= mid) {
            updateSegTree(index, val, 2 * i + 1, l, mid);
        } else {
            updateSegTree(index, val, 2 * i + 2, mid + 1, r);
        }

        segmentTree[i] =
            segmentTree[2 * i + 1] ^ segmentTree[2 * i + 2];
    }

    // Segment Tree: Range XOR Query
    int querySegmentTree(int start, int end, int i, int l, int r) {
        if (l > end || r < start) {
            return 0;
        }

        if (l >= start && r <= end) {
            return segmentTree[i];
        }

        int mid = l + (r - l) / 2;

        return querySegmentTree(start, end, 2 * i + 1, l, mid)
             ^ querySegmentTree(start, end, 2 * i + 2, mid + 1, r);
    }

    // Build Binary Lifting Table
    void buildAncestorTable() {
        for (int j = 1; j < cols; j++) {
            for (int node = 0; node < n; node++) {
                int parent = ancestorTable[node][j - 1];

                if (parent != -1) {
                    ancestorTable[node][j] =
                        ancestorTable[parent][j - 1];
                }
            }
        }
    }

    // Get LCA using Binary Lifting
    int getLCA(int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }

        int diff = depth[u] - depth[v];

        for (int j = 0; j < cols; j++) {
            if (diff & (1 << j)) {
                u = ancestorTable[u][j];
            }
        }

        if (u == v) {
            return u;
        }

        for (int j = cols - 1; j >= 0; j--) {
            if (ancestorTable[u][j] != ancestorTable[v][j]) {
                u = ancestorTable[u][j];
                v = ancestorTable[v][j];
            }
        }

        return ancestorTable[u][0];
    }

    vector<bool> palindromePath(
        int n,
        vector<vector<int>>& edges,
        string s,
        vector<string>& queries
    ) {
        this->n = n;

        adj.clear();
        adj.reserve(n);

        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        tin.assign(n, 0);
        tout.assign(n, 0);
        eulerTour.assign(2 * n, 0);
        depth.assign(n, 0);

        time = 0;

        cols = log2(n) + 1;
        ancestorTable.assign(n, vector<int>(cols, -1));

        // Root = 0
        dfs(0, -1, 0, s);

        // Build Segment Tree over the Euler Tour
        int N = 2 * n;

        segmentTree.assign(4 * N, 0);
        buildSegmentTree(0, 0, N - 1, eulerTour);

        // Build Binary Lifting Table
        buildAncestorTable();

        vector<bool> result;

        for (string& q : queries) {
            stringstream ss(q);

            string type;
            ss >> type;

            if (type == "update") {
                // update ui c
                int node;
                char c;

                ss >> node >> c;

                int charValue = (1 << (c - 'a'));

                s[node] = c;

                // Update both entry and exit positions.
                eulerTour[tin[node]] = charValue;
                eulerTour[tout[node]] = charValue;

                updateSegTree(
                    tin[node], charValue, 0, 0, N - 1
                );

                updateSegTree(
                    tout[node], charValue, 0, 0, N - 1
                );
            } else {
                // query ui vi
                int u, v;
                ss >> u >> v;

                int lcaNode = getLCA(u, v);

                int charValue = (1 << (s[lcaNode] - 'a'));

                int mask =
                    querySegmentTree(0, tin[u], 0, 0, N - 1)
                    ^
                    querySegmentTree(0, tin[v], 0, 0, N - 1)
                    ^
                    charValue;

                // At most one character may have an odd frequency.
                result.push_back(
                    (mask & (mask - 1)) == 0
                );
            }
        }

        return result;
    }
};