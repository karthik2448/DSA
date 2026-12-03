#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int data;
    ListNode* next;

    ListNode(int value) {
        data = value;
        next = nullptr;
    }
};

class Solution {
public:
    // Rotates the linked list by k places using a circular connection 
    ListNode* rotateRight(ListNode* head, int k) {
        // Handle empty list, single node, or zero rotations
        if (head == nullptr || head->next == nullptr || k == 0) {
            return head;
        }

        int length = 1;
        ListNode* tail = head;

        // Locate the tail node while calculating list length
        while (tail->next != nullptr) {
            tail = tail->next;
            length++;
        }

        // Skip redundant complete rotation cycles
        k = k % length;
        if (k == 0) {
            return head;
        }

        // Link tail to head to form a temporary circle
        tail->next = head;

        int stepsToNewTail = length - k - 1;
        ListNode* newTail = head;

        // Traverse to locate the node that will serve as the new tail
        for (int step = 0; step < stepsToNewTail; step++) {
            newTail = newTail->next;
        }

        // Pinpoint the new head node next to the new tail
        ListNode* newHead = newTail->next;

        // Break the circular reference to restore linear list structure
        newTail->next = nullptr;

        return newHead;
    }
};

ListNode* buildList(vector<int>& values) {
    if (values.empty()) {
        return nullptr;
    }

    ListNode* head = new ListNode(values[0]);
    ListNode* current = head;

    for (int i = 1; i < (int)values.size(); i++) {
        current->next = new ListNode(values[i]);
        current = current->next;
    }

    return head;
}

void printList(ListNode* head) {
    ListNode* current = head;

    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << endl;
}

/* Driver code entry point */
int main() {
    vector<int> values = {1, 2, 3, 4, 5};
    int k = 2;

    ListNode* head = buildList(values);
    Solution solution;
    ListNode* answer = solution.rotateRight(head, k);

    printList(answer);
    return 0;
}