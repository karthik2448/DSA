#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    /*
     * Finds the maximum number of children
     * that can be satisfied using greedy matching.
     */
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());

        // This pointer tracks the next child waiting for a cookie.
        int childIndex = 0;

        // This pointer tracks the next unused cookie.
        int cookieIndex = 0;

        // This stores how many children have been satisfied so far.
        int satisfiedChildren = 0;

        while (childIndex < g.size() && cookieIndex < s.size()) {
            // If this cookie is large enough,
            // it can satisfy the current child.
            if (s[cookieIndex] >= g[childIndex]) {
                satisfiedChildren++;
                childIndex++;
                cookieIndex++;
            } else {
                // This cookie is too small for the least greedy
                // remaining child, so it cannot help anyone later.
                cookieIndex++;
            }
        }

        return satisfiedChildren;
    }
};

// Driver code starts
int main() {
    vector<int> g = {1, 2, 3};
    vector<int> s = {1, 1};

    Solution sol;
    cout << sol.findContentChildren(g, s) << endl;

    return 0;
}