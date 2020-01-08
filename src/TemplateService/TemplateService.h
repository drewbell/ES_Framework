/*
  TemplateService.h - Template Service of C++ Events and Services 
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
*/

#ifndef _TEMPLATE_SERVICE_H
#define _TEMPLATE_SERVICE_H

#include "Particle.h"
#include "../ES_FrameworkCpp/ES_Service.h"
#include "../myEvents.h"

typedef enum { InitialState, StateA, StateB} TemplateState_t;

class TemplateService : public Service {
  public:
    TemplateService(uint8_t queueSize)
        : Service(queueSize) {}
    
    bool init(void);                        /* replacing base class method */
    TemplateState_t queryState(void) { return currentState;}
    void postToMyself(void);
    // Add other public methods and variables here
    

  private:
    ES_Event run(ES_Event thisEvent);       /* replacing base class method */
    Timer periodicTimer = Timer(1000, &TemplateService::postToMyself, *this);    
    // add more private methods here 

    TemplateState_t currentState; 
    // Add other private variables here
 
};

#endif  // _TEMPLATE_SERVICE_H
