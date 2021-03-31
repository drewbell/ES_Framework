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
            queue_.size(), queue_.getCapacity());
    return deferred;
}

bool DeferralQueue::recallAll(void){
    ES_Event recalledEvent;
    bool atLeastOneEventRecalled = false;

    while(1) {
        bool eventRecalled = queue_.dequeue(&recalledEvent);

        if (eventRecalled) {
            log.info("recalledEvent=(%d,%lu)", recalledEvent.EventType, 
                    recalledEvent.EventParam);
            delay(1000);    // TODO(!) REMOVE
            postFunction_(recalledEvent);
            delay(1000);    // TODO(!) REMOVE
            log.info("after postFunction_");
            atLeastOneEventRecalled = true;
        } else {
            log.info("No event recalled, ending recall");
            break;
        }
    }
    log.info("leaving recallAll(), atLeastOneEventRecalled=%d", atLeastOneEventRecalled);

    return atLeastOneEventRecalled;
}