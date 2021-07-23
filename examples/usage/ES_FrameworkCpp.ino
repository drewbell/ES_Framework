/*
 * Project ES_FrameworkCpp
 * Description: A Cpp Events and Services Framework
 * Author: Drew Bell
 * Date: 1/8/2020
 * 
 */

#include "ES_FrameworkCpp.h"
#include "TemplateService.h"

SYSTEM_THREAD(ENABLED);  
SYSTEM_MODE(SEMI_AUTOMATIC);

/* SPECIAl NOTE: 
 * To compile this example, use the following command:
 * (1) uncomment line 4 in examples/usage/myEvents.h, relating to #define EXAMPLE_EVENTS
 * (2) particle compile electron examples/usage/ES_FrameworkCpp.ino examples/usage/myEvents.h src --saveTo firmware.bin"
 */

#define NO_CHECKERS_ARR_PTR nullptr
#define NO_CHECKERS_COUNT 0

TemplateService tempy(8, "app.tempy");
Service* services[] = {&tempy};
ServiceScheduler sched(services, NUM_SERVICES(services), 
    NO_CHECKERS_ARR_PTR, NO_CHECKERS_COUNT, 1000);

SerialLogHandler logHandler(LOG_LEVEL_WARN /* for non-application msgs */ , {
    {"app", LOG_LEVEL_WARN},
    {"app.service", LOG_LEVEL_WARN},
    {"app.sched", LOG_LEVEL_WARN},
    {"app.defer", LOG_LEVEL_TRACE},
    {"app.tempy", LOG_LEVEL_TRACE},
    {"svc", LOG_LEVEL_WARN},
    {"dfq", LOG_LEVEL_WARN}
 });

void setup() {
  // wait for serial to connect
  while (millis() < 5000) {
    if (Serial.isConnected()) break;
    delay(100);
  }
  delay(1000);
  Serial.println();
  Log.warn("ResetReason=%d, ResetReasonData=%lu", System.resetReason(), 
      System.resetReasonData());

  sched.init();   // tempy.init() is called by sched.init()
  tempy.init();
}

void loop() {
  Log.info("Loop: before run.");
  sched.run();    
  Log.info("Loop: after run.");
}