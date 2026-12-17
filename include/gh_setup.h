#ifndef GH_SETUP_H
#define GH_SETUP_H

#include <Arduino.h>
#include "greenhouse.h"

bool gh_setup_all(Greenhouse& gh, SendDataCallback sendCallback, bool run_tests = true);

#endif