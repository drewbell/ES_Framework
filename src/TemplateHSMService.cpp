/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * TemplateHSM_Service - Template top-level HSM Service running on the
 * C++ Events and Services Framework.
 * Created by Drew Bell, 7/15/2024
 * Amber Agriculture, Inc.
 */


#include "TemplateHSMService.h"

bool TemplateHSM_Service::init(TemplateHSM* thsm) {
    bool success = thsm != nullptr;

    // start the TemplateHSM Service state machine
    ES_Event thisEvent;
    thisEvent.EventType = ES_ENTRY;
    startSM(thisEvent);

    templateHsmPtr = thsm;

    return success;
}

// does any required initialization for this state machine
void TemplateHSM_Service::startSM(ES_Event currentEvent ) {
    // if there is more than 1 state to the top level machine you will need
    // to initialize the state variable
    currentState = HSM_Service_LED_OFF;

    // now we need to let the Run function init the lower level state machines
    // use LocalEvent to keep the compiler from complaining about unused var
    runSM(currentEvent);
    return;
}

ES_Event TemplateHSM_Service::runSM(ES_Event currentEvent) {
    bool makeTransition = false;    // are we making a transition?
    TemplateHSMServiceState_t nextState = currentState;
    ES_Event entryEventKind = {ES_ENTRY, 0};  // default to normal entry to new state
    ES_Event returnEvent = {ES_NO_EVENT, 0};  // assume no error

    switch (currentState) {
        case HSM_Service_LED_OFF:
            // Execute During function for state one. ES_ENTRY & ES_EXIT are
            // processed here allow the lowere level state machines to re-map
            // or consume the event
            log.trace("HSM_SERVICE_LED_OFF: rx'd event %d",
                    currentEvent.EventType);
            currentEvent = duringStateLedOff(currentEvent);
            log.trace("HSM_SERVICE_LED_OFF: event after during(): %d",
                    currentEvent.EventType);
            //process any events
            if ( currentEvent.EventType != ES_NO_EVENT ) { //If an event is active
                switch (currentEvent.EventType) {
                    case ES_TOGGLE_STATES:
                        nextState = HSM_Service_LED_ON;
                        log.info("HSM_SERVICE_LED_OFF: transition to HSM_SERVICE_LED_ON");

                        // for internal transitions, skip changing MakeTransition
                        makeTransition = true; //mark that we are taking a transition
                        // if transitioning to a state with history, change kind of entry
                        entryEventKind.EventType = ES_ENTRY_HISTORY;
                        // optionally, consume or re-map this event for the
                        // upper-level state machine
                        returnEvent.EventType = ES_NO_EVENT;
                        break;

                    // repeat cases as required for relevant events
                }
            }
            break;

        case HSM_Service_LED_ON:
            // Execute During function for state one. ES_ENTRY & ES_EXIT are
            // processed here allow the lowere level state machines to re-map
            // or consume the event
            log.trace("HSM_SERVICE_LED_ON: rx'd event %d",
                    currentEvent.EventType);
            currentEvent = duringStateLedOn(currentEvent);
            log.trace("HSM_SERVICE_LED_ON: event after during(): %d",
                    currentEvent.EventType);
            //process any events
            if ( currentEvent.EventType != ES_NO_EVENT ) { //If an event is active
                switch (currentEvent.EventType) {
                    case ES_TOGGLE_STATES:
                        nextState = HSM_Service_LED_OFF;
                        log.info("HSM_SERVICE_LED_ON: transition to HSM_SERVICE_LED_OFF");

                        // for internal transitions, skip changing MakeTransition
                        makeTransition = true; //mark that we are taking a transition
                        // if transitioning to a state with history change kind of entry
                        entryEventKind.EventType = ES_ENTRY;
                        // optionally, consume or re-map this event for the upper
                        // level state machine
                        returnEvent.EventType = ES_NO_EVENT;
                        break;
                        // repeat cases as required for relevant events
                }
            }
            break;

        // repeat state pattern for other states as required
        }

    // If we are making a state transition
    if (makeTransition) {
        log.trace("TemplateHSMService: making transition!");
        //   Execute exit function for current state
        currentEvent.EventType = ES_EXIT;
        runSM(currentEvent);

        currentState = nextState; //Modify state variable

        // Execute entry function for new state
        // this defaults to ES_ENTRY
        runSM(entryEventKind);
     }

   // in the absence of an error the top level state machine should
   // always return ES_NO_EVENT, which we initialized at the top of func
   return(returnEvent);
}

