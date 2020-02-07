/*
 * Project ES_FrameworkCpp
 * Description: A Cpp Events and Services Framework
 * Author: Drew Bell
 * Date: 1/8/2020
 * 
 * TODO(db) likely need to make this a library to take advantage of reuse. See
 * NFC_demo commit 07a54481 for working path example. 
 */

#include "ES_FrameworkCpp.h"
#include "TemplateService.h"
#include "flag.h"

#define EXAMPLE_EVENTS

TemplateService tempy(8);
Service* services[] = {&tempy};
ServiceScheduler sched(services, NUM_SERVICES(services), nullptr, 0, 0);

// SerialLogHandler logHandler(LOG_LEVEL_WARN /* for non-application msgs */ , {
//    {"app", LOG_LEVEL_INFO},
//    {"app.sht31", LOG_LEVEL_ERROR}
// });
SerialLogHandler logHandler;

// setup() runs once, when the device is first turned on.
void setup() {
  // Put initialization like pinMode and begin functions here.
  sched.init();
  tempy.init();

}

// loop() runs over and over again, as quickly as it can execute.
void loop() {
  // The core of your code will likely live here.
  Log.info("LOOOP");
  sched.run();    // TODO(db) try systemThread(enabled) and block with .run

}