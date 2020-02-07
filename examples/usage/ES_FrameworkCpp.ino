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

/* SPECIAl NOTE: 
 * To compile this example, use the following command:
 * "particle compile electron examples/usage/ES_FrameworkCpp.ino 
 *    examples/usage/myEvents.h src"
 */

TemplateService tempy(8);
Service* services[] = {&tempy};
ServiceScheduler sched(services, NUM_SERVICES(services), nullptr, 0, 500);

// SerialLogHandler logHandler(LOG_LEVEL_WARN /* for non-application msgs */ , {
//    {"app", LOG_LEVEL_INFO},
//    {"app.sht31", LOG_LEVEL_ERROR}
// });
SerialLogHandler logHandler;

void setup() {
  sched.init();
  tempy.init();

}

void loop() {
  sched.run();    // TODO(db) try systemThread(enabled) and block with .run

}