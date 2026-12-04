#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* random;

    // Constructor initializes the node value and both pointers.
    Node(int value) {
        data = value;
        next = nullptr;
        random = nullptr;
    }
};

class Solution {
public:
    // Function to clone a linked list using interleaved nodes.
    Node* copyRandomList(Node* head) {
        // An empty list has no nodes to clone.
        if (head == nullptr) {
            return nullptr;
        }

        Node* current = head;

        // Insert each cloned node immediately after its original node.
        // This places every original node next to its clone, making the
        // corresponding target of each random pointer easy to locate.
        while (current != nullptr) {
            Node* clonedNode = new Node(current->data);

            clonedNode->next = current->next;
            current->next = clonedNode;

            // Move to the next original node, skipping the clone.
            current = clonedNode->next;
        }

        current = head;

        // Set the random pointer of every cloned node.
        // If original->random points to X, then original->random->next
        // points to X's clone because the nodes are interleaved.
        while (current != nullptr) {
            if (current->random != nullptr) {
                current->next->random = current->random->next;
            }

            // Move to the next original node.
            current = current->next->next;
        }

        current = head;
        Node* clonedHead = head->next;

        // Separate the interleaved structure back into the original
        // and cloned linked lists while restoring the original links.
        while (current != nullptr) {
            Node* clonedNode = current->next;

            // Restore the original node's next pointer.
            current->next = clonedNode->next;

            // Connect the clone to the next clone, if one exists.
            if (clonedNode->next != nullptr) {
                clonedNode->next = clonedNode->next->next;
            }

            // Move to the next original node.
            current = current->next;
        }

        // The first cloned node is the head of the copied list.
        return clonedHead;
    }
};

// Function creates a linked list and assigns its random pointers.
Node* createList(vector<int>& values, vector<int>& randomIndex) {
    if (values.empty()) {
        return nullptr;
    }

    vector<Node*> nodes;

    // Create all nodes first so every random-pointer target
    // is available before the links are assigned.
    for (int value : values) {
        nodes.push_back(new Node(value));
    }

    // Connect consecutive nodes to form the normal linked-list chain.
    for (int index = 0; index + 1 < (int)nodes.size(); index++) {
        nodes[index]->next = nodes[index + 1];
    }

    // Assign each random pointer using the given target index.
    // A value of -1 means the random pointer remains null.
    for (int index = 0; index < (int)nodes.size(); index++) {
        if (randomIndex[index] != -1) {
            nodes[index]->random = nodes[randomIndex[index]];
        }
    }

    return nodes[0];
};

// Function prints each node's data along with its random-pointer index.
void printList(Node* head) {
    unordered_map<Node*, int> indexMap;
    Node* current = head;
    int index = 0;

    // Store the position of every node so each random pointer
    // can be displayed using its corresponding index.
    while (current != nullptr) {
        indexMap[current] = index++;
        current = current->next;
    }

    current = head;

    // Print each node in the format [data, randomIndex].
    while (current != nullptr) {
        int randomIdx = current->random
                            ? indexMap[current->random]
                            : -1;

        cout << "[" << current->data << "," << randomIdx << "]";

        if (current->next != nullptr) {
            cout << " ";
        }

        current = current->next;
    }
}

// Driver code.
int main() {
    vector<int> values = {7, 13, 11, 10, 1};
    vector<int> randomIndex = {-1, 0, 4, 2, 0};

    Node* head = createList(values, randomIndex);

    Solution sol;
    Node* clonedHead = sol.copyRandomList(head);

    printList(clonedHead);

    return 0;
}