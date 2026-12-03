#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int data) { val = data; next = nullptr; }
};

class Solution {
public:
    // Function to merge sorted lists by relinking nodes.
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        while (list1 != nullptr && list2 != nullptr) {
            if (list1->val <= list2->val) {
                // Link smaller current node from first list.
                tail->next = list1;
                list1 = list1->next;
            } else {
                // Link smaller current node from second list.
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }
        // Attach remaining suffix from non-empty list.
        tail->next = (list1 != nullptr) ? list1 : list2;
        return dummy.next;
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
        cout << current->val;
        if (current->next != nullptr) cout << " ";
        current = current->next;
    }
}

// Driver code.
int main() {
    vector<int> arr1 = {1, 2, 4};
    vector<int> arr2 = {1, 3, 4};
    ListNode* list1 = createList(arr1);
    ListNode* list2 = createList(arr2);
    Solution sol;
    ListNode* head = sol.mergeTwoLists(list1, list2);
    printList(head);
    return 0;
}