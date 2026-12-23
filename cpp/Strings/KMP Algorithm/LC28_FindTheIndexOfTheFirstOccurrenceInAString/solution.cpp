// KMP Algorithm -> Knuth–Morris–Pratt Algorithm
class Solution {
    void buildLPS(
        const string& needle,
        int needle_size,
        vector<int>& lps
    ) {
        int len = 0;
        int i = 1;
        while(i < needle_size) {
            if(needle[i] == needle[len]) {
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
    }
public:
    int strStr(string haystack, string needle) {
        int stack_size = static_cast<int>(haystack.size());
        int needle_size = static_cast<int>(needle.size());
        if(stack_size < needle_size) {
            return -1;
        }
        vector<int> lps(needle_size, 0);
        buildLPS(needle, needle_size, lps);
        int i = 0, j = 0;
        while(
            i < stack_size &&
            j < needle_size
        ) {
            if(haystack[i] == needle[j]) {
                ++i; ++j;
            }
            else if(j == 0) {
                ++i;
            }
            else {
                j = lps[j - 1];
            }
        }
        if(j == needle_size) {
            return i - j;
        }
        return -1;
    }
};
