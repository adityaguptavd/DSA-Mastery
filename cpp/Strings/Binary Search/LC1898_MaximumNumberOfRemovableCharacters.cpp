class Solution {
    bool isSubsequence(
        const string &s, 
        const string &p, 
        const vector<int>& removed_at, 
        int k
    ) {
        int s_len = static_cast<int>(s.size());
        int p_len = static_cast<int>(p.size());
        int s_idx = 0;
        int p_idx = 0;
        while(s_idx < s_len && p_idx < p_len) {
            if(removed_at[s_idx] > k && s[s_idx] == p[p_idx]) {
                ++p_idx;
            }
            ++s_idx;
        }
        return p_idx == p_len;
    }
public:
    int maximumRemovals(string s, string p, vector<int>& removable) {
        int s_len = static_cast<int>(s.size());
        int rem_len = static_cast<int>(removable.size());
        vector<int> removed_at(s_len, numeric_limits<int>::max());
        for(int i = 0; i < rem_len; ++i) {
            removed_at[removable[i]] = i + 1;
        }
        int low = 0, high = rem_len;
        while(low < high) {
            int mid = low + (high - low + 1) / 2;
            if(isSubsequence(s, p, removed_at, mid)) {
                low = mid;
            }
            else{
                high = mid - 1;
            }
        }
        return low;
    }
};
