/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_Scheduler.cpp - A service scheduler for particle IOT devices, which run
 * an arduino-style interface layer over FreeRTOS. The scheduler is based on
 * Ed Carryer's Events and Services Framework from the Stanford course series
 * ME218, as well as on Alan Burlison's task scheduler below:
 * AB: http://bleaklow.com/2010/07/20/a_very_simple_arduino_task_manager.html
 *
 * Created by Drew Bell, 12/3/2019
 * Amber Agriculture, Inc.
 */


#include "ES_Scheduler.h"

/* ServiceScheduler - Contructor
 * Provide an array of service pointers, the number of services, an array of
 * EventCheckers, the number of EventCheckers, and a runtimeLimit_ms.
 * The runtimeLimit_ms is the number of seconds that the schedule runs before
 * yielding. This lets the particle work in between calls to loop for things
 * like the cellular connection. If this is not necessary, i.e. a configuration
 * like SystemThread(ENABLED) is used, runtimeLimit_ms = 0 will not return from
 * the scheduler.
 */
ServiceScheduler::ServiceScheduler(Service** services, uint8_t numServices,
          EventChecker** eventCheckers, uint8_t numEventCheckers, unsigned runtimeLimit_ms) :
          _services(services),
          _numServices(numServices),
          _eventCheckers(eventCheckers),
          _numEventCheckers(numEventCheckers),
          _runtimeLimit_ms(runtimeLimit_ms),
          log("app.sched") {
          }

/* ServiceScheduler - Init
 * Purpose: cycles through the services and calls the init function.
 * All init functions should return true if they are successful, false otherwise.
 * All services must init successfully in order for the Scheduler init to return
 * affirmatively.
 */
bool ServiceScheduler::init(void){
    Service** spp = _services;
    log.info("<schedInit> Initializing %d services", _numServices);
    bool overallSuccess = true;

    if(spp == nullptr) {
        log.error("<schedInit> service array pointer is nullptr");
        overallSuccess = false;
    } else {
        for(int s = 0; s < _numServices; s++){
            Service* sp = *spp;

            if(sp == nullptr) {
                log.error("<schedInit> Service %d pointer is nullptr!", s);
                overallSuccess = false;
                break;
            }
            //bool initSuccess = sp->init();
            bool initSuccess = true;
            log.trace("<schedInit> Service %d Init Result %d, queuePtr = 0x%lx.", s,
                    initSuccess, (uint32_t) sp->getQueuePtr());
            if(!initSuccess) {
                overallSuccess = false;
                break;
            }
            spp++;
        }
    }

    if (_eventCheckers != nullptr) {
        for (int i = 0; i < _numEventCheckers; i++) {
            log.trace("EventChecker[%d] ptr=%p", i, _eventCheckers[i]);
        }
    }

    _initResult = overallSuccess;
    if (_initResult) {
        log.info("<schedInit> Init of %d services = SUCCESS!", _numServices);
    } else {
        log.error("<schedInit> Init of %d services = FAILURE!", _numServices);
    }
    return _initResult;
}

/* ServiceScheduler - Run
 * Purpose: in initial version, Run will spend up to a pre-determined period of
 * time handling events and checking event checkers before it releases control to
 * let the Particle device OS to manage cellular between calls to loop(). A much
 * better solution to pursue is enabling the system thread so the call to loop()
 * can block and stay in a tight loop in Scheduler::run.
 * The scheduler will run the highest priority queue that has an event at a
 * given time. When there are no events, it will then check events. A
 */
bool ServiceScheduler::run(void){
    unsigned startTime_ms = millis();

    log.info("Running ServiceScheduler.run()");
    if(!_initResult) {
        while(1){
            log.error("<schedRun> Init failed, scheduler cannot run.");
            delay(1000);
        }

    }

    while( (millis() - startTime_ms) < _runtimeLimit_ms || !_runtimeLimit_ms){
        uint8_t numEventsToProcess = 0;
        Service** spp = _services;

        // TODO consider bit-checking routine from ME218 framework to find service with event
        for (int s = 0; s < _numServices; s++){
            Service* sp = *spp;
            if (sp == nullptr) {
                log.error("sp == nullptr for s=%d", s);
            }

            numEventsToProcess = sp->hasEvents();
            if (numEventsToProcess){
                log.trace("ServiceScheduler: %d event(s) left in Service %d",
                    numEventsToProcess, s);
                ES_Event runResult = sp->runThisService();
                if (runResult.EventType != ES_NO_EVENT) {
                    log.error("Scheduler: Run ERROR, return Event Type %d",
                            runResult.EventType);
                }
                break;
            } else {
                spp++;      // if no event, go to next service
            }
        }

        if(!numEventsToProcess && _eventCheckers != nullptr && _numEventCheckers > 0){
            checkForUserEvents();
        }

        Particle.process();
    }
    log.info("Leaving ServiceScheduler.run()");
    return true;
}

/* Function: checkUserEvents
 * Check events if there are no events to process, checking the event checkers
 * in the order in which they are listed in initialization the array. If an
 * event is found, return to the top to process it and repeat the process.
 */
void ServiceScheduler::checkForUserEvents(void){

    // TODO check ecpp, ecp for nullptrs, HUAD if they are null, maybe
    // have an enum'd error that gets set as a status.
    EventChecker** ecpp = _eventCheckers;
    for (int ec = 0; ec < _numEventCheckers; ec++){
        EventChecker* ecp = *ecpp;
        bool eventObserved = ecp->check();
        if (eventObserved){
            return;
        } else {
            ecpp++;
        }
    }
}
