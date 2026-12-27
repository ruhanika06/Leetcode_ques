class Solution {
public:
/*
Consider a group of friends as a connected component.

For every friend request [u, v]:
1. Find the ultimate parent of u and v.
2. If both have the same parent, they already belong to the same friend group. Accept the request.
3. Otherwise, traverse all restrictions and check whether merging these two groups would violate any restriction.
4. If any restriction is violated, reject the request without merging.
5. Otherwise, merge the two groups and accept the request.
*/
    vector<int> parent, size;

    // Find ultimate parent using path compression
    int findParent(int node) {
        if (parent[node] == node)
            return node;

        return parent[node] = findParent(parent[node]);
    }

    // Union by size
    void unionBySize(int u, int v) {
        int pu = findParent(u);
        int pv = findParent(v);

        if (pu == pv)
            return;

        if (size[pu] < size[pv]) {
            parent[pu] = pv;
            size[pv] += size[pu];
        }
        else {
            parent[pv] = pu;
            size[pu] += size[pv];
        }
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        size.resize(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;

        for (auto &req : requests) {
            int u = findParent(req[0]);
            int v = findParent(req[1]);

            // Already in the same friend group
            if (u == v) {
                result.push_back(true);
                continue;
            }

            bool possible = true;

            for (auto &res : restrictions) {
                int x = findParent(res[0]);
                int y = findParent(res[1]);

                // Check whether merging violates a restriction
                if ((x == u && y == v) ||
                    (x == v && y == u)) {
                    possible = false;
                    break;
                }
            }

            if (possible) {
                unionBySize(u, v);
            }

            result.push_back(possible);
        }

        return result;
    }
};