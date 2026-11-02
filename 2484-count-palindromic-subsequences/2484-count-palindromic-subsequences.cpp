
class Solution {
public:
    int countPalindromes(string s) {
        const int MOD = 1e9 + 7;

        int n = s.size();

        vector<vector<long long>> left(10, vector<long long>(10, 0));
        vector<vector<long long>> right(10, vector<long long>(10, 0));

        vector<long long> leftSingle(10, 0);
        vector<long long> rightSingle(10, 0);

        // Build suffix pair counts
        for (int i = n - 1; i >= 0; i--) {
            int d = s[i] - '0';

            for (int x = 0; x < 10; x++) {
                right[d][x] += rightSingle[x];
            }

            rightSingle[d]++;
        }

        long long ans = 0;

        for (int i = 0; i < n; i++) {
            int d = s[i] - '0';

            // Remove current element from right pair counts
            for (int x = 0; x < 10; x++) {
                right[d][x] -= rightSingle[x] - (x == d ? 1 : 0);
            }

            rightSingle[d]--;

            // Count palindromes using current element as middle
            for (int a = 0; a < 10; a++) {
                for (int b = 0; b < 10; b++) {
                    ans = (ans + left[a][b] * right[b][a]) % MOD;
                }
            }

            // Add current element to left pair counts
            for (int x = 0; x < 10; x++) {
                left[x][d] += leftSingle[x];
            }

            leftSingle[d]++;
        }

        return ans;
    }
};
