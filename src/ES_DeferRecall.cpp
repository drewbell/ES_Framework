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

#include "ES_DeferRecall.h"

bool DeferralQueue::init(void){
    bool success = true;
    if (postFunction_ == NULL) {
        log.error("deferral queue servicePostFunction was nullptr!");
        success = false;
    }
    return success;
}

bool DeferralQueue::defer(ES_Event thisEvent){
    bool deferred = queue_.enqueue(thisEvent);
    log.info("Deferring event=(%d,%lu), result=%d, queue_cap=%d/%d",
            thisEvent.EventType, thisEvent.EventParam, deferred,
            queue_.getNumEntries(), queue_.getQueueSize());
    return deferred;
}

/* this is fancy function that automatically posts all of the deferred events
 * to a function provided in the constructor.
 * @return bool: true if at least one event was recalled
 */
bool DeferralQueue::recallAll(void){
    ES_Event recalledEvent;
    bool atLeastOneEventRecalled = false;

    log.trace("events in deferralQueue = %d", queue_.getNumEntries());

    while(1) {
        if(recallOne(recalledEvent)) {
            atLeastOneEventRecalled = true;
        } else {
            log.info("No event recalled, ending recallAll");
            break;
        }
    }
    log.trace("leaving recallAll(), atLeastOneEventRecalled=%d", atLeastOneEventRecalled);

    return atLeastOneEventRecalled;
}

/* this is a basic method to manually recall Events one-by-one.
 * returns true if an event is dequeued. However, posting is blind, so if an
 * event is recalled but posting fails, then the return value is still true
 * NOTE: recalled events are posted blindly, so they will be dropped if the
 * receiving service queue is full
 * @param ES_Event&: given as the event dequeued, or if one is not dequeued, ES_NO_EVENT
 * @return bool: true if an event is dequeued
 */
bool DeferralQueue::recallOne(ES_Event& thisEvent) {
    bool eventDequeued = queue_.dequeue(&thisEvent);

    if (eventDequeued) {
        bool postResult = postFunction_(thisEvent);
        log.info("recalled dequeuedEvent=%d,%lu, postResult=%d",
                thisEvent.EventType, thisEvent.EventParam, postResult);
    } else {
        thisEvent = {ES_NO_EVENT, 0};
        log.info("No more events to recall");
    }

    return eventDequeued;
}