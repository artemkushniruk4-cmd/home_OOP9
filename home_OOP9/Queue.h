#ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>
#include <iostream>

template <typename T>
class Queue {
private:
    T* data;          
    int* priority;    
    int count;        
    int capacity;    
    int grow;         

    void resize(int newSize) {
        if (newSize <= capacity)
            return;

        int newCap = capacity;
        while (newCap < newSize)
            newCap += grow;

        T* newData = new T[newCap];
        int* newPriority = new int[newCap];

        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
            newPriority[i] = priority[i];
        }

        delete[] data;
        delete[] priority;

        data = newData;
        priority = newPriority;
        capacity = newCap;
    }

public:

    Queue(int growValue = 2)
        : count(0), capacity(0), grow(growValue)
    {
        data = nullptr;
        priority = nullptr;
    }

    ~Queue() {
        delete[] data;
        delete[] priority;
    }

    void push(const T& value, int pr) {
        resize(count + 1);

        int pos = 0;
        while (pos < count&& priority[pos] >= pr)
            pos++;

        for (int i = count; i > pos; i--) {
            data[i] = data[i - 1];
            priority[i] = priority[i - 1];
        }

        data[pos] = value;
        priority[pos] = pr;
        count++;
    }

    void pop() {
        if (count == 0)
            throw std::out_of_range("Queue is empty");

        for (int i = 0; i < count - 1; i++) {
            data[i] = data[i + 1];
            priority[i] = priority[i + 1];
        }

        count--;
    }

    T& GetElem() {
        if (count == 0)
            throw std::out_of_range("Queue is empty");
        return data[0];
    }

    void clear() {
        count = 0;
    }

    bool IsEmptyQ() const {
        return count == 0;
    }

    int GetNO() const {
        return count;
    }

    void print() const {
        std::cout << "Queue: ";
        for (int i = 0; i < count; i++)
            std::cout << "(" << data[i] << ", pr=" << priority[i] << ") ";
        std::cout << "\n";
    }
};

#endif
