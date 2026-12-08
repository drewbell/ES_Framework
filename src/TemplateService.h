/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * TemplateService.h - Template Service of C++ Events and Services
 * Created by Drew Bell, 12/3/2019
 * Amber Agriculture, Inc.
 */


#ifndef _TEMPLATE_SERVICE_H
#define _TEMPLATE_SERVICE_H

#include "Particle.h"
#include "ES_FrameworkCpp.h"
#include "myEvents.h"
#include "ES_DeferRecall.h"

typedef enum { InitialState, StateA, StateB} TemplateState_t;

// Test Defines:
//#define TEST_PACKING    // TODO(^) why was test packing causing panic on 7/25/24?
//#define TEST_DEFER

class DeferralQueue;  // forward declare

class TemplateService : public Service {
  public:
    TemplateService(uint8_t queueSize, const char* logName): Service(queueSize, logName),
        deferralQueue(8, &TemplateService::recallPost, *this, "dfq.tmp") {}

    bool init(void);                        /* replacing base class method */
    TemplateState_t queryState(void) { return currentState;}
    bool recallPost(ES_Event thisEvent);

    // Add other public methods and variables here

  private:
    ES_Event run(ES_Event thisEvent);       /* replacing base class method */
    bool recallDeferredEventsManually(void);
    void postToMyself(void);

    Timer periodicTimer = Timer(500, &TemplateService::postToMyself, *this);
    // add more private methods here

    TemplateState_t currentState;
    DeferralQueue deferralQueue;
    // Add other private variables here
};

#endif  // _TEMPLATE_SERVICE_H