ES_Event TemplateHSM_Service::duringStateLedOff(ES_Event event) {
    ES_Event returnEvent = event; // assume no re-mapping or comsumption

    // process ES_ENTRY, ES_ENTRY_HISTORY & ES_EXIT events
    if (event.EventType == ES_ENTRY || event.EventType == ES_ENTRY_HISTORY) {
        // implement any entry actions required for this state machine
        log.info("ENTERING LED_OFF state: setting LED off");
        templateHsmPtr->setLedState(LOW);

        // after that start any lower level machines that run in this state
        //StartLowerLevelSM( Event );
        // repeat the StartxxxSM() functions for concurrent state machines
        // on the lower level
    } else if (event.EventType == ES_EXIT) {
        // on exit, give the lower levels a chance to clean up first
        //RunLowerLevelSM(Event);


        // repeat for any concurrently running state machines
        // now do any local exit functionality
        log.info("no action necessary to LEAVE LED_OFF state");
    } else {
        // do the 'during' function for this state

        // run any lower level state machine
        // ReturnEvent = RunLowerLevelSM(Event);

        // repeat for any concurrent lower level machines

        // do any activity that is repeated as long as we are in this state
    }

    // return either event, if you don't want to allow the lower level machine
    // to remap the current event, or ReturnEvent if you do want to allow it.
    return(returnEvent);
}

ES_Event TemplateHSM_Service::duringStateLedOn(ES_Event event) {
    ES_Event returnEvent = event; // assume no re-mapping or comsumption

    // process ES_ENTRY, ES_ENTRY_HISTORY & ES_EXIT events
    if (event.EventType == ES_ENTRY || event.EventType == ES_ENTRY_HISTORY) {
        // implement any entry actions required for this state machine

        // after that start any lower level machines that run in this state
        //StartLowerLevelSM( Event );
        log.info("ENTERING LED_ON state, starting lower-level SM");
        templateHsmPtr->startSM(event);
        // repeat the StartxxxSM() functions for concurrent state machines
        // on the lower level
    } else if (event.EventType == ES_EXIT) {
        // on exit, give the lower levels a chance to clean up first
        //RunLowerLevelSM(Event);
        log.info("LEAVING LED_ON state, cleaning up lower-level SM");
        templateHsmPtr->runSM(event);
        // repeat for any concurrently running state machines
        // now do any local exit functionality
    } else {
        // do the 'during' function for this state

        // run any lower level state machine
        // ReturnEvent = RunLowerLevelSM(Event);
        log.trace("duringStateLedOn: event = %d, %lu", event.EventType,
                event.EventParam);

        returnEvent = templateHsmPtr->runSM(event);
        log.trace("duringStateLedOn: after runSM(), returnEvent event = %d, %lu",
                returnEvent.EventType, returnEvent.EventParam);

        // repeat for any concurrent lower level machines

        // do any activity that is repeated as long as we are in this state
    }

    // return either event, if you don't want to allow the lower level machine
    // to remap the current event, or ReturnEvent if you do want to allow it.
    return(returnEvent);
}

bool TemplateHSM_Service::check(void) {
    bool eventFound = false;
    static const uint32_t kToggleOnOffPeriod_ms = 20 * 1000;
    static uint32_t lastTime_ms = 0;

    uint32_t now_ms = millis();
    if (now_ms - lastTime_ms >= kToggleOnOffPeriod_ms) {
        lastTime_ms = now_ms;
        post({ES_TOGGLE_STATES, 0});
        eventFound = true;
        log.info("templateHsmService::check(): posting ES_TOGGLE_STATES");
    }

    return eventFound;
}