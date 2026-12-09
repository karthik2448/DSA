// C++ program to merge intervals using Linear Single Pass optimal approach
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> mergeOptimal(vector<vector<int>>& intervals) {
        int n = intervals.size();
        if (n <= 1) return intervals;

        // Sort intervals based on start times
        sort(intervals.begin(), intervals.end());
        vector<vector<int>> result;

        for (int i = 0; i < n; i++) {
            // If result is empty or current interval does not overlap with the last one
            if (result.empty() || result.back()[1] < intervals[i][0]) {
                result.push_back(intervals[i]);
            } 
            // If there is an overlap, merge by updating the end time of the last interval
            else {
                result.back()[1] = max(result.back()[1], intervals[i][1]);
            }
        }
        return result;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> intervals = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    vector<vector<int>> result = sol.mergeOptimal(intervals);

    cout << "Merged intervals: ";
    for (int i = 0; i < result.size(); i++) {
        cout << "[" << result[i][0] << ", " << result[i][1] << "] ";
    }
    cout << endl;
    return 0;
}