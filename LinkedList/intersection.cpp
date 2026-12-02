#include <bits/stdc++.h>
using namespace std;

class ListNode {
public:
    int data;
    ListNode* next;

    // Create a linked list node with the given data value.
    ListNode(int value) {
        data = value;
        next = nullptr;
    }
};

class Solution {
public:

    // Find the first common node using pointer switching.
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {

        // Start one pointer at each linked list.
        ListNode* first = headA;
        ListNode* second = headB;

        // Continue until both pointers refer to the same node.
        while (first != second) {

            // Move first forward; after reaching the end of list A,
            // continue from the beginning of list B.
            first = (first == nullptr) ? headB : first->next;

            // Move second forward; after reaching the end of list B,
            // continue from the beginning of list A.
            second = (second == nullptr) ? headA : second->next;
        }

        // Both pointers either meet at the intersection node
        // or become nullptr when no intersection exists.
        return first;
    }
};


// Create a linked list from the given values.
ListNode* createList(vector<int>& values) {
    if (values.empty()) {
        return nullptr;
    }

    // Create the first node and use it as the head.
    ListNode* head = new ListNode(values[0]);
    ListNode* tail = head;

    // Attach the remaining nodes in their given order.
    for (int index = 1; index < (int)values.size(); index++) {
        tail->next = new ListNode(values[index]);
        tail = tail->next;
    }

    return head;
}


// Connect the end of the list to a shared suffix.
// This creates an actual intersection between the two lists.
void appendShared(ListNode* head, ListNode* shared) {
    ListNode* tail = head;

    // Move to the last node of the current list.
    while (tail->next != nullptr) {
        tail = tail->next;
    }

    // Both lists now point to the same shared nodes.
    tail->next = shared;
}


// Driver code.
int main() {

    // Nodes unique to the first linked list.
    vector<int> a = {4, 1};

    // Nodes unique to the second linked list.
    vector<int> b = {5, 6, 1};

    // Nodes shared by both linked lists.
    vector<int> common = {8, 4, 5};

    ListNode* headA = createList(a);
    ListNode* headB = createList(b);
    ListNode* shared = createList(common);

    // Attach the same nodes to both lists to create an intersection.
    appendShared(headA, shared);
    appendShared(headB, shared);

    Solution solution;

    // Find the first common node.
    ListNode* answer = solution.getIntersectionNode(headA, headB);

    // Print the intersection value, or -1 if no intersection exists.
    cout << (answer == nullptr ? -1 : answer->data) << endl;

    return 0;
}