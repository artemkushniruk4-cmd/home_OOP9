#include <iostream>
#include "Queue.h"

int main() {
    Queue<int> q;

    q.push(10, 1);
    q.push(20, 5);
    q.push(30, 3);
    q.push(40, 10); 

    q.print();

    std::cout << "Front element: " << q.GetElem() << "\n";

    q.pop();
    q.print();

    q.clear();
    std::cout << "Is empty? " << q.IsEmptyQ() << "\n";

    return 0;
}
