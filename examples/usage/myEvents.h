/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 */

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
                ES_ENTRY,   /* signals entry into an HSM */
                ES_ENTRY_HISTORY,   /* signals entry into an HSM back into the last state*/
                ES_EXIT,    /* signals exit from an HSM */
                /* User-defined events start here */
                ES_TOGGLE_STATES,
                ES_FILL_EVENT,
                ES_DEFER_EXAMPLE} ES_EventTyp_t ;

typedef enum {  TIMER_LED_BLINK = 0 } TimerParam_t;

#endif      // EXAMPLE_EVENTS

#endif      // _MY_EVENTS_EXAMPLE_H