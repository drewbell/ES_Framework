/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_HSM.h - a base class for hierarchical state machines. Used as-is, this
 * class is for lower nexted state machines and is NOT a service. All HSMs should
 * build the highest level of the HSM from the HSM_Service class, which inherits
 * the HSM class and the Service class.
 *
 * Created by Drew Bell, 7/14/2024
 * Amber Agriculture, Inc.
 */


#ifndef _ES_HSM_H
#define _ES_HSM_H

#include "Particle.h"
#include "ES_Event.h"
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


class HSM{
    public:
        virtual bool init(void) {return true; }   // template function, can be replaced

    protected:
        virtual void startSM(ES_Event currentEvent) = 0;   // pure virtual
        virtual ES_Event runSM(ES_Event currentEvent) = 0;     // pure virtual

    private:

};

#endif  // _ES_HSM_H
