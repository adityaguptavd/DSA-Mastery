class Solution {
public:
    int search(vector<int>& nums, int target) {
        int num_size = static_cast<int>(nums.size());
        int low = 0, high = num_size;
        while(low < high) {
            int mid = low + (high - low) / 2;
            if(nums[mid] == target) {
                return mid;
            }
            else if(nums[low] <= nums[mid]) {
                if(nums[low] <= target && target < nums[mid]) {
                    high = mid;
                }
                else {
                    low = mid + 1;
                }
            }
            else {
                if(nums[mid] < target && target <= nums[high - 1]) {
                    low = mid + 1;
                }
                else {
                    high = mid;
                }
            }
        }
        return -1;
    }
};
