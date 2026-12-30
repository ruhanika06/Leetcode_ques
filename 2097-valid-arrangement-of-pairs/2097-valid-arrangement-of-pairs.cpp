class Solution {
public:
    vector<vector<int>> validArrangement(
        const vector<vector<int>>& pairs
    ) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        // Step 1: Construct the directed graph
        for (const auto& p : pairs) {
            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }

        // Step 2: Find the starting node
        int start = pairs[0][0];

        for (const auto& p : outdegree) {
            int node = p.first;

            if (outdegree[node] - indegree[node] == 1) {
                start = node;
                break;
            }
        }

        // Step 3: Hierholzer's Algorithm
        stack<int> st;
        vector<int> path;

        st.push(start);

        while (!st.empty()) {
            int node = st.top();

            if (!adj[node].empty()) {
                int next = adj[node].back();

                adj[node].pop_back();

                st.push(next);
            }
            else {
                path.push_back(node);
                st.pop();
            }
        }

        // Step 4: Reverse the path
        reverse(path.begin(), path.end());

        // Step 5: Convert path into pairs
        vector<vector<int>> result;

        for (int i = 1; i < path.size(); i++) {
            result.push_back({path[i - 1], path[i]});
        }

        return result;
    }
};