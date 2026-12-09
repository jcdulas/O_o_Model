#pragma once

#include "oor_exit_probe_export.h"

// Runs one named query on a small model, from inside a shared library. Returns the number of rows of the table.
extern "C" OOR_EXIT_PROBE_EXPORT int oorExitProbeRowCount();
