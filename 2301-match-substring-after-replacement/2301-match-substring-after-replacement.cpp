class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        int n = s.size();
        int m = sub.size();

        bool mp[128][128] = {};

        // Store allowed replacements
        for (auto& mapping : mappings) {
            mp[mapping[0]][mapping[1]] = true;
        }

        // Check every possible window
        for (int i = 0; i <= n - m; i++) {

            bool match = true;

            for (int j = 0; j < m; j++) {

                char oldChar = sub[j];
                char newChar = s[i + j];

                // Check direct match or allowed replacement
                if (oldChar != newChar &&
                    !mp[oldChar][newChar]) {

                    match = false;
                    break;
                }
            }

            if (match) {
                return true;
            }
        }

        return false;
    }
};