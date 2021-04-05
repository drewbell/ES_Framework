/*
  ES_Service.cpp - a base class for services to be converted into a derived
  class and run on the ES_Scheduler
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
*/

#include "ES_Service.h"

Service::Service(uint8_t queueSize) : queue(queueSize), log("app.service") {}

ES_Event Service::runThisService(void){
    ES_Event returnEvent; 
    returnEvent.EventType = ES_NO_EVENT;

    // make sure something is in the queue
    if (queue.isEmpty()) {
        log.info("No more events in this queue");
        return returnEvent;
    } else if (queue.getBufferPtr() == nullptr) {
        log.error("Queue pointer = nullptr");
        returnEvent.EventType = ES_ERROR;
        return returnEvent;    
    } else {
        ES_Event eventToRun;

        ATOMIC_BLOCK(){
            queue.dequeue(&eventToRun);
        }
        
        log.info("Service running event = %d,%lu.", eventToRun.EventType, 
                eventToRun.EventParam);
        return run(eventToRun);
    }
}

bool Service::post(ES_Event thisEvent){
    bool retval = false;
    uint8_t enqueued = 0;
    if(!queue.isFull()) {
        ATOMIC_BLOCK(){
            retval = queue.enqueue(thisEvent);
            enqueued = queue.size();
        }
    }

    if (retval) { 
        log.trace("Posting Event with EventType = %d, %d/%d enqueued.", 
                thisEvent.EventType, enqueued, queue.getCapacity());
    } else {
        log.trace("Posting failed, %d entries in %d item queue.", queue.size(), 
                queue.getCapacity());
    }

    return retval;
}

uint8_t Service::hasEvents(void) { 
    return queue.size(); 
}

ES_Event* Service::getQueuePtr(void) { 
    return queue.getBufferPtr();
}