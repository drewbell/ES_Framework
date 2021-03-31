#ifndef _MY_EVENTS_EXAMPLE_H
#define _MY_EVENTS_EXAMPLE_H

//#define EXAMPLE_EVENTS    // <--- Uncomment this to use the example events,
                            // otherwise these events can disrupt the library
                            // client event preprocessing

#ifdef EXAMPLE_EVENTS      

/****************************************************************************/
// Name/define the events of interest
// Universal events occupy the lowest entries, followed by user-defined events
typedef enum {  ES_NO_EVENT = 0,
                ES_ERROR,  /* used to indicate an error from the service */
                ES_INIT,   /* used to transition from initial pseudo-state */
                ES_TIMEOUT, /* signals that the timer has expired */
                ES_SHORT_TIMEOUT, /* signals that a short timer has expired */
                /* User-defined events start here */
                ES_TOGGLE_STATES,
                ES_FILL_EVENT, 
                ES_DEFER_ME_IN_STATE_A} ES_EventTyp_t ;


#endif      // EXAMPLE_EVENTS

#endif      // _MY_EVENTS_EXAMPLE_H