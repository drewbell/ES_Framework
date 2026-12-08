/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_Event.h - a definition of an ES_Event
 * Created by Drew Bell, 3/29/2021
 * Amber Agriculture, Inc.
 */


#ifndef _ES_EVENT_H
#define _ES_EVENT_H

#include "queue.h"

struct ES_Event {
    uint16_t EventType;
    uint32_t EventParam;
};

typedef Queue<ES_Event> EventQueue;

#endif
