#include <iostream>
using namespace std;

int queue[5];
int front = -1;
int rear = -1;
int max_size = 5;

void enqueue() {
    int val;
    if (rear == max_size - 1) {
        cout << "Queue is full!" << endl;
    } else {
        if (front == -1) {
            front = 0;
        }
        cout << "Enter value: ";
        cin >> val;
        rear++;
        queue[rear] = val;
        cout << "Inserted successfully" << endl;
    }
}

void dequeue() {
    if (front == -1 || front > rear) {
        cout << "Queue is empty!" << endl;
    } else {
        cout << "Deleted element: " << queue[front] << endl;
        front++;
    }
}

void display() {
    if (front == -1 || front > rear) {
        cout << "Queue is empty!" << endl;
    } else {
        cout << "Queue elements are: ";
        for (int i = front; i <= rear; i++) {
            cout << queue[i] << " ";
        }
        cout << endl;
    }
}

int main() {
    int ch;
    while (1) {
        cout << "\n1.Enqueue\n2.Dequeue\n3.Display\n4.Exit" << endl;
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                enqueue();
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                return 0;
            default:
                cout << "Wrong choice!" << endl;
        }
    }
    return 0;
}