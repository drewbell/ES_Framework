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
    Log.info("Template Service Init Result (%d)", result);
    return result; 
}

ES_Event TemplateService::run(ES_Event thisEvent){
    ES_Event returnEvent; 
    returnEvent.EventType = ES_NO_EVENT;    // assume no error

    switch(currentState){
        case InitialState:
            if(thisEvent.EventType == ES_INIT){
                currentState = StateA;  
                ES_Event newEvent;
                newEvent.EventType = ES_TOGGLE_STATES;
                bool postResult = post(newEvent);
                Log.trace("<template> initPstate post result %d", postResult);
                periodicTimer.start();
            }
            break; 
        case StateA: 
            if (thisEvent.EventType == ES_TOGGLE_STATES){
                currentState = StateB; 
                Log.trace("Toggling to StateB");
            } else if (thisEvent.EventType == ES_FILL_EVENT) {
                //deferralQueue
                Log.trace("Processing ES_FILL_EVENT %d", thisEvent.EventParam);
            }
            break; 
        case StateB: 
            if (thisEvent.EventType == ES_TOGGLE_STATES){
                currentState = StateA; 
                Log.trace("Toggling to StateA");
            } else if (thisEvent.EventType == ES_FILL_EVENT) {
                Log.trace("Processing ES_FILL_EVENT %d", thisEvent.EventParam);
            }
            break;
    }

    return returnEvent;
}


/********** OTHER MODULE FUNCTIONS ************************/
void TemplateService::postToMyself(void){
    static uint8_t count = 1;
    ES_Event thisEvent;

    SINGLE_THREADED_BLOCK() {

        // every 10 toggles, pack the queue
        bool packQueue = !(count % 10);
        if (packQueue) {
            uint8_t fillEventsToPackQueue = queue.getCapacity() - queue.size();
            Log.trace("Template Service: Posting %d events to pack the service queue", 
                    fillEventsToPackQueue);

            for (uint8_t i = 0; i < fillEventsToPackQueue - 1; i++) {
                thisEvent = {ES_FILL_EVENT, i};
                bool postSuccess = post(thisEvent);
                Log.trace("Template Service: Posted Event (%d, %ld)", thisEvent.EventType, 
                        thisEvent.EventParam);
            }
        }

        thisEvent = {ES_TOGGLE_STATES, 0};
        bool postSuccess = post(thisEvent);
        Log.trace("Template Service: Posted Event (%d, %ld)", thisEvent.EventType, 
                thisEvent.EventParam);
        
        // test to make sure the filled queue complains 
        if (packQueue) {
            bool postSuccess = post(thisEvent);
            if (postSuccess) {
                Log.error("Queue should have been full be accepted another event");
                while(1) {
                    Log.error("Queue pack failure");
                    delay(1000); // huddle up and die
                };   
            } else {
                Log.trace("Queue rightfully rejected the event from the full queue"); 
            }
        }
        count++;
    }
}

bool TemplateService::recallPost(ES_Event thisEvent) { 
    post(thisEvent); 
}