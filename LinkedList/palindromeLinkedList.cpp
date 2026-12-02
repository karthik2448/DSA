#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int data;
    ListNode* next;
    ListNode(int value) { data = value; next = nullptr; }
};

class Solution {
private:
    // Function to reverse linked list links.
    ListNode* reverseList(ListNode* head) {
        ListNode* previous = nullptr;
        ListNode* current = head;
        // Reverse links one by one.
        while (current != nullptr) {
            ListNode* front = current->next;
            current->next = previous;
            previous = current;
            current = front;
        }
        return previous;
    }
public:
    // Function to check palindrome using second half reversal.
    bool isPalindrome(ListNode* head) {
        if (head == nullptr || head->next == nullptr) return true;
        ListNode* slow = head;
        ListNode* fast = head;
        // Move slow to middle node.
        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* secondHead = reverseList(slow->next);
        ListNode* first = head;
        ListNode* second = secondHead;
        // Compare first half and reversed second half.
        while (second != nullptr) {
            if (first->data != second->data) {
                slow->next = reverseList(secondHead);
                return false;
            }
            first = first->next;
            second = second->next;
        }
        slow->next = reverseList(secondHead);
        return true;
    }
};

// Function to create linked list from array.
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

// Driver code.
int main() {
    vector<int> arr = {1, 2, 2, 1};
    ListNode* head = createList(arr);
    Solution sol;
    cout << (sol.isPalindrome(head) ? "true" : "false");
    return 0;
}