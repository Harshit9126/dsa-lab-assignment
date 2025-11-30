#include <iostream>
using namespace std;

class Stack {
    int *arr;
    int top;
    int capacity;
public:
    Stack(int size) {
        arr = new int[size];
        top = -1;
        capacity = size;
    }

    ~Stack() {
        delete[] arr;
    }

    void push(int x) {
        if (top == capacity - 1) return;
        arr[++top] = x;
    }

    int pop() {
        if (top == -1) return -1;
        return arr[top--];
    }

    int peek() {
        if (top == -1) return -1;
        return arr[top];
    }

    bool empty() {
        return top == -1;
    }
};

int main() {
    int n;
    cin >> n;
    int temperatures[n];
    for (int i = 0; i < n; i++) cin >> temperatures[i];

    int answer[n];
    for (int i = 0; i < n; i++) answer[i] = 0;

    Stack s(n);

    for (int i = 0; i < n; i++) {
        while (!s.empty() && temperatures[i] > temperatures[s.peek()]) {
            int idx = s.pop();
            answer[idx] = i - idx;
        }
        s.push(i);
    }

    for (int i = 0; i < n; i++) cout << answer[i] << " ";
    cout << "\n";

    return 0;
}
