/*
  ES_Service.h - a base class for services to be converted into a derived
  class and run on the ES_Scheduler
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
*/

#ifndef _ES_SERVICE_H
#define _ES_SERVICE_H


#include "Particle.h"
#include "myEvents.h"
#include "ES_Event.h"
#include "queue.h"

class Service {
  public:
    Service(uint8_t queueSize, const char* logName);

    virtual bool init(void) {return true; }   // template function, can be replaced
    bool post(ES_Event thisEvent);
    //inline bool post(ES_Event thisEvent){ return queue.enqueue(thisEvent); }
    uint8_t hasEvents(void);
    ES_Event* getQueuePtr(void);
    ES_Event runThisService(void);    // this layer allows us to keep the event
                                      // to run encapsulated in the object and
                                      // allowing the person writing the service
                                      // to have 218-style run param and return
                                      // values
    
  protected: 
    virtual ES_Event run(ES_Event thisEvent) = 0;   // pure virtual
    EventQueue queue;
  
  private: 
    Logger log;
};

#endif
