#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace oor::base
{

// The ID spaces of a model. All element types share one id space (in three classes: IdClass), likewise properties,
// materials, coordinate systems and methods; dynamic tables, material tables, stress tables, heat tables, damping
// tables and random tables have separate spaces. Categories
// of the long tail have no cross-type space: an ID is unique per card type there (IdSpace::PerCardType).
enum class IdSpace
{
    Node,
    Element,
    Property,
    Material,
    Coordinate,
    Method,
    DynamicTable,
    MaterialTable,
    // TableStress and TableStressTemperature: the tables of stress dependent properties (IsoMatStressDependent,
    // CreepMat, HyperelasticPolynomialMat, ...)
    StressTable,
    HeatTable,                      // TableHeat and TableHeatTwoVariables: the tables of convection coefficients
    HybridDampingRotorOptionsTable, // TableModalDamping: the modal damping tables (Case Control ModalDampingSelection)
    // TableRandomSpectrum and TableGustSpectrum: the power spectral density tables (RandomSpectralDensity)
    RandomTable,
    // HeatIsoMat and HeatAnisoMat: the heat transfer materials. Apart from the structural id space: the format
    //  lets a HeatIsoMat or HeatAnisoMat have the ID of an IsoMat, AnisoMat2D or AxisymOrthoMat (a coupled
    // model has both), and they must be unique with respect to each other
    ThermalMaterial,
    // HeatSurfaceSide, HeatSurfaceNodes and HeatSurfacePointOrLine: the heat transfer surface elements. Apart from the
    // conduction elements: a SolidHexa 1 may have the HeatSurfaceSide 1 to 6 on its sides
    SurfaceElement,
    // AeroLiftingPanel, AeroBody, AeroMachBoxPanel, AeroStripPanel, AeroPistonPanel: the aerodynamic macro elements.
    // Apart from the structural elements (the format
    AeroElement,
    // reference lets the boxes of an AeroLiftingPanel overlap the IDs of the structure) and unique with
    // respect to each other; the boxes of an aerodynamic panel or body take the IDs from its id on (the AeroBox
    // reference target) AeroLiftingPanelProp, AeroBodyProp, AeroMachBoxProp, AeroStripProp, AeroPistonProp: the
    // properties an aerodynamic panel or body names, one number space for the five cards
    AeroProperty,
    PerCardType,
    // the ID is a set ID shared by several cards (PointForceLoad, SinglePointConstrList, ...): not unique, cards are
    // grouped by it
    Group,
    None   // the card has no ID
};

[[nodiscard]] std::string_view idSpaceName(IdSpace space) noexcept;

// A class of card types within an ID space: an ID is unique within a class, and two cards of different classes may
// have the same ID. The cards of a class are still cards of their space for everything else (a mass element is an
// element: the references, the renumbering and the topology of the elements see it); only the question "is this ID
// already taken?" is asked class by class. The files of the input format show a mass element with the ID of a damper
// or of a rigid element, and a rigid element with the ID of a shell: the format numbers these three kinds apart.
//
// The property space has a class per family of properties: the property cards one element type may name. A shell
// names a ShellProp or a CompProp, never a SolidProp, so a shell property and a solid property may have one ID, as the
// files of the input format show; two properties of one family may not. An element type says which family its
// property is of (CardTypeInfo::propertyClass), and its property is looked for there first (Model::locatePropertyOf).
enum class IdClass : std::uint8_t
{
    Shared,       // the cards of the space that are in no class of their own (the structural elements)
    MassElement,  // PointMassMatrix, PointMassInertia and the four scalar masses, in the element space
    RigidElement, // the rigid elements (RigidBar, RigidBodyStar, RigidInterpolation, ...), in the element space
    // The families of the property space:
    ShellProperty,      // ShellProp, ShellPropNodal, PerforatedShellProp, CompProp, CompPropGlobal, plane properties
    SolidProperty,      // SolidProp, SolidPropHyperelastic, the solid laminates, the properties of Euler elements
    BarProperty,        // BarProp, BarShapeProp, BarArbitrarySectionProp
    BeamProperty,       // BeamProp, BeamShapeProp, BeamLumpedAreaProp, BeamArbitrarySectionProp
    RodProperty,        // RodProp, BeltProp
    TubeProperty,       // TubeProp
    BushProperty,       // BushingProp
    SpringProperty,     // SpringProp, SpringPropTable
    DamperProperty,     // DamperProp, HeatCapacityProp
    ViscousDamperProperty, // ViscousDamperProp, ViscousDamperPropNonlinear
    ShearPanelProperty, // ShearPanelProp
    MassProperty,       // MassProp
    GapProperty,        // GapProp
    FastenerProperty,   // FastenerProp
};

// The number of classes, Shared included (for the arrays indexed by a class).
inline constexpr std::size_t ID_CLASS_COUNT = 17;

// The words that name the cards of a class in a message ("mass element"); empty for IdClass::Shared.
[[nodiscard]] std::string_view idClassName(IdClass idClass) noexcept;
// The same for several cards ("mass elements", "shell properties").
[[nodiscard]] std::string idClassPlural(IdClass idClass);

// One number for an ID within a class: the key of a property and its family in a cache.
[[nodiscard]] constexpr std::uint64_t idInClass(IdClass idClass, std::int32_t id) noexcept
{
    return (static_cast<std::uint64_t>(idClass) << 32U) | static_cast<std::uint32_t>(id);
}

// The ID space the cards of a class live in (IdSpace::None for IdClass::Shared, which belongs to every space).
[[nodiscard]] IdSpace idSpaceOfClass(IdClass idClass) noexcept;

} // namespace oor::base
