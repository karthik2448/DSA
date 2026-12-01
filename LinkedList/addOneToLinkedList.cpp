#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = nullptr;
    }
};

class Solution {
private:
    // Reverse a singly linked list and return the new head.
    Node* reverseList(Node* head) {
        // Previous pointer starts as null before reversal begins.
        Node* prev = nullptr;

        // Current pointer scans the original chain.
        Node* current = head;

        // Run one traversal and flip every next pointer.
        while (current != nullptr) {
            // Store the next node before pointer redirection.
            Node* front = current->next;

            // Reverse the current link.
            current->next = prev;

            // Shift both pointers forward.
            prev = current;
            current = front;
        }

        // Previous pointer becomes the new head.
        return prev;
    }
public:
    // Add one to the linked-list number by reversing twice.
    Node* addOne(Node* head) {
        // Reverse the list so addition starts from the 
       // least significant digit.
        head = reverseList(head);

        // Carry starts as one because the task adds one.
        int carry = 1;

        // Current pointer walks through the reversed list.
        Node* current = head;

        // Previous pointer helps in tail extension after traversal end.
        Node* prev = nullptr;

        // Continue while nodes remain and carry still needs propagation.
        while (current != nullptr && carry > 0) {
            // Add carry to the current digit.
            int sum = current->data + carry;

            // Store the updated digit.
            current->data = sum % 10;

            // Move carry to the next position.
            carry = sum / 10;

            // Move traversal pointers forward.
            prev = current;
            current = current->next;
        }

        // Attach one extra node when carry remains after the last node.
        if (carry > 0) {
            prev->next = new Node(carry);
        }

        // Reverse again to restore the original digit order.
        head = reverseList(head);

        // Return the updated head.
        return head;
    }
};

// Build a linked list from an array of digits.
Node* buildList(const vector<int>& values) {
    Node* dummy = new Node(0);
    Node* tail = dummy;

    for (int value : values) {
        tail->next = new Node(value);
        tail = tail->next;
    }

    return dummy->next;
}

// Print the linked list in one line.
void printList(Node* head) {
    while (head != nullptr) {
        cout << head->data;

        if (head->next != nullptr) {
            cout << " ";
        }

        head = head->next;
    }

    cout << "\n";
}

// Run the reverse-based solution on a hard-coded sample.
int main() {
    vector<int> digits = {1, 5, 9};
    Node* head = buildList(digits);

    Solution solution;
    Node* answer = solution.addOne(head);

    printList(answer);
    return 0;
}
