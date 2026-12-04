#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int data;
    Node* next;

    ListNode(int value) {
        data = value;
        next = nullptr;
    }
};

class Solution {
public:
    // Function to merge two sorted linked lists.
    ListNode* mergeLists(ListNode* first, ListNode* second) {
        ListNode dummy(0);
        ListNode* tail = &dummy;

        while (first != nullptr && second != nullptr) {
            if (first->data<= second->data) {
                tail->next = first;
                first = first->next;
            } else {
                tail->next = second;
                second = second->next;
            }
            tail = tail->next;
        }

        tail->next = (first != nullptr) ? first : second;
        return dummy.next;
    }

    // Function to find middle predecessor and split list.
    ListNode* splitList(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head->next;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* second = slow->next;
        slow->next = nullptr;
        return second;
    }

    // Function to sort a linked list using merge sort.
    ListNode* sortList(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        ListNode* second = splitList(head);
        ListNode* left = sortList(head);
        ListNode* right = sortList(second);

        return mergeLists(left, right);
    }
};

// Function to create a linked list from an array.
ListNode* createList(vector<int>& arr) {
    if (arr.empty()) return nullptr;

    ListNode* head = new ListNode(arr[0]);
    ListNode* current = head;

    for (int index = 1; index < (int)arr.size(); index++) {
        current->next = new ListNode(arr[index]);
        current = current->next;
    }

    return head;
}

// Function to print linked list values.
void printList(ListNode* head) {
    ListNode* current = head;

    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) cout << " ";
        current = current->next;
    }
}

// Driver code.
int main() {
    vector<int> arr = {4, 2, 1, 3};
    ListNode* head = createList(arr);

    Solution sol;
    head = sol.sortList(head);

    printList(head);
    return 0;
}