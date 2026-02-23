//approach - 1 - Binary Search
//time complexity - O(log(min(m, n)))
//space complexity - O(1)
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        // 1. Always perform the binary search on the smaller array to ensure O(log(min(m,n)))
        if(nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }

        int m = nums1.size();
        int n = nums2.size();

        // Range for binary search on the partition point of the first array
        int left = 0;
        int right = m;

        while(left <= right) {
            // 2. Partition nums1 at px and nums2 at py such that the left side has half the elements
            int px = left + (right - left) / 2;
            int py = (m + n + 1) / 2 - px;

            // 3. Define the four boundary elements around the partition:
            // x1, x2 are elements on the LEFT side of the cut
            // x3, x4 are elements on the RIGHT side of the cut
            int x1 = (px == 0) ? INT_MIN : nums1[px - 1]; // Max of nums1's left part
            int x2 = (py == 0) ? INT_MIN : nums2[py - 1]; // Max of nums2's left part

            int x3 = (px == m) ? INT_MAX : nums1[px];     // Min of nums1's right part
            int x4 = (py == n) ? INT_MAX : nums2[py];     // Min of nums2's right part

            // 4. Check if we found the correct partition: 
            // All elements on the left must be <= all elements on the right
            if(x1 <= x4 && x2 <= x3) {
                // If total elements are odd, the median is the largest element on the left
                if((m + n) % 2 == 1) {
                    return max(x1, x2);
                }
                // If total elements are even, median is average of max(left) and min(right)
                return (max(x1, x2) + min(x3, x4)) / 2.0;
            }

            // 5. If we are too far right in nums1, move the partition left
            if(x1 > x4) {
                right = px - 1;
            }
            // 6. If we are too far left in nums1, move the partition right
            else {
                left = px + 1;
            }
        }

        return -1; // Should never be reached if arrays are sorted
    }
};
