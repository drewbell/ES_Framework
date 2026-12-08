/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_Scheduler.h - A service scheduler for particle IOT devices, which run
 * an arduino-style interface layer over FreeRTOS. The scheduler is based on
 * Ed Carryer's Events and Services Framework from the Stanford course series
 * ME218, as well as on Alan Burlison's task scheduler below:
 * AB: http://bleaklow.com/2010/07/20/a_very_simple_arduino_task_manager.html
 *
 * Created by Drew Bell, 12/3/2019
 * Amber Agriculture, Inc.
 */


#ifndef _ES_SCHEDULER_H
#define _ES_SCHEDULER_H

#include "Particle.h"
#include "ES_EventChecker.h"
//#include "myEvents.h"     // add myEvents to your application source
#include "ES_Service.h"

// Calculate the number of Services in the array, given the size.
// NOTE: S should be an array of Service*
#define NUM_SERVICES(S) (sizeof(S) / sizeof(Service*))
#define NUM_CHECKERS(C) (sizeof(C) / sizeof(EventChecker*))

class ServiceScheduler
{
  public:
    ServiceScheduler(Service** services, uint8_t numServices,
          EventChecker** eventCheckers, uint8_t numEventCheckers,
          unsigned runtimeLimit_ms = 0);
    bool init(void);
    bool run(void);

  private:
    bool _initResult = false;
    void checkForUserEvents(void);

    Service** _services;
    uint8_t _numServices;

    EventChecker** _eventCheckers;
    uint8_t _numEventCheckers;

    unsigned _runtimeLimit_ms;

    Logger log;
};

#endif
