/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * TemplateHSM_Service - Template top-level HSM Service running on the
 * C++ Events and Services Framework.
 * Created by Drew Bell, 7/15/2024
 * Amber Agriculture, Inc.
 */


#ifndef _TEMPLATE_HSM_SERVICE_H
#define _TEMPLATE_HSM_SERVICE_H

#include "Particle.h"
#include "ES_FrameworkCpp.h"
#include "ES_HSM_Service.h"
#include "ES_HSM.h"
#include "TemplateHSM.h"
#include "myEvents.h"

typedef enum {
    HSM_Service_LED_OFF,
    HSM_Service_LED_ON,
} TemplateHSMServiceState_t;

// forward-declare interdependent classes
class TemplateHSM;

class TemplateHSM_Service : public HSM_Service, public EventChecker {

    public:
        TemplateHSM_Service(uint8_t queueSize, const char* logName) :
                HSM_Service(queueSize, logName), EventChecker() {}

        bool init(TemplateHSM* thsm);
        void startSM(ES_Event currentEvent);  // replacing base class method
        bool check(void);   // replace check() from EventChecker
        inline TemplateHSMServiceState_t queryState() { return currentState; }

    private:
        ES_Event runSM(ES_Event currentEvent);  // replacing base class method

        ES_Event duringStateLedOff(ES_Event event);
        ES_Event duringStateLedOn(ES_Event event);

        TemplateHSMServiceState_t currentState = HSM_Service_LED_ON;

        // pointers to interdependent classes
        TemplateHSM* templateHsmPtr;
};

#endif  // _TEMPLATE_HSM_H