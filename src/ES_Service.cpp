/*
  ES_Service.cpp - a base class for services to be converted into a derived
  class and run on the ES_Scheduler
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
*/

#include "ES_Service.h"

ES_Event Service::runThisService(void){
    ES_Event returnEvent; 
    returnEvent.EventType = ES_NO_EVENT;

    // make sure something is in the queue
    if (queue.getBufferPtr() == nullptr) {
        serviceLog.error("Queue pointer = nullptr");
        returnEvent.EventType = ES_ERROR;
    } else if (queue.isEmpty()) {
        serviceLog.trace("No more events in this queue");
    } else {
        ES_Event eventToRun;
        if (queue.dequeue(&eventToRun)) {
            serviceLog.trace("Service running event = %d,%lu.", eventToRun.EventType, 
                    eventToRun.EventParam);
            returnEvent = run(eventToRun);
            serviceLog.trace("Service running event complete");
        } else {
            serviceLog.error("runThisService tried to dequeue an event from an empty queue");
        }
    }

    return returnEvent; 
}

bool Service::post(ES_Event thisEvent){
    bool retval = queue.enqueue(thisEvent);
    if (retval) { 
        serviceLog.trace("Posted Event with EventType = %d, %d/%d, index=%d.", 
                thisEvent.EventType, queue.getNumEntries(), queue.getQueueSize(), 
                queue.getCurrentIndex());
    } else {
        serviceLog.warn("Posting failed, already %d entries in %d item queue, index=%d.", 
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

/* @function: modifyLogName
 * @brief: writes name prepended by "service." to the private class buffer. 
           The purpose is to change the higher level log name, i.e. "app.a" or
           "a" to "service.a" for clearer tracing of the services.
 * @param: const char* referring to the logger name being passed down
 * @return: const char* to the private class buffer
 */
const char* Service::modifyLogName(const char* name) {
    char* ptr = strchr(name, '.');
    if (ptr) {
        ptr++;      // name has a period, start at the next char
    } else {
        ptr = (char*)name;  // name has no period, start at the beginning of str
    }

    // concat the prefix and the selected part of name
    char* dest = strncat(newNameBuf, ptr, kBufSize - strlen(newNameBuf) - 1);
    return newNameBuf;
}