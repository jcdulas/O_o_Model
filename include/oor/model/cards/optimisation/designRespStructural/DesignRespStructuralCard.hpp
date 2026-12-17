#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/DesignValue.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One DesignRespStructural card: a response of the structure (a stress, a displacement, a weight, a frequency, ...)
// that the design uses as a constraint or as the objective.
//
// Record: DesignRespStructural;id;entryLabel;responseKind;ownerKind;regionId;attributeA;attributeB;
//     <attributes: attribute>
// responseKind is the type of response (Weight, Stress, Displacement, FreqList, AeroFlutter, ...). ownerKind is
// Elements or the name of a property card for the responses of elements (the attributes<i> then number elements or
// properties of that type), the number of a RandomSpectralDensity for the PSD responses, or a word that the response
// defines (Structure or Fluid, FluidStructurePanels, the name of a monitor point). What attributeA, attributeB and
// attribute1, attribute2, ... hold depends on responseKind: an item code, a mode or a LAMINA number, a frequency or a
// time (a real, or one of the words SUM, Average, SSQ, RSS, MAX, MIN), grid points, elements, properties, a set of
// modes, or the word All (superelements). The card keeps each as the deck wrote it (`DesignValue`: blank, integer, real
// or word) and says what the integers of attributes<i> name from the response type
// (`DesignRespStructuralReferences.hpp`). A Through between two of them is a word of the list. regionId groups the
// responses for the screening of constraints and is blank for the default.
struct DesignRespStructuralCard
{
    base::EntityId id = 0; // in the number space of DesignRespStructural, DesignRespCombined and DesignRespUserRoutine
    std::string entryLabel;
    std::string responseKind; // upper case
    DesignValue ownerKind;
    base::EntityId regionId = 0; // 0: blank
    DesignValue attributeA;
    DesignValue attributeB;
    std::vector<DesignValue> attributes; // attribute1, attribute2, ...: a blank inside the list stays a blank
};

} // namespace oor::model
