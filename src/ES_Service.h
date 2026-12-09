/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_Service.h - a base class for services to be converted into a derived
 * class and run on the ES_Scheduler
 * Created by Drew Bell, 12/3/2019
 * Amber Agriculture, Inc.
 */


#ifndef _ES_SERVICE_H
#define _ES_SERVICE_H


#include "Particle.h"
#include "ES_Event.h"
#include "queue.h"
#include "string.h"

// Automatically resolves to:
// 1. examples/usage/myEvents.h (when building the example)
// 2. MyProject/src/myEvents.h (when an app provides its own)
// 3. Fallback defaults (if an app doesn't create one)
#if defined(__has_include)
  #if __has_include("myEvents.h")
    #include "myEvents.h"
  #else
    #include "myEvents_Default.h"
  #endif
#else
  #include "myEvents_Default.h"
#endif

class Service {
  public:
    Service(uint8_t queueSize, const char* logServiceName) : queue(queueSize),
        log(logServiceName) {}

    virtual bool init(void) {return true; }   // template function, can be replaced
    bool post(ES_Event thisEvent);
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
    Logger log;    // TODO change this to 'log' to shorten

  private:

};

#endif
