/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_EventChecker.h - an abstract class for user event checkers to be run by
 * by the ES_Scheduler.
 * class and run on the ES_Scheduler
 * Created by Drew Bell, 12/3/2019
 * Amber Agriculture, Inc.
 */


#ifndef _ES_EVENTCHECKER_H
#define _ES_EVENTCHECKER_H


#include "Particle.h"

class EventChecker {
  public:
    virtual bool check(void) = 0;  /* pure virtual */
};

#endif