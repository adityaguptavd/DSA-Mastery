namespace WindowHash {
    constexpr long long BASE = 1e5 + 3;
    constexpr long long MOD = 1e9 + 7;

    long long computeHighestPower(int window_size) {
        long long power = 1;
        for (int i = 1; i < window_size; ++i) {
            power = (power * BASE) % MOD;
        }
        return power;
    }

    long long computeWindowHash(const vector<int>& path, int window_size) {
        long long computed_hash = 0;
        for (int i = 0; i < window_size; ++i) {
            computed_hash = (computed_hash * BASE + path[i]) % MOD;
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

    void comparePaths(
        long long current_hash,
        const unordered_map<long long, int>& hash,
        const unordered_map<long long, vector<int>>& collisions,
        const vector<int> &hashed_path,
        const vector<int> &path,
        vector<int> &matching_candidates,
        vector<int> &matching,
        int k,
        int left
    ) {
        auto it = hash.find(current_hash);
        if(it != hash.end()) {
            if(matching_candidates[it->second] && !matching[it->second]) {
                bool is_equal = equal(hashed_path.begin() + it->second, hashed_path.begin() + it->second + k, path.begin() + left);
                if(is_equal) {
                    matching[it->second] = true;
                }
            }
            auto collision_it = collisions.find(current_hash);
            if(collision_it != collisions.end()) {
                for(int idx: collision_it->second) {
                    if(!matching_candidates[idx] || matching[idx]) {
                        continue;
                    }
                    bool is_equal = equal(hashed_path.begin() + idx, hashed_path.begin() + idx + k, path.begin() + left);
                    if(is_equal) {
                        matching[idx] = true;
                    }
                }
            }
        }
    }

    bool hashCommonSubpath(
        const unordered_map<long long, int>& hash,
        const unordered_map<long long, vector<int>>& collisions,
        const vector<int> &hashed_path,
        const vector<int> &path,
        vector<int> &matching_candidates,
        long long highest_power,
        int k
    ) {
        int hashed_path_len = static_cast<int>(hashed_path.size());
        int candidates_size = hashed_path_len - k + 1;
        int path_len = static_cast<int>(path.size());
        int left = 0, right = k - 1;
        long long current_hash = computeWindowHash(path, k);
        vector<int> current_matching(candidates_size, false);
        comparePaths(
            current_hash,
            hash,
            collisions,
            hashed_path,
            path,
            matching_candidates,
            current_matching,
            k,
            left
        );
        ++left; ++right;
        while(right < path_len) {
            current_hash = computeNextHash(
                current_hash,
                path[left - 1],
                path[right],
                highest_power
            );
            comparePaths(
                current_hash,
                hash,
                collisions,
                hashed_path,
                path,
                matching_candidates,
                current_matching,
                k,
                left
            );
            ++left; ++right;
        }
        bool is_matching = false;
        for(int i = 0; i < candidates_size; ++i) {
            matching_candidates[i] = matching_candidates[i] && current_matching[i];
            if(matching_candidates[i]) {
                is_matching = true;
            }
        }
        return is_matching;
    }

    bool hasLongestCommonSubpath(vector<vector<int>>& paths, int k) {
        int m = static_cast<int>(paths.size());
        int min_path = static_cast<int>(paths[0].size());
        unordered_map<long long, int> hash;
        unordered_map<long long, vector<int>> collisions;
        long long highest_power = computeHighestPower(k);
        long long current_hash = computeWindowHash(paths[0], k);
        int left = 0, right = k - 1;
        hash.emplace(current_hash, left);
        ++left; ++right;
        while(right < min_path) {
            current_hash = computeNextHash(
                current_hash,
                paths[0][left - 1],
                paths[0][right],
                highest_power
            );
            auto it = hash.find(current_hash);
            if(it == hash.end()) {
                hash.emplace(current_hash, left);
            }
            else {
                collisions[current_hash].push_back(left);
            }
            ++left; ++right;
        }
        vector<int> matching_candidates(min_path - k + 1, true);
        for(int i = 1; i < m; ++i) {
            if(!hashCommonSubpath(
                hash,
                collisions,
                paths[0],
                paths[i], 
                matching_candidates,
                highest_power, 
                k
            )) {
                return false;
            }
        }
        return true;
    }
public:
    int longestCommonSubpath(int n, vector<vector<int>>& paths) {
        int m = static_cast<int>(paths.size());
        int min_path_len = static_cast<int>(paths[0].size());
        int min_path_idx = 0;
        for(int i = 1; i < m; ++i) {
            int path_len = static_cast<int>(paths[i].size());
            if(min_path_len > path_len) {
                min_path_len = path_len;
                min_path_idx = i;
            }
        }
        if(min_path_idx != 0) {
            swap(paths[min_path_idx], paths[0]);
        }
        int low = 0, high = min_path_len;
        while(low < high) {
            int mid = low + (high - low + 1) / 2;
            if(hasLongestCommonSubpath(paths, mid)) {
                low = mid;
            }
            else {
                high = mid - 1;
            }
        }
        return low;
    }
};
