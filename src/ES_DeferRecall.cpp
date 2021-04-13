/*
  ES_DeferRecall.h - a class built upon the queue template that allows for 
  temporarily deferring events and then recalling them at a later time
  Created by Drew Bell, 3/30/2021
  Amber Agriculture, Inc. 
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
 * to a function provided in the constructor
 */
bool DeferralQueue::recallAll(void){
    ES_Event recalledEvent;
    bool atLeastOneEventRecalled = false;
    
    log.trace("events in deferralQueue = %d", queue_.getNumEntries()); 

    while(1) {
        bool eventRecalled = queue_.dequeue(&recalledEvent);

        if (eventRecalled) {
            log.info("recalledEvent=(%d,%lu)", recalledEvent.EventType, 
                    recalledEvent.EventParam);
            // note: recalled events are posted blindly, so they will be dropped
            // if the receiving service queue is full
            postFunction_(recalledEvent);
            atLeastOneEventRecalled = true;
        } else {
            log.info("No event recalled, ending recall");
            break;
        }
    }
    log.trace("leaving recallAll(), atLeastOneEventRecalled=%d", atLeastOneEventRecalled);

    return atLeastOneEventRecalled;
}

/* this is a basic method to manually recall Events one-by-one
 */
ES_Event DeferralQueue::recall(void) {
    ES_Event thisEvent; 

    if (queue_.dequeue(&thisEvent)) {
        log.info("recalled thisEvent=%d,%lu", thisEvent.EventType, thisEvent.EventParam);
    } else {
        thisEvent = {ES_NO_EVENT, 0};
    }

    return thisEvent;
}