#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

int getLength(Node* head) {
    int length = 0;
    while (head) {
        length++;
        head = head->next;
    }
    return length;
}

Node* getIntersectionNode(Node* head1, Node* head2) {
    int len1 = getLength(head1);
    int len2 = getLength(head2);

    // Advance the longer list's pointer so both have equal remaining length
    if (len1 > len2) {
        int diff = len1 - len2;
        while (diff--) head1 = head1->next;
    } else {
        int diff = len2 - len1;
        while (diff--) head2 = head2->next;
    }

    // Move both pointers until they meet or end is reached
    while (head1 && head2) {
        if (head1 == head2) 
            return head1;
        head1 = head1->next;
        head2 = head2->next;
    }

    return nullptr;
}

// Helper to print list from a node
void printList(Node* head) {
    while (head) {
        cout << head->data;
        if (head->next) cout << "->";
        head = head->next;
    }
    cout << "\n";
}

int main() {
    // Creating two linked lists:

    // List 1: 1->2->3
    Node* head1 = new Node{1, nullptr};
    head1->next = new Node{2, nullptr};
    head1->next->next = new Node{3, nullptr};

    // List 2: 10->20
    Node* head2 = new Node{10, nullptr};
    head2->next = new Node{20, nullptr};

    // Creating common part: 30->40->50
    Node* common = new Node{30, nullptr};
    common->next = new Node{40, nullptr};
    common->next->next = new Node{50, nullptr};

    // Connecting common part
    head1->next->next->next = common;
    head2->next->next = common;

    cout << "List 1: ";
    printList(head1);

    cout << "List 2: ";
    printList(head2);

    Node* intersection = getIntersectionNode(head1, head2);
    if (intersection)
        cout << "Intersection at node with data: " << intersection->data << "\n";
    else
        cout << "No intersection\n";

    return 0;
}
