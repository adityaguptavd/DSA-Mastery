class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        int s_len = static_cast<int>(s.length());
        vector<int> lps(s_len, 0);
        int i = 1;
        int len = 0;
        while(i < s_len) {
            if(s[i] == s[len]) {
                ++len;
                lps[i] = len;
                ++i;
            }
            else if(len == 0) {
                lps[i] = 0;
                ++i;
            }
            else {
                len = lps[len - 1];
            }
        }
        int period = s_len - lps[s_len - 1];
        return lps[s_len - 1] > 0 && s_len % period == 0;
    }
};
