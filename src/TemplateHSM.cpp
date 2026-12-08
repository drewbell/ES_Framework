/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * TemplateHSM - Template HSM module running on the C++ Events and Services Framework.
 * This template shows how a lower-level state machine in an heirarchical state
 * machine (HSM) should be implemented. This state machine should fall under
 * a higher-level HSM Service.
 * Created by Drew Bell, 7/15/2024
 * Amber Agriculture, Inc.
 */

#include "TemplateHSM.h"

bool TemplateHSM::init(TemplateHSM_Service* thsm) {
    bool success = thsm != nullptr;
    hsmServicePtr = thsm;

    pinMode(ledPin, OUTPUT);
    setLedState(LOW);

    return success;
}

// does any required initialization for this state machine. This functon is called
// inside the ES_ENTRY/ES_ENTRY_HISTORY block of the during function of the
// higher-level state machine
void TemplateHSM::startSM(ES_Event currentEvent ) {
    // to implement entry to a history state or directly to a substate
    // you can modify the initialization of the CurrentState variable
    // otherwise just start in the entry state every time the state machine
    // is started
    if (currentEvent.EventType != ES_ENTRY_HISTORY) {
        currentState = kEntryState;
    } else {
        log.info("entering TemplateHSM with history, staying in state %d", currentState);
    }

    // call the entry function (if any) for the ENTRY_STATE
    runSM(currentEvent);
}

