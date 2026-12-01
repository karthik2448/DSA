#include <bits/stdc++.h>
using namespace std;

class ListNode {
public:
    int data;
    ListNode* next;

    ListNode(int value) {
        data = value;
        next = nullptr;
    }
};

class Solution {
public:
    // Function to find cycle start using Floyd algorithm.
    ListNode* findStartingPoint(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;

        // Detect cycle by moving pointers at different speeds.
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast) {
                slow = head;

                // Move both pointers equally to reach cycle entry.
                while (slow != fast) {
                    slow = slow->next;
                    fast = fast->next;
                }

                return slow;
            }
        }

        return nullptr;
    }
};

// Function to build linked list and connect tail using position.
ListNode* buildList(vector<int>& values, int pos) {
    if (values.empty()) return nullptr;

    vector<ListNode*> nodes;
    for (int value : values) {
        nodes.push_back(new ListNode(value));
    }

    for (int index = 0; index + 1 < (int)nodes.size(); index++) {
        nodes[index]->next = nodes[index + 1];
    }

    if (pos >= 0) {
        nodes.back()->next = nodes[pos];
    }

    return nodes[0];
}

// Driver code.
int main() {
    vector<int> values = {3, 2, 0, -4};
    int pos = 1;
    ListNode* head = buildList(values, pos);

    Solution sol;
    ListNode* answer = sol.findStartingPoint(head);

    if (answer == nullptr) cout << "null";
    else cout << answer->data;

    return 0;
}