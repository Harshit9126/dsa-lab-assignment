#include <iostream>
using namespace std;

class Queue {
    int *arr;
    int front, rear, capacity;
public:
    Queue(int size) {
        arr = new int[size];
        front = 0;
        rear = -1;
        capacity = size;
    }
    ~Queue() {
        delete[] arr;
    }
    void enqueue(int x) {
        if (rear == capacity - 1) return;
        arr[++rear] = x;
    }
    int dequeue() {
        if (front > rear) return -1;
        return arr[front++];
    }
    int size() {
        return rear - front + 1;
    }
    bool empty() {
        return front > rear;
    }
    void reset() {
        front = 0;
        rear = -1;
    }
};

class StackUsingOneQueue {
    Queue q;
public:
    StackUsingOneQueue(int size): q(size) {}

    void push(int x) {
        int sz = q.size();
        q.enqueue(x);
        for (int i = 0; i < sz; i++) {
            int val = q.dequeue();
            q.enqueue(val);
        }
    }

    int pop() {
        if (q.empty()) return -1;
        return q.dequeue();
    }

    bool empty() {
        return q.empty();
    }
};

int main() {
    StackUsingOneQueue s(100);

    s.push(10);
    s.push(20);
    s.push(30);

    cout << s.pop() << "\n"; // 30
    cout << s.pop() << "\n"; // 20
    s.push(40);
    cout << s.pop() << "\n"; // 40
    cout << s.pop() << "\n"; // 10
    cout << s.pop() << "\n"; // -1 (empty)

    return 0;
}
