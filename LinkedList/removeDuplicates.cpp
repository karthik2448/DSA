#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;

    // Constructor for a doubly linked list node.
    Node(int value) {
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

class Solution {
public:
    // Removes duplicate values from a sorted doubly linked list.
    Node* removeDuplicates(Node* head) {
        Node* current = head;

        // Compare each node with its next adjacent node.
        while (current != nullptr && current->next != nullptr) {
            if (current->data == current->next->data) {
                Node* duplicate = current->next;

                // Remove the duplicate node from the forward link.
                current->next = duplicate->next;

                // Update the backward link of the next node.
                if (duplicate->next != nullptr) {
                    duplicate->next->prev = current;
                }

                delete duplicate;
            } else {
                // Move forward when adjacent values are different.
                current = current->next;
            }
        }

        return head;
    }
};

// Creates a doubly linked list from the given array.
Node* createList(vector<int>& arr) {
    if (arr.empty()) {
        return nullptr;
    }

    Node* head = new Node(arr[0]);
    Node* tail = head;

    for (int index = 1; index < (int)arr.size(); index++) {
        Node* node = new Node(arr[index]);

        tail->next = node;
        node->prev = tail;

        tail = node;
    }

    return head;
}

// Prints the doubly linked list from head to tail.
void printList(Node* head) {
    Node* current = head;

    while (current != nullptr) {
        cout << current->data;

        if (current->next != nullptr) {
            cout << " ";
        }

        current = current->next;
    }
}

// Driver code.
int main() {
    vector<int> arr = {1, 1, 2, 2, 3, 4, 4};
    Node* head = createList(arr);

    Solution sol;
    head = sol.removeDuplicates(head);

    printList(head);
    return 0;
}