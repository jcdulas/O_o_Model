#include "ExitProbe.hpp"

// A process that ran a query through a shared library must end: the test fails by its time limit when the shared
// workers of runQuery keep the process from ending.
int main()
{
    return oorExitProbeRowCount() == 1 ? 0 : 1;
}
