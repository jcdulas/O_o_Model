#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AeroPrismNodeSet card: a list of structural grid points defined by a prism over an aerodynamic macro element (an
// aerodynamic panel or body), which a spline names as its structural set.
//
// Record: AeroPrismNodeSet;id;aeroPanelId;spanStart;spanEnd;chordStart;chordEnd;zMaximum;zMinimum
// aeroPanelId is the element ID of the aerodynamic panel or body panel. spanStart and spanEnd are the lower and higher
// span division points of the prism and chordStart and chordEnd the chord ones, as fractions of the panel (the format
// suggests -0.01 and 1.01 to catch the points that lie on the boundary); zMaximum and zMinimum are the heights of its
// top and bottom. A zMaximum or zMinimum of 0.0, which is what a blank field means, stands for infinity. The four
// division points are required reals; the format does not require spanStart < spanEnd or chordStart < chordEnd, so a
// reversed pair is kept (it selects no point). The id is shared with the IdList and TypedIdList cards (a spline names
// any of the three), so the card is in the category Set with IdSpace::Group.
struct AeroPrismNodeSetCard
{
    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0;
    double spanStart = 0.0;
    double spanEnd = 0.0;
    double chordStart = 0.0;
    double chordEnd = 0.0;
    double zMaximum = 0.0;
    double zMinimum = 0.0;
};

} // namespace oor::model
