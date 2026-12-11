class WindowHash {
    unordered_map<long long, vector<int>> hash;
    long long highest_power = 1;
    long long current_hash = 0;
    const long long MOD = 1e9 + 7;
    const int BASE = 31;
    public:
        WindowHash(const string &s, int window_size) {
            int s_size = static_cast<int>(s.size());
            if(window_size <= 0 || window_size > s_size) {
                throw invalid_argument("Invalid window size");
            }
            for(int i = 0; i < window_size; ++i) {
                current_hash = (current_hash * BASE + static_cast<int>(s[i])) % MOD;
            }
            for(int i = 1; i < window_size; ++i) {
                highest_power = (highest_power * BASE) % MOD;
            }
            hash.emplace(current_hash, vector<int>(1, 0));
        }
        long long slide(
            char leaving,
            char entering
        ) {
            long long next_hash = 
                (
                    current_hash - (
                        static_cast<int>(leaving) * highest_power
                    ) % MOD + MOD
                ) % MOD;
            next_hash = (next_hash * BASE + static_cast<int>(entering)) % MOD;
            current_hash = next_hash;
            return next_hash;
        }
        void set(long long key, int value) {
            hash[key].push_back(value);
        }
        const vector<int>& get(long long key) const {
            static const vector<int> empty;
            auto it = hash.find(key);
            if(it == hash.end()) return empty;
            return it->second;
        }
};

class Solution {
    int findDuplicate(const string &s, int k) {
        int s_len = static_cast<int>(s.size());
        if(k <= 0 || k >= s_len) {
            return -1;
        }
        int left = 0, right = k - 1;
        WindowHash hash(s, k);
        ++left; ++right;
        while(right < s_len) {
            long long next_hash = hash.slide(s[left - 1], s[right]);
            const vector<int> &indices = hash.get(next_hash);
            for(int idx : indices) {
                if(s.compare(idx, k, s, left, k) == 0) {
                    return idx;
                }
            }
            hash.set(next_hash, left);
            ++left; ++right;
        }
        return -1;
    }
public:
    string longestDupSubstring(string s) {
        int s_len = static_cast<int>(s.size());
        int low = 1, high = s_len;
        int longest_dup_substr_size = 0;
        int longest_dup_substr_idx = 0;
        while(low < high) {
            int mid = low + (high - low) / 2;
            int dup_str_idx = findDuplicate(s, mid);
            if(dup_str_idx >= 0) {
                if(longest_dup_substr_size < mid) {
                    longest_dup_substr_size = mid;
                    longest_dup_substr_idx = dup_str_idx;
                }
                low = mid + 1;
            }
            else {
                high = mid;
            }
        }
        return s.substr(longest_dup_substr_idx, longest_dup_substr_size);
    }
};
