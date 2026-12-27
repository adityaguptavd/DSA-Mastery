class Solution {
public:
    string longestPrefix(string s) {
        int s_len = static_cast<int>(s.size());
        vector<int> lps(s_len, 0);
        int len = 0;
        int i = 1;
        while(i < s_len) {
            if(s[i] == s[len]) {
                ++len;
                lps[i] = len;
                ++i;
            }
            else if(len > 0) {
                len = lps[len - 1];
            }
            else {
                lps[i] = 0;
                ++i;
            }
        }
        return s.substr(0, lps[s_len - 1]);
    }
};
