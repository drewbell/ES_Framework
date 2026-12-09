/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 * 
 * Project ES_FrameworkCpp
 * Description: A Cpp Events and Services Framework
 * Author: Drew Bell
 * Date: 1/8/2020
 */

#include "ES_FrameworkCpp.h"
#include "TemplateService.h"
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

SYSTEM_THREAD(ENABLED);
SYSTEM_MODE(SEMI_AUTOMATIC);

/* SPECIAL NOTE:
 * To compile this example, use the following command:
 * (1) uncomment line 4 in examples/usage/myEvents.h, relating to #define EXAMPLE_EVENTS
 * (2) particle compile electron examples/usage/ES_FrameworkCpp.ino examples/usage/myEvents.h src --saveTo firmware.bin"
 */

TemplateService templateService(8, "app.svc.templateSvc");
TemplateHSM_Service templateHsmService(8, "app.svc.templateHsmSvc");  // top level of HSM
TemplateHSM templateHsm("app.templateHsm");  // lower-level SM in HSM

Service* services[] = {&templateService, &templateHsmService};
EventChecker* eventCheckers[] = {&templateHsmService};
ServiceScheduler sched(services, NUM_SERVICES(services),
    eventCheckers, NUM_CHECKERS(eventCheckers), 1000);

SerialLogHandler logHandler(LOG_LEVEL_WARN /* for non-application msgs */ , {
    {"app", LOG_LEVEL_INFO},
    {"app.svc", LOG_LEVEL_INFO},
    {"app.sched", LOG_LEVEL_WARN},
    {"app.defer", LOG_LEVEL_WARN},
    {"app.templateHsm", LOG_LEVEL_INFO},
    {"app.svc.templateHsmSvc", LOG_LEVEL_INFO},
    {"app.svc.templateSvc", LOG_LEVEL_WARN},
    {"svc", LOG_LEVEL_WARN},
    {"dfq", LOG_LEVEL_WARN}
 });

void setup() {
  waitFor(Serial.isConnected, 5000);    // wait for serial to connect
  Serial.println("\r\n");
  Log.warn("ResetReason=%d, ResetReasonData=%lu", System.resetReason(),
      System.resetReasonData());

  sched.init();
  templateService.init();
  templateHsm.init(&templateHsmService);
  templateHsmService.init(&templateHsm);

  Log.info("setup(): done");
}

void loop() {
  Log.trace("Loop: before sched.run()");
  sched.run();
  Log.trace("Loop: after sched.run()");
}