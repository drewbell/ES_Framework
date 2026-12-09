/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * queue.cpp - a basic queue implementation using Templates in C++
 * Code based on Queue model in Ed Carryer's Events and Services Framework
 * Adapted by Drew Bell, 3/29/2021
 * Amber Agriculture, Inc.
 */


#include "queue.h"
#include "ES_Event.h"
#ifndef TEST_QUEUE
    // Automatically resolves to:
    // 1. examples/usage/myEvents.h (when building the example)
    // 2. MyProject/src/myEvents.h (when an app provides its own)
    // 3. Fallback defaults (if an app doesn't create one)
    #if defined(__has_include)
    #if __has_include("myEvents.h")
        #include "myEvents.h"
    #else
        #include "myEvents_Default.h"
    #endif
    #else
    #include "myEvents_Default.h"
    #endif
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
        #ifndef TEST_QUEUE
        ATOMIC_BLOCK(){
        #endif
            *itemPtr = arr[1 + currentIndex_];
            currentIndex_++;    // inc the index

            // do the modulo only if we need to
            if (currentIndex_ >= queueSize_) {
                currentIndex_ = currentIndex_ % queueSize_;
            }
            numEntries_--;
            itemDequeued = true;
        #ifndef TEST_QUEUE
        }
        #endif
    }
    return itemDequeued;
}

// Utility function to add an item to the queue
template <class X> bool Queue<X>::enqueue(X item) volatile {
    bool retval = false;

    // check for queue overflow
    if (numEntries_ < queueSize_) {
        #ifndef TEST_QUEUE
        ATOMIC_BLOCK(){
        #endif
            arr[1 + ((currentIndex_ + numEntries_) % queueSize_)] = item;
            numEntries_++;
            retval = true;
        #ifndef TEST_QUEUE
        }
        #endif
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
// compile this with "g++ src/queue.cpp -o src/queue", then run with ./src/queue.exe
#ifdef TEST_QUEUE
int main() {
    // create a queue of capacity 4
    const uint8_t kQueueSize = 4;
    Queue<string> q(kQueueSize);
    string dq;
    string peek;

    bool hasElems = q.peek(&peek);
    cout << "The queue has elements: " << hasElems << endl << endl;

    cout << "The queue has " << (int) q.getNumEntries() << " element(s)." << endl;
    q.enqueue("a");
    cout << "The queue has " << (int) q.getNumEntries() << " element(s)." << endl;
    q.enqueue("b");
    cout << "The queue has " << (int) q.getNumEntries() << " element(s)." << endl;
    q.enqueue("c");
    cout << "The queue has " << (int) q.getNumEntries() << " element(s)." << endl << endl;

    hasElems = q.peek(&peek);
    cout << "The queue has elements: " << hasElems << endl;
    cout << "The front element is " << peek << endl;

    q.dequeue(&dq);
    cout << dq << " dequeued" << endl;

    q.enqueue("d");

    cout << "The queue size is " << (int) q.getNumEntries() << endl;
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

    bool testOk = true;
    for (int i = 0; i < kOverflow; i++) {
        string arr[kOverflow] = {"0", "1", "2", "3", "4", "5"};
        cout << "The queue has " << (int) q.getNumEntries() << " element(s)." << endl;
        bool ok = q.enqueue(arr[i]);
        if (!ok) {
            cout << "Queueing of " << arr[i] << " failed, " << (int) q.getNumEntries() << " element(s) queued." << endl;
        }
    }
    if (q.getNumEntries() != 3) {
        testOk = false;
    }

    cout << "Midway: The queue has " << (int) q.getNumEntries() << " element(s)." << endl;

    for (int i = 0; i < kOverflow; i++) {
        if(q.dequeue(&dq)) {
            cout << dq << " dequeued" << endl;
        } else {
            cout << "nothing dequeued" << endl;
        }
    }

    cout << "Done: The queue has " << (int) q.getNumEntries() << " element(s)." << endl;
    if (q.getNumEntries() != 0) {
        testOk = false;
    }

    cout << "Test Result: " << (testOk ? "PASS" : "FAIL") << endl;
    return 0;
}

#endif

template class Queue<ES_Event>; // tell compiler which template we'll use
