/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_HSM_Service.h - a base class for services that are the top level of
 * hierarchical state machine. The HSM_Service is derived from the Service and
 * HSM classes. The derived class is run by the ES_Scheduler and should be register
 * as a normal service would be.
 *
 * Drew Bell, 7/14/2024
 * Amber Agriculture, Inc.
 */


#ifndef _ES_HSM_SERVICE_H
#define _ES_HSM_SERVICE_H

#include "Particle.h"
#include "ES_Event.h"
#include "ES_Service.h"
#include "ES_HSM.h"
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

class HSM_Service : public Service, public HSM {
    public:
        HSM_Service(uint8_t queueSize, const char* logName) : Service(queueSize, logName) {}
        inline ES_Event run(ES_Event thisEvent) { return runSM(thisEvent); }

    protected:

    private:

};

#endif    // _ES_HSM_SERVICE_H
