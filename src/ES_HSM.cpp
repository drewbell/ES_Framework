/*
 * SPDX-FileCopyrightText: 2019-2025 Amber Agriculture, Inc.
 * SPDX-FileCopyrightText: 2026 Drew Bell
 * SPDX-License-Identifier: MIT
 *
 * ES_HSM.h - a base class for hierarchical state machines. Used as-is, this
 * class is for lower nexted state machines and is NOT a service. All HSMs should
 * build the highest level of the HSM from the HSM_Service class, which inherits
 * the HSM class and the Service class.
 *
 * Created by Drew Bell, 7/14/2024
 * Amber Agriculture, Inc.
 */

#include "ES_HSM.h"