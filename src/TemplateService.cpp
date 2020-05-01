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
            }
            break; 
        case StateB: 
            if (thisEvent.EventType == ES_TOGGLE_STATES){
                currentState = StateA; 
                Log.trace("Toggling to StateA");
            }
            break;
    }

    return returnEvent;
}


/********** OTHER MODULE FUNCTIONS ************************/
void TemplateService::postToMyself(void){
    ES_Event thisEvent; 
    thisEvent.EventType = ES_TOGGLE_STATES;
    Log.trace("Template Service: posting event #%d to myself.", thisEvent.EventType);
    post(thisEvent);
}