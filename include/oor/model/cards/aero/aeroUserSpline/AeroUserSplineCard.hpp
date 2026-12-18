#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

#include <string>

namespace oor::model
{

// One AeroUserSpline card: a spline that a program supplied by the user evaluates, instead of one of the methods of the
// format. The card only says which meshes the spline joins and where its data is.
//
// Record: AeroUserSpline;id;groupName;dependentNodeComponent;independentNodeComponent;dependentElemComponent;
//     independentElemComponent;usage;aeroBoxListId;factorListId;labelListId
// Field 7 (the blank cell before usage) is not used and must be blank; the card has 11 fields. groupName names the
// family of external splines the evaluating program handles (no default, 1 to 8 characters). The four component fields
// are the NAMES of AeroComponent or AeroComponentUnion cards, not IDs: dependentNodeComponent and
// independentNodeComponent give the points of the dependent and the independent mesh (for an aero-to-structure spline
// "dependent" is the aerodynamic side), dependentElemComponent and independentElemComponent their elements. A name is
// kept as written and matched without regard to the case, like every label, and a blank name is an empty string; no
// reference is visited, because a rule between cards (every name must be the name of an AeroComponent or
// AeroComponentUnion) compares them. When a mesh is structural its grid component may be left blank and the points come
// from the connectivity of the element component; the format says both may not be blank, which is read here for each
// mesh: dependentNodeComponent and dependentElemComponent are not both blank, and independentNodeComponent and
// independentElemComponent are not both blank.
//
// aeroBoxListId (ReferenceTarget::AeroList) and factorListId (ReferenceTarget::AeroFactor) are the integer and the real
// data the program reads, and labelListId is the AeroLabelList card of its character data (a plain ID: there is no
// reference target for it, so nothing visits it). The solver never looks inside them. The format gives the
// three no default; they are optional here (0 is blank), since a program that needs no real data has nothing to name.
struct AeroUserSplineCard
{
    base::EntityId id = 0;
    std::string groupName;
    std::string dependentNodeComponent;
    std::string independentNodeComponent;
    std::string dependentElemComponent;
    std::string independentElemComponent;
    SplineUsage usage = SplineUsage::Both;
    base::EntityId aeroBoxListId = 0;
    base::EntityId factorListId = 0;
    base::EntityId labelListId = 0;
};

} // namespace oor::model
