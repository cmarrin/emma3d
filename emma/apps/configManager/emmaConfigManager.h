#pragma once

#include "resource.h"

#include "Emma.h"

void logSystem(char* s);
bool logOperatingSystem(Emma::OgreLoader*, uint32_t& majorVersion, uint32_t& minorVersion);
uint32_t logDirectXVersion(Emma::OgreLoader*);
