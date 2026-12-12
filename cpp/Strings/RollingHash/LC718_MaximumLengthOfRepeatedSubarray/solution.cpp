namespace WindowHash {
    constexpr long long BASE = 103;
    constexpr long long MOD = 1e9 + 7;

    long long computeHighestPower(int window_size) {
        long long power = 1;
        for (int i = 1; i < window_size; ++i) {
            power = (power * BASE) % MOD;
        }
        return power;
    }

    long long computeWindowHash(const vector<int>& nums, int window_size) {
        long long computed_hash = 0;
        for (int i = 0; i < window_size; ++i) {
            computed_hash = (computed_hash * BASE + nums[i]) % MOD;
        }
        return computed_hash;
    }

    long long computeNextHash(long long current_hash, int leaving, int entering, long long highest_power) {
        long long next_hash = (current_hash - (leaving * highest_power) % MOD + MOD) % MOD;
        next_hash = (next_hash * BASE + entering) % MOD;
        return next_hash;
    }
}

using namespace WindowHash;

class Solution {
    bool hasDuplicate(const vector<int>& nums1, const vector<int>& nums2, int k) {
        if(k == 0) return true;
        int nums1_size = static_cast<int>(nums1.size());
        int nums2_size = static_cast<int>(nums2.size());

        const long long highest_power = computeHighestPower(k);
        unordered_map<long long, vector<int>> hash_idx;
        int left = 0, right = k - 1;
        long long curr_hash = computeWindowHash(nums1, k);
        hash_idx.emplace(curr_hash, vector<int>{left});
        ++left; ++right;
        while(right < nums1_size) {
            curr_hash = computeNextHash(
                curr_hash,
                nums1[left - 1],
                nums1[right],
                highest_power
            );
            hash_idx[curr_hash].push_back(left);
            ++left; ++right;
        }
        left = 0; right = k - 1;
        curr_hash = computeWindowHash(nums2, k);
        auto it = hash_idx.find(curr_hash);
        if(it != hash_idx.end()) {
            for(int idx: it->second) {
                bool is_equal = equal(nums1.begin() + idx, nums1.begin() + idx + k, nums2.begin() + left);
                if(is_equal) return true;
            }
        }
        ++left; ++right;
        while(right < nums2_size) {
            curr_hash = computeNextHash(
                curr_hash,
                nums2[left - 1],
                nums2[right],
                highest_power
            );
            auto it = hash_idx.find(curr_hash);
            if(it != hash_idx.end()) {
                for(int idx: it->second) {
                    bool is_equal = equal(nums1.begin() + idx, nums1.begin() + idx + k, nums2.begin() + left);
                    if(is_equal) return true;
                }
            }
            ++left; ++right;
        }
        return false;
    }
public:
    int findLength(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() > nums2.size()) {
            swap(nums1, nums2);
        }
        int nums1_size = static_cast<int>(nums1.size());
        int nums2_size = static_cast<int>(nums2.size());

        int low = 0, high = nums1_size;
        while(low < high) {
            int mid = low + (high - low + 1) / 2;
            if(hasDuplicate(nums1, nums2, mid)) {
                low = mid;
            }
            else {
                high = mid - 1;
            }
        }
        return low;
    }
};
