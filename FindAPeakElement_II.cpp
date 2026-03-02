//approach - 1 - brute force
//time complexity - O(m * n)
//space complexity - O(1)
// class Solution {
// public:
//     vector<int> findPeakGrid(vector<vector<int>>& mat) {
//         int m = mat.size();
//         int n = mat[0].size();

//         int result = -1;
//         for(int i = 0; i < m; i++) {
//             for(int j = 0; j < n; j++) {

//                 int currEle = mat[i][j];

//                 int top = (i > 0) ? mat[i - 1][j] : -1;
//                 int bottom = (i < m - 1) ? mat[i + 1][j] : -1;
//                 int left = (j > 0) ? mat[i][j - 1] : -1;
//                 int right = (j < n - 1) ? mat[i][j + 1] : -1;

//                 if(top < currEle && bottom < currEle
//                     && left < currEle && right < currEle) {
//                         return {i, j}; 
//                     }
//             }
//         }

//         return {-1, -1};
//     }
// };





//approach - 2
//time complexity - 
//space complexity - 
class Solution {
public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        int low = 0, high = n - 1;

        while (low <= high) {
            int midCol = low + (high - low) / 2;

            // 1. Find the Global Maximum in the current column (midCol)
            // This ensures the element is > Top and Bottom neighbors
            int maxRow = 0;
            for (int i = 0; i < m; i++) {
                if (mat[i][midCol] > mat[maxRow][midCol]) {
                    maxRow = i;
                }
            }

            // 2. Check Horizontal Neighbors (Left and Right)
            // Use -1 for out-of-bounds to simplify comparison
            int leftNeighbor  = (midCol > 0) ? mat[maxRow][midCol - 1] : -1;
            int rightNeighbor = (midCol < n - 1) ? mat[maxRow][midCol + 1] : -1;

            if (mat[maxRow][midCol] > leftNeighbor && mat[maxRow][midCol] > rightNeighbor) {
                // Found the 2D Peak
                return {maxRow, midCol};
            } 
            else if (mat[maxRow][midCol] < leftNeighbor) {
                // If left neighbor is bigger, a peak must exist on the left side
                high = midCol - 1;
            } 
            else {
                // If right neighbor is bigger, move to the right side
                low = midCol + 1;
            }
        }

        return {-1, -1};
    }
};
