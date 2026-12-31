class Solution {
private:
    void mergeSort(const vector<int>& nums,
                   vector<int>& indices,
                   vector<int>& temp,
                   vector<int>& counts,
                   int left,
                   int right) {
        if (left >= right) return;

        int mid = left + (right - left) / 2;
        mergeSort(nums, indices, temp, counts, left, mid);
        mergeSort(nums, indices, temp, counts, mid + 1, right);

        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right) {
            if (nums[indices[j]] < nums[indices[i]]) {
                temp[k++] = indices[j++];
            } else {
                counts[indices[i]] += (j - (mid + 1));
                temp[k++] = indices[i++];
            }
        }

        while (i <= mid) {
            counts[indices[i]] += (j - (mid + 1));
            temp[k++] = indices[i++];
        }

        while (j <= right) {
            temp[k++] = indices[j++];
        }

        for (int p = left; p <= right; ++p) {
            indices[p] = temp[p];
        }
    }

public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> indices(n), temp(n), counts(n, 0);
        for (int i = 0; i < n; ++i) {
            indices[i] = i;
        }

        mergeSort(nums, indices, temp, counts, 0, n - 1);
        return counts;
    }
};