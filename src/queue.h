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