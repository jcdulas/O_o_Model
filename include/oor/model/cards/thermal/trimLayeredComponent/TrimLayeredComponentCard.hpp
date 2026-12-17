#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// The default of the scaling factor of a layer.
inline constexpr double TRIM_LAYERED_DEFAULT_SCALE = 1.0;

// One layer of a TrimLayeredComponent: its global (external) number, the material, the thickness and the scaling
// factor.
struct TrimLayeredComponentLayer
{
    base::EntityId globalPlyId = 0; // the global layer ID, unique among the layers of the card
    base::EntityId matId = 0;       // a PoroElasticMat, IsoMat or FluidMat
    double thickness = 0.0;         // greater than zero
    double scaleFactor =
        TRIM_LAYERED_DEFAULT_SCALE; // how much the thickness follows a change of the total one, 0.0 or more

    [[nodiscard]] bool operator==(const TrimLayeredComponentLayer&) const noexcept = default;
};

// One TrimLayeredComponent card: the layers of a 1D analytical trim component (a stack of porous or elastic materials
// with no mesh of its own), listed from the bottom one. The card goes in the Bulk Data of the trim component (`BEGIN
// bulkModulus TrimComponent`, with the TypedIdList and PlotSurface cards) and takes precedence over a finite element
// definition of the component. The TypedIdList names the PlotSurface surface mesh that is the bottom surface the layers
// are stacked up from; another PlotSurface mesh is the top surface, and a TrimComponentCoupling1D gives the interface
// coupling of both.
//
// Record: TrimLayeredComponent;id;<layers: globalPlyId;plyMatId;plyThickness;plyScaleFactor>
// The format draws a layer to a line, in the first four fields of the line; the fifth to eighth are blank cells.
//
// id is the ID of a TypedIdList of PlotSurface cards: the card is a reference to it and its own ID is the number of
// that TypedIdList. Several TrimLayeredComponent cards may exist for different TypedIdList cards, and the format only
// recommends that the id be unique, so no ID space is unique (IdSpace::Group) and the repeat of an id is a rule between
// cards. globalPlyId<i> is the number the user gives the layer, unique within the card; the layers are in the order of
// their stack, from the bottom layer, and the order of the lines is that order (the globalPlyId is not the position).
// plyMatId<i> is a material and plyThickness<i> a thickness greater than zero; plyScaleFactor<i> is the factor that
// decides how much of a change of the total thickness the layer takes, 0.0 or more and 1.0 when blank. A card has at
// least one layer.
struct TrimLayeredComponentCard
{
    base::EntityId id = 0; // the TypedIdList of PlotSurface cards, which is also the ID of the card
    std::vector<TrimLayeredComponentLayer> layers;

    [[nodiscard]] bool operator==(const TrimLayeredComponentCard&) const noexcept = default;
};

} // namespace oor::model
