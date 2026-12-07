class Solution {
    vector<int> findPalindromesByOddManacher(const string &s) {
        int n = static_cast<int>(s.length());
        vector<int> d(n);
        int l = 0, r = -1;
        for(int i = 0; i < n; ++i) {
            int k = 1;
            if(i <= r) {
                int mirror = l + r - i;
                k = min(d[mirror], r - i + 1);
            }
            while(
                i + k < n &&
                i - k >= 0 &&
                s[i - k] == s[i + k]
            ) {
                ++k;
            }
            d[i] = k;
            if(i + k - 1 > r) {
                l = i - k + 1;
                r = i + k - 1;
            }
        }
        return d;
    }
    pair<vector<int>, vector<int>> findLongestPalindromeStartingAndEndingAt(const vector<int> &d) {
        int n = static_cast<int>(d.size());
        vector<int> startAt(n);
        vector<int> endAt(n);
        for(int i = 0; i < n; ++i) {
            int l = i - d[i] + 1;
            int r = i + d[i] - 1;
            int length = 2 * d[i] - 1;
            startAt[l] = max(startAt[l], length);
            endAt[r] = max(endAt[r], length);
        }
        for(int i = 0; i < n - 1; ++i) {
            startAt[i + 1] = max(startAt[i + 1], startAt[i] - 2);
        }
        for(int j = n - 1; j > 0; --j) {
            endAt[j - 1] = max(endAt[j - 1], endAt[j] - 2);
        }
        return { startAt, endAt };
    }
    pair<vector<int>, vector<int>> findLongestPalindromesInPrefixAndSuffix(
        const vector<int> &startAt,
        const vector<int> &endAt
    ) {
        int n = static_cast<int>(startAt.size());
        vector<int> left(n, 0), right(n, 0);
        left[0] = endAt[0];
        for(int i = 1; i < n; ++i) {
            left[i] = max(left[i - 1], endAt[i]);
        }
        right[n - 1] = startAt[n - 1];
        for(int i = n - 2; i >= 0; --i) {
            right[i] = max(right[i + 1], startAt[i]);
        }
        return { left, right };
    }
public:
    long long maxProduct(string s) {
        int n = static_cast<int>(s.length());
        vector<int> palindromesAtCenter = findPalindromesByOddManacher(s);
        const auto &[startAt, endAt] = findLongestPalindromeStartingAndEndingAt(palindromesAtCenter);
        const auto &[left, right] = findLongestPalindromesInPrefixAndSuffix(startAt, endAt);
        long long maxProductValue = 0;
        for(int i = 0; i < n - 1; ++i) {
            maxProductValue = max(
                maxProductValue,
                static_cast<long long>(left[i]) * right[i + 1]
            );
        }
        return maxProductValue;
    }
};
