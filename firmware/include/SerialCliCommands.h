/*
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <SerialCli.h>

bool startConfigPortal();
void stopConfigPortal();
bool isConfigPortalActive();
void registerSerialCliCommands(cli::SerialCli &cli);
