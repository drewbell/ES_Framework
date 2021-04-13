/*
  queue.cpp - a basic queue implementation using Templates in C++
  Code based on Queue model in Ed Carryer's Events and Services Framework 
  Adapted by Drew Bell, 3/29/2021
  Amber Agriculture, Inc. 
*/

#include "queue.h"
#include "ES_Event.h"
#ifndef TEST_QUEUE
    //#include "Particle.h"
    #include "myEvents.h"
#endif
 
// Constructor to initialize a queue
template <class X> Queue<X>::Queue(uint8_t size) {
    arr = new X[size];  // TODO don't assume memory allocation succeeds
    queueSize_ = size - 1;  
    currentIndex_ = 0;
    numEntries_ = 0;
}

template <class X> Queue<X>::~Queue(void) {
    delete[] arr;   // free the entire array the arr is pointing to
}   
 
// Utility function to dequeue the front element
// returns true if an item was dequeued
template <class X> bool Queue<X>::dequeue(X* itemPtr) volatile {
    bool itemDequeued = false; 

    if (!isEmpty()) {   // don't allow underflow (dequeue when no item in queue)
        Log.info("before dequeue ATOMIC_BLOCK, ptr=0x%p", arr);
        delay(50);
        ATOMIC_BLOCK(){
            *itemPtr = arr[1 + currentIndex_];
            currentIndex_++;    // inc the index

            // do the modulo only if we need to
            if (currentIndex_ >= queueSize_) {
                currentIndex_ = currentIndex_ % queueSize_;
            }
            --numEntries_;
            itemDequeued = true; 
        }
        Log.info("after dequeue ATOMIC_BLOCK, ptr=0x%p", arr);
    }
    return itemDequeued;
}
 
// Utility function to add an item to the queue
template <class X> bool Queue<X>::enqueue(X item) volatile {
    bool retval = false; 

    // check for queue overflow
    if (numEntries_ < queueSize_) {
        Log.info("before enqueue ATOMIC_BLOCK (i=%d,#=%d,sz=%d,ptr=0x%p)", 
            currentIndex_, numEntries_, queueSize_, arr);
        delay(50);
        ATOMIC_BLOCK(){
            arr[1 + ((currentIndex_ + numEntries_) % queueSize_)] = item;
            numEntries_++;
            retval = true;
        }
        Log.info("after enqueue ATOMIC_BLOCK (i=%d,#=%d,sz=%d,ptr=0x%p)", 
            currentIndex_, numEntries_, queueSize_, arr);
        delay(50);
    }
    return retval;
}
 
// Utility function to return the front element of the queue
template <class X> bool Queue<X>::peek(X* itemPtr) volatile {
    bool retval = false;

    if (!isEmpty()) {
        *itemPtr = arr[1 + currentIndex_];
        retval = true;
    }

    return retval;
}
 
// Utility function to check if the queue is empty or not
template <class X> bool Queue<X>::isEmpty(void) volatile {
    return !numEntries_;
}
 
// Utility function to check if the queue is full or not
template <class X> bool Queue<X>::isFull(void) volatile {
    return numEntries_ >= queueSize_;
}

// note to self: 
// compile this with "g++ src/queue.cpp -o src/queue", then run with ./queue.exe
#ifdef TEST_QUEUE
int main() {
    // create a queue of capacity 4
    const uint8_t kQueueSize = 4;
    Queue<string> q(kQueueSize);
    string dq; 
    string peek; 
    
    bool hasElems = q.peek(&peek);
    cout << "The queue has elements: " << hasElems << endl << endl;
    
    cout << "The queue has " << q.getNumEntries() << " element(s)." << endl;
    q.enqueue("a");
    cout << "The queue has " << q.getNumEntries() << " element(s)." << endl;
    q.enqueue("b");
    cout << "The queue has " << q.getNumEntries() << " element(s)." << endl;
    q.enqueue("c");
    cout << "The queue has " << q.getNumEntries() << " element(s)." << endl << endl;

    hasElems = q.peek(&peek);
    cout << "The queue has elements: " << hasElems << endl;
    cout << "The front element is " << peek << endl;

    q.dequeue(&dq);
    cout << dq << " dequeued" << endl;
 
    q.enqueue("d");
 
    cout << "The queue size is " << q.getNumEntries() << endl;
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

    cout << endl << "Testing a full queue:" << endl;
    const uint8_t kOverflow = kQueueSize + 2;
    string arr[kOverflow] = {"0", "1", "2", "3", "4", "5"};

    for (int i = 0; i < kOverflow; i++) {
        string arr[kOverflow] = {"0", "1", "2", "3", "4", "5"};
        cout << "The queue has " << q.getNumEntries() << " element(s)." << endl;
        bool ok = q.enqueue(arr[i]);
        if (!ok) {
            cout << "Queueing of " << arr[i] << " failed, " << q.getNumEntries() << " element(s) queued." << endl;
        }

    }
    
    cout << "Midway: The queue has " << q.getNumEntries() << " element(s)." << endl;
    
    for (int i = 0; i < kOverflow; i++) {
        if(q.dequeue(&dq)) {
            cout << dq << " dequeued" << endl;
        } else {
            cout << "nothing dequeued" << endl;
        }
    }
        
    cout << "Done: The queue has " << q.getNumEntries() << " element(s)." << endl;

    return 0;
}

#endif

template class Queue<ES_Event>; // tell compiler which template we'll use 

