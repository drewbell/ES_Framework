/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * TemplateHSM - Template HSM module running on the C++ Events and Services Framework.
 * This template shows how a lower-level state machine in an heirarchical state
 * machine (HSM) should be implemented. This state machine should fall under
 * a higher-level HSM Service.
 * Created by Drew Bell, 7/15/2024
 * Amber Agriculture, Inc.
 */


#ifndef _TEMPLATE_HSM_H
#define _TEMPLATE_HSM_H

#include "Particle.h"
#include "ES_FrameworkCpp.h"
#include "ES_HSM.h"
#include "ES_HSM_Service.h"
#include "TemplateHSMService.h"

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

typedef enum {
    HSM_StateFastBlink,
    HSM_StateSlowBlink,
} TemplateHSMState_t;

// forward declare interdependent classes
class TemplateHSM_Service;

class TemplateHSM: public HSM{

    public:
        TemplateHSM(const char* logName) : log(logName) {}

        bool init(TemplateHSM_Service* thsm);
        void startSM(ES_Event currentEvent);  // replacing base class method
        ES_Event runSM(ES_Event currentEvent);  // replacing base class method, TODO(!) public?
        inline TemplateHSMState_t queryState() { return currentState; }
        void setLedState(bool state);

    private:
        ES_Event duringStateFastBlink(ES_Event event);
        ES_Event duringStateSlowBlink(ES_Event event);

        const TemplateHSMState_t kEntryState = HSM_StateFastBlink;
        TemplateHSMState_t currentState = kEntryState;

        const uint16_t kFastBlinkPeriod_ms = 550;
        const uint16_t kSlowBlinkPeriod_ms = 1100;

        void timerHandler(void);
        Timer swTimer = Timer(kSlowBlinkPeriod_ms, &TemplateHSM::timerHandler,
                *this, false);

        const pin_t ledPin = D7;

        uint8_t blinkIndex = 0;
        const uint8_t kBlinkPeriodLimit = 6;  // after 4th period, change modes

        Logger log;

        // pointers to interdependent class instances
        TemplateHSM_Service* hsmServicePtr;
};

#endif  // _TEMPLATE_HSM_H