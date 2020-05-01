/*
 * Project ES_FrameworkCpp
 * Description: A Cpp Events and Services Framework
 * Author: Drew Bell
 * Date: 1/8/2020
 * 
 */

#include "ES_FrameworkCpp.h"
#include "TemplateService.h"

SYSTEM_THREAD(ENABLED);   // TODO(db) review to ensure all sections that need
                          // to be atomic are marked as such

/* SPECIAl NOTE: 
 * To compile this example, use the following command:
 * "particle compile electron examples/usage/ES_FrameworkCpp.ino 
 *    examples/usage/myEvents.h src --saveTo firmware.bin"
 */

TemplateService tempy(8);
Service* services[] = {&tempy};
ServiceScheduler sched(services, NUM_SERVICES(services), nullptr, 0, 500);

//SerialLogHandler logHandler;
SerialLogHandler logHandler(LOG_LEVEL_WARN /* for non-application msgs */ , {
    {"app", LOG_LEVEL_TRACE}
//    {"app.sht31", LOG_LEVEL_ERROR}
 });

void setup() {
  // wait for serial to connect
  while (millis() < 2000) {
    if (Serial.isConnected()) break;
    delay(100);
  }

  sched.init();
  tempy.init();

}

void loop() {
  sched.run();    // TODO(db) try systemThread(enabled) and block with .run

}