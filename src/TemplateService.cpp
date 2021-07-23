/*
  TemplateService.cpp - Template Service of C++ Events and Services 
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
*/

#include "TemplateService.h"

bool TemplateService::init(void){
    ES_Event thisEvent;
    bool result = false;        // modify this if other init pass conditions  exist
    thisEvent.EventType = ES_INIT;
    result = TemplateService::post(thisEvent);
    currentState = InitialState; 
    log.info("Template Service Init Result (%d)", result);
    return result; 
}

ES_Event TemplateService::run(ES_Event thisEvent){
    ES_Event returnEvent; 
    returnEvent.EventType = ES_NO_EVENT;    // assume no error
    static uint8_t lastOverfill = 0;

    if (lastOverfill != overfill) {
        uint8_t delay_s = 10;
        log.error("Overfill happened in the timer handler, overfill=%d, delaying %ds\r\n\n\n", 
                overfill, delay_s);
        lastOverfill = overfill;
        delay(delay_s * 1000);
    }

    switch(currentState){
        case InitialState:
            if(thisEvent.EventType == ES_INIT){
                currentState = StateA;  
                ES_Event newEvent;
                newEvent.EventType = ES_TOGGLE_STATES;
                bool postResult = post(newEvent);
                log.trace("<template> initPstate post result %d", postResult);
                periodicTimer.start();
            }
            break; 
        case StateA: 
            if (thisEvent.EventType == ES_TOGGLE_STATES){
                log.trace("Toggling to StateB");
                currentState = StateB; 
                deferralQueue.recallAll();      // let State B handle the deferred events 
            } else if (thisEvent.EventType == ES_FILL_EVENT) {
                log.trace("<main_loop> Processing ES_FILL_EVENT %lu", thisEvent.EventParam);
            } else if (thisEvent.EventType == ES_DEFER_EXAMPLE) {
                log.trace("<main_loop> Processing ES_DEFER_EXAMPLE");
                bool deferred = deferralQueue.defer(thisEvent);
                log.trace("ES_DEFER_EXAMPLE deferred=%d", deferred);
            } 
            break; 
        case StateB: 
            if (thisEvent.EventType == ES_TOGGLE_STATES){
                currentState = StateA; 
                log.trace("<main_loop> Toggling to StateA");
            } else if (thisEvent.EventType == ES_FILL_EVENT) {
                log.trace("<main_loop> Processing ES_FILL_EVENT %lu", thisEvent.EventParam);
            }
            break;
    }

    return returnEvent;
}

/********** OTHER MODULE FUNCTIONS ************************/
// note: for now, this layer is needed for the recall method to a method of the 
// TemplateService, rather than an inherited Service method
bool TemplateService::recallPost(ES_Event thisEvent) { 
    return post(thisEvent); 
}

// a timer handler used to post events
void TemplateService::postToMyself(void){
    static uint8_t count = 1;
    ES_Event thisEvent;
    bool postSuccess = false;
    bool overpack = false;


        // every 10 toggles, pack the queue
        #ifdef TEST_PACKING
        bool packQueue = !(count % 10);
        if (packQueue) {
            uint8_t fillEventsToPackQueue = queue.getQueueSize() - queue.getNumEntries();
            //log.trace("<timer_handler> Template Service: Posting %d events to pack the service queue", 
            //        fillEventsToPackQueue);

            for (uint8_t i = 0; i < fillEventsToPackQueue - 1; i++) {
                thisEvent = {ES_FILL_EVENT, i};
                postSuccess = post(thisEvent);
                //log.trace("<timer_handler> Template Service: Posted Event (%d, %ld)", thisEvent.EventType, 
                //        thisEvent.EventParam);
            }
        }
        #elif defined(TEST_DEFER)
        thisEvent = {ES_DEFER_EXAMPLE, 0};
        postSuccess = post(thisEvent);
        postSuccess = post(thisEvent);
        log.trace("Template Service: Posted Event (%d, %ld)", thisEvent.EventType, 
                thisEvent.EventParam);
        #endif

        thisEvent = {ES_TOGGLE_STATES, 0};
        postSuccess = post(thisEvent);
        //log.trace("<timer_handler> Template Service: Posted Event (%d, %ld)", thisEvent.EventType, 
        //        thisEvent.EventParam);

        #ifdef TEST_PACKING     
        // test to make sure the filled queue complains 
        if (packQueue) {
            postSuccess = post(thisEvent);
            if (postSuccess) {
                overpack = true;
                overfill++;
            //} else {
            //   log.trace("<timer_handler> Queue rightfully rejected the event from the full queue"); 
            }
        }
        /*
        if (overpack) {
            uint8_t seconds = 10;
            log.error("<timer_handler> Queue should have been full, but it "
                    "accepted another event, delaying %ds\r\n\n\n", seconds);
            delay(seconds * 1000); // huddle up and die
        }
        */
        #endif
    
    count++;
    //log.warn("<timer_handler> done"); 
}

// a function than can be used to recall deferred events manually, rather
// than relying on deferralQeueue.recallAll()
bool TemplateService::recallDeferredEventsManually(void) {
    bool foundAtLeastOneEvent = false;
    while(1) {
        ES_Event thisEvent;
        deferralQueue.recallOne(thisEvent); 
        if (thisEvent.EventType == ES_NO_EVENT) {
            break;
        } else {
            post(thisEvent);
            foundAtLeastOneEvent = true;
        }
    }
    return foundAtLeastOneEvent;
}