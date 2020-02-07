/*
  ES_Service.h - a base class for services to be converted into a derived
  class and run on the ES_Scheduler
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
*/

#ifndef _ES_SERVICE_H
#define _ES_SERVICE_H


#include "Particle.h"
//#include "../examples/usage/flag.h"

#ifdef EXAMPLE_EVENTS
#include "../examples/usage/myEvents.h"
#else 
//#include "../src/myEvents.h"
#include "myEvents.h"
#endif

#include <new>

typedef struct {
    uint16_t EventType;
    uint32_t EventParam;
} ES_Event;

class Service {
  public:
    Service(uint8_t queueSize);
    ~Service();

    virtual bool init(void) = 0;    // pure virtual, must be replaced
    bool post(ES_Event thisEvent);
    inline bool hasEvents(void) { return _numEntries;}
    inline ES_Event* getQueuePtr(void) { return _queuePtr; }
    ES_Event runThisService(void);    // this layer allows us to keep the event
                                      // to run encapsulated in the object and
                                      // allowing the person writing the service
                                      // to have 218-style run param and return
                                      // values
    
  protected: 
    virtual ES_Event run(ES_Event thisEvent) = 0;   // pure virtual
    // event queue data fields 
    ES_Event* _queuePtr = nullptr;
    uint8_t _queueSize; 
    uint8_t _currentIndex = 0;
    uint8_t _numEntries = 0; 

};

#endif
