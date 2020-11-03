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

/* SPECIAl NOTE: 
 * To compile this example, use the following command:
 * "particle compile electron examples/usage/ES_FrameworkCpp.ino 
 *    examples/usage/myEvents.h src --saveTo firmware.bin"
 */

TemplateService tempy(8);
Service* services[] = {&tempy};
ServiceScheduler sched(services, NUM_SERVICES(services), nullptr, 0);

// example of a time-limited scheduler to allow other code in Loop() to run
//ServiceScheduler sched(services, NUM_SERVICES(services), nullptr, 0, 500);  

//SerialLogHandler logHandler;
SerialLogHandler logHandler(LOG_LEVEL_WARN /* for non-application msgs */ , {
    {"app", LOG_LEVEL_TRACE}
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
  Log.info("Loop: before run.");
  sched.run();    
  Log.info("Loop: after run.");
}