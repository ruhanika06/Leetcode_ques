
class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();

        vector<vector<int>> adj(n);

        // Build the original tree
        for (int i = 1; i < n; i++) {
            adj[parent[i]].push_back(i);
        }

        vector<int> newParent(n, -1);
        vector<int> last(26, -1);
        vector<int> prev(n, -1);
        vector<int> order;

        // Iterative DFS
        stack<pair<int, bool>> st;
        st.push({0, false});

        while (!st.empty()) {
            auto [u, exit] = st.top();
            st.pop();

            int c = s[u] - 'a';

            if (!exit) {
                // Entering node
                prev[u] = last[c];

                // Find closest ancestor with same character
                if (u != 0 && last[c] != -1) {
                    newParent[u] = last[c];
                }
                else {
                    newParent[u] = parent[u];
                }

                // Update latest ancestor of this character
                last[c] = u;

                order.push_back(u);

                // Exit event
                st.push({u, true});

                // Process children
                for (int v : adj[u]) {
                    st.push({v, false});
                }
            }
            else {
                // Restore previous ancestor while backtracking
                last[c] = prev[u];
            }
        }

        // Calculate subtree sizes
        vector<int> ans(n, 1);

        // Process descendants before their ancestors
        for (int i = n - 1; i > 0; i--) {
            int u = order[i];

            ans[newParent[u]] += ans[u];
        }

        return ans;
    }
};