ES_Event TemplateHSM::runSM(ES_Event currentEvent) {
    bool makeTransition = false;    // are we making a transition?
    TemplateHSMState_t nextState = currentState;
    ES_Event entryEventKind = {ES_ENTRY, 0};// default to normal entry to new state

    // assume we we not consuming the event. This differs from from the top-level
    // SM in the HSM, which assumes no error and returns ES_NO_EVENT by default
    ES_Event returnEvent = currentEvent;

    switch (currentState) {
        case HSM_StateFastBlink:
            // Execute During function for state one. ES_ENTRY & ES_EXIT are
            // processed here to allow the lower-level state machines to re-map
            // or consume the event
            currentEvent = duringStateFastBlink(currentEvent);
            //process any events
            if ( currentEvent.EventType != ES_NO_EVENT ) { //If an event is active
                switch (currentEvent.EventType) {
                    // case ES_TOGGLE_STATES:
                    //     nextState = HSM_StateSlowBlink;

                    //     // for internal transitions, skip changing MakeTransition
                    //     makeTransition = true; //mark that we are taking a transition
                    //     // if transitioning to a state with history, change kind of entry
                    //     entryEventKind.EventType = ES_ENTRY;
                    //     // optionally, consume or re-map this event for the
                    //     // upper-level state machine
                    //     returnEvent.EventType = ES_NO_EVENT;
                    //     break;
                    case ES_TIMEOUT:
                        if (currentEvent.EventParam == TIMER_LED_BLINK) {
                            returnEvent.EventType = ES_NO_EVENT;
                            if (blinkIndex >= kBlinkPeriodLimit) {
                                blinkIndex = 0;
                                log.info("internal transition to slow blink, "
                                        "resetting blinkIndex to %d", blinkIndex);
                                swTimer.changePeriod(kSlowBlinkPeriod_ms);
                                makeTransition = false;
                                currentState = HSM_StateSlowBlink;
                            }
                            bool newLedState = !(blinkIndex % 2);
                            log.info("newLedState=%d", newLedState);
                            setLedState(newLedState);
                        }
                        break;
                    // repeat cases as required for relevant events
                }
            }
            break;

        case HSM_StateSlowBlink:
            // Execute During function for state one. ES_ENTRY & ES_EXIT are
            // processed here to allow the lower-level state machines to re-map
            // or consume the event
            currentEvent = duringStateSlowBlink(currentEvent);
            //process any events
            if ( currentEvent.EventType != ES_NO_EVENT ) { //If an event is active
                switch (currentEvent.EventType) {
                    // case ES_TOGGLE_STATES:
                    //     nextState = HSM_StateFastBlink;

                    //     // for internal transitions, skip changing MakeTransition
                    //     makeTransition = true; //mark that we are taking a transition
                    //     // if transitioning to a state with history change kind of entry
                    //     entryEventKind.EventType = ES_ENTRY_HISTORY;
                    //     // optionally, consume or re-map this event for the upper
                    //     // level state machine
                    //     returnEvent.EventType = ES_NO_EVENT;
                    //     break;
                    case ES_TIMEOUT:
                        if (currentEvent.EventParam == TIMER_LED_BLINK) {
                            returnEvent.EventType = ES_NO_EVENT;
                            if (blinkIndex >= kBlinkPeriodLimit) {
                                blinkIndex = 0;
                                log.info("internal transition to fast blink, "
                                        "resetting blinkIndex to %d", blinkIndex);
                                swTimer.changePeriod(kFastBlinkPeriod_ms);
                                makeTransition = false;
                                currentState = HSM_StateFastBlink;
                            }
                            bool newLedState = !(blinkIndex % 2);
                            log.info("newLedState=%d", newLedState);
                            setLedState(newLedState);
                        }
                        break;
                    // repeat cases as required for relevant events
                }
            }
            break;

        // repeat state pattern for other states as required
        }
    // If we are making a state transition
    if (makeTransition == true) {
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

ES_Event TemplateHSM::duringStateFastBlink(ES_Event event) {
    ES_Event returnEvent = event; // assume no re-mapping or comsumption

    // process ES_ENTRY, ES_ENTRY_HISTORY & ES_EXIT events
    if (event.EventType == ES_ENTRY || event.EventType == ES_ENTRY_HISTORY) {
        // implement any entry actions required for this state machine

        // make sure timer is on fast blink perod and start it with LED ON
        log.trace("duringStateFastBlink: ES_ENTRY");
        swTimer.changePeriod(kFastBlinkPeriod_ms);
        blinkIndex = 0;
        setLedState(!(blinkIndex % 2));

        // after that start any lower level machines that run in this state
        //StartLowerLevelSM( Event );
        // repeat the StartxxxSM() functions for concurrent state machines
        // on the lower level
    } else if (event.EventType == ES_EXIT) {
        // on exit, give the lower levels a chance to clean up first
        //RunLowerLevelSM(Event);
        // repeat for any concurrently running state machines
        // now do any local exit functionality
        log.trace("duringStateFastBlink: ES_EXIT");
        swTimer.stop();
    } else {
        // do the 'during' function for this state
        log.trace("duringStateSlowBlink: event = %d, %lu", event.EventType,
                event.EventParam);

        // run any lower level state machine
        // ReturnEvent = RunLowerLevelSM(Event);

        // repeat for any concurrent lower level machines

        // do any activity that is repeated as long as we are in this state
    }

    // return either event, if you don't want to allow the lower level machine
    // to remap the current event, or ReturnEvent if you do want to allow it.
    return(returnEvent);
}

ES_Event TemplateHSM::duringStateSlowBlink(ES_Event event) {
    ES_Event returnEvent = event; // assume no re-mapping or comsumption

    // process ES_ENTRY, ES_ENTRY_HISTORY & ES_EXIT events
    if (event.EventType == ES_ENTRY || event.EventType == ES_ENTRY_HISTORY) {
        // implement any entry actions required for this state machine

        // make sure timer is on fast blink perod and start it with LED ON
        log.trace("duringStateSlowBlink: ES_ENTRY");
        swTimer.changePeriod(kSlowBlinkPeriod_ms);
        blinkIndex = 0;
        setLedState(!(blinkIndex % 2));

        // after that start any lower level machines that run in this state
        //StartLowerLevelSM( Event );
        // repeat the StartxxxSM() functions for concurrent state machines
        // on the lower level
    } else if (event.EventType == ES_EXIT) {
        // on exit, give the lower levels a chance to clean up first
        //RunLowerLevelSM(Event);
        // repeat for any concurrently running state machines
        // now do any local exit functionality
        log.trace("duringStateSlowBlink: ES_EXIT");
        swTimer.stop();
    } else {
        // do the 'during' function for this state
        log.trace("duringStateSlowBlink: event = %d, %lu", event.EventType,
                event.EventParam);

        // run any lower level state machine
        // ReturnEvent = RunLowerLevelSM(Event);

        // repeat for any concurrent lower level machines

        // do any activity that is repeated as long as we are in this state
    }

    // return either event, if you don't want to allow the lower level machine
    // to remap the current event, or ReturnEvent if you do want to allow it.
    return(returnEvent);
}

void TemplateHSM::timerHandler(void) {
    blinkIndex += 1;
    ES_Event thisEvent = {ES_TIMEOUT, TIMER_LED_BLINK};
    hsmServicePtr->post(thisEvent);
}

void TemplateHSM::setLedState(bool state) {
    digitalWrite(ledPin, state);
}