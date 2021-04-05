/*
  queue.cpp - a basic queue implementation using Templates in C++
  Code based on https://www.techiedelight.com/queue-implementation-using-templates-cpp/
  Adapted by Drew Bell, 3/29/2021
  Amber Agriculture, Inc. 
*/

#include "queue.h"
#include "ES_Event.h"
#ifndef TEST_QUEUE
    #include "myEvents.h"
#endif
 
// Constructor to initialize a queue
template <class X> Queue<X>::Queue(int size) {
    arr = new X[size];
    capacity = size;
    front = 0;
    rear = -1;
    count = 0;
}

template <class X> Queue<X>::~Queue(void) {
    delete[] arr;   // free the entire array the arr is pointing to
}   
 
// Utility function to dequeue the front element
template <class X> bool Queue<X>::dequeue(X* itemPtr) volatile {
    bool retval = false; 

    if (!isEmpty()) {   // don't allow underflow (dequeue when no item in queue)
        *itemPtr = arr[front];
        front = (front + 1) % capacity;
        count--;
        retval = true;
    }
    return retval;
}
 
// Utility function to add an item to the queue
template <class X> bool Queue<X>::enqueue(X item) volatile {
    bool retval = false; 

    // check for queue overflow
    if (!isFull()) {
        rear = (rear + 1) % capacity;
        arr[rear] = item;
        count++;
        retval = true;
    }

    return retval;
}
 
// Utility function to return the front element of the queue
template <class X> bool Queue<X>::peek(X* itemPtr) volatile {
    bool retval = false;

    if (!isEmpty()) {
        *itemPtr = arr[front];
        retval = true;
    }

    return retval;
}
 
// Utility function to return the size (number of items enqueued) of the queue
template <class X> int Queue<X>::size(void) volatile {
    return count;
}

// Utility function to return the capacity of the queue
template <class X> int Queue<X>::getCapacity(void) volatile {
    return capacity;
}

// Utility function to check if the queue is empty or not
template <class X> bool Queue<X>::isEmpty(void) volatile {
    return (size() == 0);
}
 
// Utility function to check if the queue is full or not
template <class X> bool Queue<X>::isFull(void) volatile {
    return (size() == capacity);
}
 

// note to self: 
// compile this with "g++ src/queue.cpp -o src/queue", then run with ./queue.exe
#ifdef TEST_QUEUE
int main() {
    // create a queue of capacity 4
    Queue<string> q(4);
    string dq; 
    string peek; 
    
    bool hasElems = q.peek(&peek);
    cout << "The queue has elements: " << hasElems << endl << endl;
    
    cout << "The queue has " << q.size() << " element(s)." << endl;
    q.enqueue("a");
    cout << "The queue has " << q.size() << " element(s)." << endl;
    q.enqueue("b");
    cout << "The queue has " << q.size() << " element(s)." << endl;
    q.enqueue("c");
    cout << "The queue has " << q.size() << " element(s)." << endl << endl;

    hasElems = q.peek(&peek);
    cout << "The queue has elements: " << hasElems << endl;
    cout << "The front element is " << peek << endl;

    q.dequeue(&dq);
    cout << dq << " dequeued" << endl;
 
    q.enqueue("d");
 
    cout << "The queue size is " << q.size() << endl;
    q.dequeue(&dq);
    cout << dq << " dequeued" << endl;
    q.dequeue(&dq);
    cout << dq << " dequeued" << endl;
    q.dequeue(&dq);
    cout << dq << " dequeued" << endl;
 
    if (q.isEmpty()) {
        cout << "The queue is empty\n";
    }
    else {
        cout << "The queue is not empty\n";
    }
 
    return 0;
}

#endif

template class Queue<ES_Event>; // tell compiler which template we'll use 