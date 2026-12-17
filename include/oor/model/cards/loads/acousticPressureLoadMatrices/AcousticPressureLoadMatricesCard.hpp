#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AcousticPressureLoadMatrices card: the acoustic pressure load matrices that a run of an acoustic program exports
// (SOL 108 and 111). The load is selected by the DynamicLoadCombination Case Control command like a
// FreqResponseLoadRealImag, a FreqResponseLoadAmplitudePhase or an AcousticSourceLoad, so id is a dynamic load set ID
// and shares one number space with those cards.
//
// Record: AcousticPressureLoadMatrices;id;dataFileUnit;propertyFileUnit;scaleReal;scaleImaginary;fileLoadCaseId
// dataFileUnit and propertyFileUnit are Fortran unit numbers that an FileAssignment statement of the File Management
// Section binds to the files that program wrote (mapped data and property matrices): they are plain integers, not
// references to any card. The scale factor scaleReal + i scaleImaginary is complex. fileLoadCaseId picks one load case
// of such a file that has several.
struct AcousticPressureLoadMatricesCard
{
    base::EntityId id = 0;
    base::EntityId dataFileUnit = 0;
    base::EntityId propertyFileUnit = 0;
    double scaleReal = 1.0;            // the real part of the scale factor
    double scaleImaginary = 0.0;       // the imaginary part of the scale factor
    base::EntityId fileLoadCaseId = 1; // the load case of the file
};

} // namespace oor::model