/*
  queue.cpp - a basic queue implementation using Templates in C++
  Code based on https://www.techiedelight.com/queue-implementation-using-templates-cpp/
  Adapted by Drew Bell, 3/29/2021
  Amber Agriculture, Inc. 

#include "queue.h"
#include "ES_Event.h"
#ifndef TEST_QUEUE
    //#include "Particle.h"
    #include "myEvents.h"
#endif
 
// Constructor to initialize a queue
template <class X> Queue<X>::Queue(int size) {
    arr = new X[size];  // TODO don't assume memory allocation succeeds
    capacity = size;
    front = 0;
    rear = -1;
    count = 0;
    size = 0;
}

template <class X> Queue<X>::~Queue(void) {
    delete[] arr;   // free the entire array the arr is pointing to
}   
 
// Utility function to dequeue the front element
template <class X> bool Queue<X>::dequeue(X* itemPtr) volatile {
    bool retval = false; 

    if (!isEmpty()) {   // don't allow underflow (dequeue when no item in queue)
        ATOMIC_BLOCK(){
            *itemPtr = arr[front];
            front = (front + 1) % capacity;
            count--;
            retval = true;
        }
    }
    #ifndef TEST_QUEUE
    //Log.info("dequeue:front=%d,rear=%d,count=%d,capacity=%d,retval=%d", 
    //        front, rear, count, capacity, retval);
    #endif 
    return retval;
}
 
// Utility function to add an item to the queue
template <class X> bool Queue<X>::enqueue(X item) volatile {
    bool retval = false; 

    // check for queue overflow
    if (!isFull()) {
        ATOMIC_BLOCK(){
            rear = (rear + 1) % capacity;
            arr[rear] = item;
            count++;
            retval = true;
        }
    }
    #ifndef TEST_QUEUE
    //Log.info("enqueue:front=%d,rear=%d,count=%d,capacity=%d,retval=%d", 
    //        front, rear, count, capacity, retval);
    #endif 
    return retval;
}
 
// Utility function to return the front element of the queue
template <class X> bool Queue<X>::peek(X* itemPtr) volatile {
    bool retval = false;

    if (!isEmpty()) {
        *itemPtr = arr[front];
        retval = true;
    }
    #ifndef TEST_QUEUE
    //Log.info("peek:front=%d,rear=%d,count=%d,capacity=%d,retval=%d", 
    //        front, rear, count, capacity, retval);
    #endif 

    return retval;
}
 
// Utility function to return the size (number of items enqueued) of the queue
template <class X> int Queue<X>::size(void) volatile {
    #ifndef TEST_QUEUE
    //Log.info("size:front=%d,rear=%d,count=%d,capacity=%d", 
    //        front, rear, count, capacity);
    #endif 
    return count;
}

// Utility function to return the capacity of the queue
template <class X> int Queue<X>::getCapacity(void) volatile {
    #ifndef TEST_QUEUE
    //Log.info("getCapacity:front=%d,rear=%d,count=%d,capacity=%d", 
    //        front, rear, count, capacity);
    #endif 
    return capacity;
}

// Utility function to check if the queue is empty or not
template <class X> bool Queue<X>::isEmpty(void) volatile {
    #ifndef TEST_QUEUE
    //Log.info("isEmpty:front=%d,rear=%d,count=%d,capacity=%d,size()=%d", 
    //        front, rear, count, capacity, size());
    #endif 
    return (size() == 0);
}
 
// Utility function to check if the queue is full or not
template <class X> bool Queue<X>::isFull(void) volatile {
    #ifndef TEST_QUEUE
    //Log.info("isFull:front=%d,rear=%d,count=%d,capacity=%d,isFull()=%d", 
    //        front, rear, count, capacity, size()==capacity);
    #endif 
    return (size() == capacity);
}
 

// note to self: 
// compile this with "g++ src/queue.cpp -o src/queue", then run with ./queue.exe
#ifdef TEST_QUEUE
int main() {
    // create a queue of capacity 4
    const uint8_t kQueueSize = 4;
    Queue<string> q(kQueueSize);
    string dq; 
    string peek; 
    
    bool hasElems = q.peek(&peek);
    cout << "The queue has elements: " << hasElems << endl << endl;
    
    cout << "The queue has " << q.getNumEntries() << " element(s)." << endl;
    q.enqueue("a");
    cout << "The queue has " << q.getNumEntries() << " element(s)." << endl;
    q.enqueue("b");
    cout << "The queue has " << q.getNumEntries() << " element(s)." << endl;
    q.enqueue("c");
    cout << "The queue has " << q.getNumEntries() << " element(s)." << endl << endl;

    hasElems = q.peek(&peek);
    cout << "The queue has elements: " << hasElems << endl;
    cout << "The front element is " << peek << endl;

    q.dequeue(&dq);
    cout << dq << " dequeued" << endl;
 
    q.enqueue("d");
 
    cout << "The queue size is " << q.getNumEntries() << endl;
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

    cout << endl << "Testing a full queue:" << endl;
    const uint8_t kOverflow = kQueueSize + 2;
    string arr[kOverflow] = {"0", "1", "2", "3", "4", "5"};

    for (int i = 0; i < kOverflow; i++) {
        string arr[kOverflow] = {"0", "1", "2", "3", "4", "5"};
        cout << "The queue has " << q.getNumEntries() << " element(s)." << endl;
        bool ok = q.enqueue(arr[i]);
        if (!ok) {
            cout << "Queueing of " << arr[i] << " failed, " << q.getNumEntries() << " element(s) queued." << endl;
        }

    }
    
    cout << "Midway: The queue has " << q.getNumEntries() << " element(s)." << endl;
    
    for (int i = 0; i < kOverflow; i++) {
        if(q.dequeue(&dq)) {
            cout << dq << " dequeued" << endl;
        } else {
            cout << "nothing dequeued" << endl;
        }
    }
        
    cout << "Done: The queue has " << q.getNumEntries() << " element(s)." << endl;

    return 0;
}

#endif

template class Queue<ES_Event>; // tell compiler which template we'll use 
*/