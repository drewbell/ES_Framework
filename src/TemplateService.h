/*
  TemplateService.h - Template Service of C++ Events and Services 
  Created by Drew Bell, 12/3/2019
  Amber Agriculture, Inc. 
*/

#ifndef _TEMPLATE_SERVICE_H
#define _TEMPLATE_SERVICE_H

#include "Particle.h"
#include "ES_FrameworkCpp.h"
#include "myEvents.h"
#include "ES_DeferRecall.h"

typedef enum { InitialState, StateA, StateB} TemplateState_t;

//class DeferralQueue;  // forward declare

class TemplateService : public Service {
  public:
    //TemplateService(uint8_t queueSize): Service(queueSize) {}
    TemplateService(uint8_t queueSize): Service(queueSize), 
        deferralQueue(10, &TemplateService::recallPost, *this) {}
    
    bool init(void);                        /* replacing base class method */
    TemplateState_t queryState(void) { return currentState;}
    bool recallPost(ES_Event thisEvent);
    void postToMyself(void);
    // Add other public methods and variables here
    

  private:
    ES_Event run(ES_Event thisEvent);       /* replacing base class method */
    Timer periodicTimer = Timer(500, &TemplateService::postToMyself, *this);    
    // add more private methods here 

    TemplateState_t currentState; 
    DeferralQueue deferralQueue;
    //DeferralQueue deferralQueue = {10, &TemplateService::recallPost, *this};
    //DeferralQueue deferralQueue = {10, &TemplateService::recallPost, *this};
    //DeferralQueue deferralQueue(10, this->post);
    //DeferralQueue deferralQueue(10, &TemplateService::post);
    // Add other private variables here
};

#endif  // _TEMPLATE_SERVICE_H
