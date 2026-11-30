#include <bits/stdc++.h>
using namespace std;

class ListNode {
public:
    int data;
    ListNode* next;

    // Constructor for a linked list node
    ListNode(int value) : data(value), next(nullptr) {}
};

class Solution {
public:
    // Function to find middle node data using two pointers
    int findMiddle(ListNode* head) {
        // Move fast pointer two steps and slow pointer one step
        ListNode* slow = head;
        ListNode* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // Return middle node data
        return slow->data;
    }
};

// Function to build linked list from values
ListNode* buildList(vector<int>& values) {
    ListNode* head = new ListNode(values[0]);
    ListNode* tail = head;

    for (int i = 1; i < (int)values.size(); i++) {
        tail->next = new ListNode(values[i]);
        tail = tail->next;
    }

    return head;
}

// Driver code
int main() {
    vector<int> values = {1, 2, 3, 4, 5, 6};
    ListNode* head = buildList(values);

    Solution sol;
    cout << sol.findMiddle(head) << endl;

    return 0;
}