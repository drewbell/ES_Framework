/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_DeferRecall.h - a class built upon the queue template that allows for
 * temporarily deferring events and then recalling them at a later time
 * Created by Drew Bell, 3/30/2021
 * Amber Agriculture, Inc.
 */

#ifndef _ES_DEFER_RECALL_H
#define _ES_DEFER_RECALL_H

#include "Particle.h"
#include "ES_Service.h"
#include "ES_Event.h"
#include "queue.h"

/* USAGE NOTE:
 * The DeferralQeueue must be supplied a function to which to post events.
 * The function must take an ES_Event and return a boolean.
 *
 * Requiring this function allows for flexiblity to recall events to one
 * service (Example A) or to multiple (Example B).
 *
 * Example A: a simple 1-service recallPost function
 *    inline bool recallPost(ES_Event thisEvent) {return post(thisEvent); }
 * Example B: a multi-service recall post example
 *    bool recallPostToTwo(ES_Event thisEvent) {
 *        return (post(thisEvent) && cloudPtr->post(thisEvent);
 *
 * Pass the post function to the constructor initializer in this format:
 *    deferralQueue(8, &AerationFan::recallPost, *this) {}
  */

class DeferralQueue {
  public:

    typedef std::function<bool(ES_Event)> post_fn;

    // the post function here is a function pointer. This was chosen, rather
    // than a pointer to a service, so the future use of distribution lists
    // would be easier to integrate
    //DeferralQueue(uint8_t queueSize, bool (*postFunctionPtr)(ES_Event));
    //DeferralQueue(uint8_t queueSize, post_fn postFunction);
    DeferralQueue(uint8_t queueSize, post_fn postFunction,
            const char* logName = "app.dfq") : queue_(queueSize),
            postFunction_(postFunction), log(logName) {}

    // this templated passing of a handler allows for an object to pass
    // its own member as a non-static callback. The same idea is used in the
    // Particle deviceOS for timer callbacks in spark_wiring_timer.h
    // use: DeferralQueue dq(10, &MyClass::callback, *this);
    // NOTE: at this time, the handler must be a method of the class passed as
    //       the instance, not an inherited method from a superclass. If the
    //       desired post function is not a direct method, simply make a wrapper
    //         around the superclass
    template <typename T>
    DeferralQueue(uint8_t queueSize, bool (T::*handler)(ES_Event), T& instance,
        const char* logName = "app.dfq") : DeferralQueue(queueSize,
        std::bind(handler, &instance, std::placeholders::_1), logName) {}

    bool init(void);
    bool defer(ES_Event thisEvent);
    bool recallAll(void);
    bool recallOne(ES_Event& thisEvent);    // manual recall

  private:
    EventQueue queue_;
    post_fn postFunction_;

    Logger log;
};

#endif    // _ES_DEFER_RECALL_H
