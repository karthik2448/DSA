#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int value) {
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

class Solution {
public:
    // Find all pairs with target sum using two pointers.
    vector<pair<int, int>> findPairsWithGivenSum(Node* head, int target) {
        vector<pair<int, int>> answer;
        if (head == nullptr) {
            return answer;
        }

        Node* left = head;
        Node* right = head;

        // Move right pointer to final node.
        while (right->next != nullptr) {
            right = right->next;
        }

        // Move pointers inward until meeting or crossing.
        while (left != right && right->next != left) {
            int sum = left->data + right->data;

            if (sum == target) {
                answer.push_back({left->data, right->data});
                left = left->next;
                right = right->prev;
            } else if (sum < target) {
                left = left->next;
            } else {
                right = right->prev;
            }
        }

        return answer;
    }
};

// Build a doubly linked list from array values.
Node* buildList(vector<int>& values) {
    if (values.empty()) {
        return nullptr;
    }

    Node* head = new Node(values[0]);
    Node* tail = head;

    for (int index = 1; index < (int)values.size(); index++) {
        Node* node = new Node(values[index]);
        tail->next = node;
        node->prev = tail;
        tail = node;
    }

    return head;
}

// Driver code with a fixed sample.
int main() {
    vector<int> values = {1, 2, 4, 5, 6, 8};
    int target = 7;
    Node* head = buildList(values);

    Solution solution;
    vector<pair<int, int>> result = solution.findPairsWithGivenSum(head, target);

    for (auto pairValue : result) {
        cout << pairValue.first << " " << pairValue.second << endl;
    }

    return 0;
}
