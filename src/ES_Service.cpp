/*
  ES_Service.cpp - a base class for services to be converted into a derived
  class and run on the ES_Scheduler
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
*/

#include "ES_Service.h"

Service::Service(uint8_t queueSize) : log("app.service"){
    _queueSize = queueSize;
    _queuePtr = new ES_Event[_queueSize];
}

Service::~Service(void){
    delete[] _queuePtr;
    _queuePtr= nullptr;
}

ES_Event Service::runThisService(void){
    ES_Event returnEvent; 
    returnEvent.EventType = ES_NO_EVENT;

    // make sure something is in the queue
    if (!_numEntries) {
        log.info("No more events in this queue");
        return returnEvent;
    } else if (_queuePtr == nullptr) {
        log.error("Queue pointer = nullptr");
        returnEvent.EventType = ES_ERROR;
        return returnEvent;    
    } else {
        ES_Event eventToRun;

        ATOMIC_BLOCK(){
            eventToRun = _queuePtr[_currentIndex];   
            _currentIndex = (_currentIndex + 1) % _queueSize;
            _numEntries--;
        }
        
        log.info("Running event with EventType = %d.", eventToRun.EventType);
        return run(eventToRun);
    }
}

bool Service::post(ES_Event thisEvent){
    if(_numEntries < _queueSize){

        ATOMIC_BLOCK(){
            _queuePtr[(_currentIndex + _numEntries) % _queueSize] = thisEvent;
            _numEntries++;
        }

        log.info("Posting Event with EventType = %d.", thisEvent.EventType);
        return true;
    } else {
        log.info("Posting failed, %d entries in %d item queue.", _numEntries,
                _queueSize);
        return false;
    }
}
