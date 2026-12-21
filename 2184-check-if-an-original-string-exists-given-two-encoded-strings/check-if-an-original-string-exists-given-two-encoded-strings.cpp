
class Solution {
public:
    
    int memo[41][41][2001];

    bool possiblyEquals(string s1, string s2) {
        memset(memo, -1, sizeof(memo));
        return dfs(0, 0, 0, s1, s2);
    }

private:
    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        int n = s1.size(), m = s2.size();
        
        
        if (i == n && j == m) {
            return diff == 0;
        }
        
        
        if (memo[i][j][diff + 1000] != -1) {
            return memo[i][j][diff + 1000];
        }

        
        if (i < n && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < n && isdigit(s1[k]); ++k) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + num, s1, s2)) {
                    return memo[i][j][diff + 1000] = true;
                }
            }
            return memo[i][j][diff + 1000] = false;
        }

        // Case 2: s2[j] is a digit -> parse up to 3 consecutive digits as wildcard lengths
        if (j < m && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < m && isdigit(s2[k]); ++k) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - num, s1, s2)) {
                    return memo[i][j][diff + 1000] = true;
                }
            }
            return memo[i][j][diff + 1000] = false;
        }

        // Case 3: Neither is a digit; consume available wildcard surplus/deficit
        if (diff > 0) {
            // s1 has extra wildcards that can match s2[j]
            if (j < m && dfs(i, j + 1, diff - 1, s1, s2)) {
                return memo[i][j][diff + 1000] = true;
            }
        } else if (diff < 0) {
            
            if (i < n && dfs(i + 1, j, diff + 1, s1, s2)) {
                return memo[i][j][diff + 1000] = true;
            }
        } else {
           
            if (i < n && j < m && s1[i] == s2[j] && dfs(i + 1, j + 1, 0, s1, s2)) {
                return memo[i][j][diff + 1000] = true;
            }
        }

        return memo[i][j][diff + 1000] = false;
    }
};
