/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * These are example events. They are used if myEvents.h is not provided by
 * the application. In your application, you should create your own myEvents.h.
 */


#ifndef _MY_EVENTS_DEFAULT_H
#define _MY_EVENTS_DEFAULT_H

// show compiler warning if default events are being used
#define DO_PRAGMA(x) _Pragma(#x)
#define WARNING(msg) DO_PRAGMA(GCC warning msg)
WARNING("myEvents.h is not found, falling back to myEvents_Default.h within ES_Framework library")

// Name/define the events of interest
// Universal events occupy the lowest entries, followed by user-defined events

typedef enum {  ES_NO_EVENT = 0,
                ES_ERROR,  // used to indicate an error from the service
                ES_INIT,   // used to transition from initial pseudo-state
                ES_TIMEOUT, // signals that the timer has expired
                ES_SHORT_TIMEOUT, // signals that a short timer has expired
                ES_ENTRY,   // signals entry into an HSM
                ES_ENTRY_HISTORY,   // signals entry into an HSM back into the last state
                ES_EXIT,    // signals exit from an HSM
                // User-defined events start here
                ES_TOGGLE_STATES,
                ES_FILL_EVENT,
                ES_DEFER_EXAMPLE} ES_EventTyp_t ;

typedef enum {  TIMER_LED_BLINK = 0 } TimerParam_t;

#endif      // _MY_EVENTS_H