/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_Service.cpp - a base class for services to be converted into a derived
 * class and run on the ES_Scheduler
 * Created by Drew Bell, 12/3/2019
 * Amber Agriculture, Inc.
 */


#include "ES_Service.h"

ES_Event Service::runThisService(void){
    ES_Event returnEvent;
    returnEvent.EventType = ES_NO_EVENT;

    // make sure something is in the queue
    if (queue.getBufferPtr() == nullptr) {
        log.error("Queue pointer = nullptr");
        returnEvent.EventType = ES_ERROR;
    } else if (queue.isEmpty()) {
        log.trace("No more events in this queue");
    } else {
        ES_Event eventToRun;
        if (queue.dequeue(&eventToRun)) {
            log.trace("Service running event = %d,%lu.", eventToRun.EventType,
                    eventToRun.EventParam);
            returnEvent = run(eventToRun);
            log.trace("Service running event complete");
        } else {
            log.error("runThisService tried to dequeue an event from an empty queue");
        }
    }

    return returnEvent;
}

bool Service::post(ES_Event thisEvent){
    bool retval = queue.enqueue(thisEvent);
    if (retval) {
        log.trace("Posted Event with EventType = %d, %d/%d, index=%d.",
                thisEvent.EventType, queue.getNumEntries(), queue.getQueueSize(),
                queue.getCurrentIndex());
    } else {
        log.warn("Posting failed, already %d entries in %d item queue, index=%d.",
                queue.getNumEntries(), queue.getQueueSize(), queue.getCurrentIndex());
    }

    return retval;
}

uint8_t Service::hasEvents(void) {
    return queue.getNumEntries();
}

ES_Event* Service::getQueuePtr(void) {
    return queue.getBufferPtr();
}
