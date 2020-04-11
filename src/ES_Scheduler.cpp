/*
  ES_Scheduler.cpp - A service scheduler for particle IOT devices, which run
  an arduino-style interface layer over FreeRTOS. The scheduler is based on 
  Ed Carryer's Events and Services Framework from the Stanford course series 
  ME218, as well as on Alan Burlison's task scheduler below: 
  AB: http://bleaklow.com/2010/07/20/a_very_simple_arduino_task_manager.html
  
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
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
          EventChecker** eventCheckers, uint8_t numEventCheckers, unsigned runtimeLimit_ms = 500) :  
          _services(services), 
          _numServices(numServices),
          _eventCheckers(eventCheckers), 
          _numEventCheckers(numEventCheckers),
          _runtimeLimit_ms(runtimeLimit_ms) {
          }

/* ServiceScheduler - Init
 * Purpose: cycles through the services and calls the init function. 
 * All init functions should return true if they are successful, false otherwise. 
 * All services must init successfully in order for the Scheduler init to return 
 * affirmatively.
 */
bool ServiceScheduler::init(void){
    bool overallResult = true;
    Service** spp = _services;
    Log.info("Scheduler: initing %d services", _numServices);
    for(int s = 0; s < _numServices; s++){
        Service* sp = *spp; 
        bool thisServiceResult = sp->init();
        Log.info("Service %d Init Result %d, queuePtr = %d.", s, 
        thisServiceResult, sp->getQueuePtr());
        overallResult &= thisServiceResult;
        spp++;
    }
    Log.info("Service Handler Init Result %d.", overallResult);
    return overallResult;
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

    Log.info("Running ServiceScheduler.run()");

    // TODO convert this to run on SYSTEM_THREAD(Enabled) 
    while( (millis() - startTime_ms) < _runtimeLimit_ms || _runtimeLimit_ms == 0){

        bool eventToProcess = false;
        Service** spp = _services;  
        for (int s = 0; s < _numServices; s++){
            Service* sp = *spp;                     // TODO check spp pointer
            eventToProcess = sp->hasEvents();       // TODO check sp pointer
            if (eventToProcess){                    // TODO if pointer fail, record increment and go HUAD
                Log.info("ServiceScheduler: %d event(s) left in Service %d", 
                    eventToProcess, s);
                ES_Event runResult = sp->runThisService();
                if (runResult.EventType != ES_NO_EVENT) {
                    Log.error("Scheduler: Run ERROR, return Event Type %d", 
                            runResult.EventType);
                } 
                break;      
            } else {
                spp++;      // if no event, go to next service
            }
        }

        if(!eventToProcess && _eventCheckers != nullptr && _numEventCheckers > 0){
            checkForUserEvents();
        }
    }
    return true;
}

/* Function: checkUserEvents
 * Check events if there are no events to process, checking the event checkers 
 * in the order in which they are listed in initialization the array. If an 
 * event is found, return to the top to process it and repeat the process. 
 */
void ServiceScheduler::checkForUserEvents(void){

    // todo check ecpp, ecp for nullptrs, HUAD if they are null, maybe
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
