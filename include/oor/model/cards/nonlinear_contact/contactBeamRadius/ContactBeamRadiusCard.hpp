#pragma once

#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One ContactBeamRadius card: the equivalent radius of beams for the node-to-segment beam-to-beam contact (SOLs 101 and
// 400): the radius of the beam elements or bodies it lists, or the default radius of all beam elements. The radius of
// an element overrides the one of its body, which overrides the default.
//
// Record: ContactBeamRadius;radius;idKind;<ids: entityId>
// over as many continuation lines as needed. idKind is ElemId (the IDs are beam elements: Rod2, Bar2, Beam2, Beam3; the
// default), Body (the IDs are ContactBody entries) or All (no ID: the default radius of every beam).
struct ContactBeamRadiusCard
{
    double radius = 0.0;           // the outer radius of a tube or round bar; for another section an equivalent radius
    std::string idKind = "ElemId"; // ElemId, Body or All
    std::vector<ContactRun> ids;   // the beam elements or bodies; empty with All
};

} // namespace oor::model
