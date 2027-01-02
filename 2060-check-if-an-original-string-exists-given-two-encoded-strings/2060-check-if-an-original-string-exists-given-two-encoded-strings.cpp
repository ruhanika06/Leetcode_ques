class Solution {
public:
    bool dp[41][41][2001];

    string a, b;
    int n, m;

    bool dfs(int i, int j, int diff) {

        if (i == n && j == m)
            return diff == 0;

        if (dp[i][j][diff + 1000])
            return false;

        dp[i][j][diff + 1000] = true;

        // Process digits in s1
        if (diff <= 0) {
            int num = 0;

            for (int p = i; p < n && isdigit(a[p]); p++) {
                num = num * 10 + (a[p] - '0');

                if (dfs(p + 1, j, diff + num))
                    return true;
            }
        }

        // Process digits in s2
        if (diff >= 0) {
            int num = 0;

            for (int p = j; p < m && isdigit(b[p]); p++) {
                num = num * 10 + (b[p] - '0');

                if (dfs(i, p + 1, diff - num))
                    return true;
            }
        }

        // Match a character from s1 with a wildcard from s2
        if (diff < 0 && i < n && isalpha(a[i])) {
            if (dfs(i + 1, j, diff + 1))
                return true;
        }

        // Match a character from s2 with a wildcard from s1
        if (diff > 0 && j < m && isalpha(b[j])) {
            if (dfs(i, j + 1, diff - 1))
                return true;
        }

        // Match two actual characters
        if (diff == 0 && i < n && j < m &&
            isalpha(a[i]) && isalpha(b[j]) &&
            a[i] == b[j]) {

            if (dfs(i + 1, j + 1, 0))
                return true;
        }

        return false;
    }

    bool possiblyEquals(string s1, string s2) {

        a = s1;
        b = s2;

        n = a.size();
        m = b.size();

        memset(dp, 0, sizeof(dp));

        return dfs(0, 0, 0);
    }
};