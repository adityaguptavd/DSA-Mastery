class Solution {
public:
    string shortestPalindrome(string s) {
        int s_len = static_cast<int>(s.size());
        string reversed(s.rbegin(), s.rend());
        string combined = s + '#' + reversed;
        int combined_len = static_cast<int>(combined.size());
        vector<int> lps(combined_len, 0);
        int i = 1, len = 0;
        while(i < combined_len) {
            if(combined[i] == combined[len]) {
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
        return reversed.substr(0, s_len - lps[combined_len - 1]) + s;
    }
};
