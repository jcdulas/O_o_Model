#include "oor/analysis/validation/loads/LoadChecks.hpp"

namespace oor::analysis
{

void registerLoadChecks(CheckRegistry& registry)
{
    addForceOnScalarPointCheck(registry);
    addZeroMagnitudeCheck(registry);
    addZeroGravityCheck(registry);
    addLoadCombinationCycleCheck(registry);
    addPressureOnUnsupportedElementCheck(registry);
    addFacePressureLoadSolidFaceCheck(registry);
    addShellPressureLoadNoElementCheck(registry);
    addHeatZeroFluxCheck(registry);
    addTransientTableLoadNoFunctionCheck(registry);
    addUnusedLoadSetCheck(registry);
    addMultiPointConstrValueByLoadWithoutEquationCheck(registry);
    addFreeBodySubsystemCheck(registry);
    addHydrostaticSphericalSystemCheck(registry);
    addImperfectionGeometryUnitCheck(registry);
}

} // namespace oor::analysis
