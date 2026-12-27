class Solution {
public:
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

    string smallestStringWithSwaps(string s, const vector<vector<int>>& pairs) {
        int n = s.length();

        parent.resize(n);
        size.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Create connected components
        for (const auto& p : pairs) {
            unionBySize(p[0], p[1]);
        }

        // Group indices according to their ultimate parent
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[findParent(i)].push_back(i);
        }

        // Sort characters within each component
        for (auto& group : groups) {
            vector<int>& indices = group.second;

            string chars = "";

            for (int index : indices) {
                chars += s[index];
            }

            sort(chars.begin(), chars.end());

            // Place sorted characters at corresponding indices
            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};