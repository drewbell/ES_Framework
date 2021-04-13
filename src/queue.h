/*
  queue.cpp - a basic queue implementation using Templates in C++
  Code based on: https://www.techiedelight.com/queue-implementation-using-templates-cpp/ 
  Adapted by Drew Bell, 3/29/2021
  Amber Agriculture, Inc. 
*/

#ifndef _AMBER_QUEUE_H
#define _AMBER_QUEUE_H

// Define the default capacity of the queue
//#define TEST_QUEUE

#ifdef TEST_QUEUE
  // these includes aren't compatible with the particle compiler, so only include
  // them for local testing compiled with g++. Otherwise, include Particle.h
  #include <iostream>
  #include <cstdlib>
  using namespace std;
#else 
  #include "Particle.h"
#endif

#define DEFAULT_QUEUE_SIZE 10

// A class to represent a queue
template <class X> class Queue {
  
  public:
    Queue(uint8_t size = DEFAULT_QUEUE_SIZE);     // constructor
    ~Queue();  // destructor 

    bool dequeue(X* itemPtr) volatile;
    bool enqueue(X x) volatile;
    bool peek(X* itemPtr) volatile;
    bool isEmpty(void) volatile;
    bool isFull(void) volatile;
    inline X* getBufferPtr(void) volatile { return arr; }
    inline uint8_t getQueueSize(void) volatile {return queueSize_; }
    inline uint8_t getCurrentIndex(void) volatile { return currentIndex_; }
    inline uint8_t getNumEntries(void) volatile { return numEntries_; }
    volatile int count;      // current size of the queue

  private:
    X *arr;         // array to store queue elements
    volatile uint8_t queueSize_;          // maximum capacity of the queue
    volatile uint8_t currentIndex_;       // "read-from" index 
    volatile uint8_t numEntries_;         // number of items in the queue 
};

#endif    // _AMBER_QUEUE_H

/*  
  queue.cpp - a basic queue implementation using Templates in C++
  Code based on: https://www.techiedelight.com/queue-implementation-using-templates-cpp/ 
  Adapted by Drew Bell, 3/29/2021
  Amber Agriculture, Inc. 

#ifndef _AMBER_QUEUE_H
#define _AMBER_QUEUE_H

// Define the default capacity of the queue
//#define TEST_QUEUE

#ifdef TEST_QUEUE
  // these includes aren't compatible with the particle compiler, so only include
  // them for local testing compiled with g++. Otherwise, include Particle.h
  #include <iostream>
  #include <cstdlib>
  using namespace std;
#else 
  #include "Particle.h"
#endif

#define DEFAULT_QUEUE_SIZE 10

// A class to represent a queue
template <class X> class Queue {
  
  public:
    Queue(int size = DEFAULT_QUEUE_SIZE);     // constructor
    ~Queue();  // destructor 

    bool dequeue(X* itemPtr) volatile;
    bool enqueue(X x) volatile;
    bool peek(X* itemPtr) volatile;
    int size(void) volatile;
    int getCapacity(void) volatile;
    bool isEmpty(void) volatile;
    bool isFull(void) volatile;
    inline X* getBufferPtr(void) volatile { return arr; }
    inline int getFront(void) volatile { return front; }
    inline int getRear(void) volatile { return rear; }
    inline int getCount(void) volatile { return count; }
    volatile int count;      // current size of the queue

  private:
    X *arr;         // array to store queue elements
    volatile int capacity;   // maximum capacity of the queue
    volatile int front;      // front points to the front element in the queue (if any)
    volatile int rear;       // rear points to the last element in the queue
};

#endif    // _AMBER_QUEUE_H

*/