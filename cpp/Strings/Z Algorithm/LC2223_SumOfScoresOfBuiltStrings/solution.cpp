class Solution {
public:
    long long sumScores(string s) {
        int s_len = static_cast<int>(s.size());
        vector<int> z(s_len, 0);
        long long sum = static_cast<long long>(s_len);
        int L = 0, R = 0;
        for(int i = 1; i < s_len; ++i) {
            if(i <= R) {
                int k = i - L;
                z[i] = min(z[k], R - i + 1);
            }
            while(i + z[i] < s_len && s[z[i]] == s[i + z[i]]) {
                ++z[i];
            }
            if(i + z[i] - 1 > R) {
                L = i;
                R = i + z[i] - 1;
            }
            sum += z[i];
        }
        return sum;
    }
};
