#include "oor/base/ids/IdSpace.hpp"

namespace oor::base
{

std::string_view idSpaceName(IdSpace space) noexcept
{
    switch (space)
    {
    case IdSpace::Node:
        return "node";
    case IdSpace::Element:
        return "element";
    case IdSpace::Property:
        return "property";
    case IdSpace::Material:
        return "material";
    case IdSpace::Coordinate:
        return "coordinate";
    case IdSpace::Method:
        return "method";
    case IdSpace::DynamicTable:
        return "dynamic table";
    case IdSpace::MaterialTable:
        return "material table";
    case IdSpace::StressTable:
        return "stress table";
    case IdSpace::HeatTable:
        return "heat table";
    case IdSpace::HybridDampingRotorOptionsTable:
        return "damping table";
    case IdSpace::RandomTable:
        return "random table";
    case IdSpace::ThermalMaterial:
        return "thermal material";
    case IdSpace::SurfaceElement:
        return "surface element";
    case IdSpace::AeroElement:
        return "aerodynamic element";
    case IdSpace::AeroProperty:
        return "aerodynamic property";
    case IdSpace::PerCardType:
        return "per card type";
    case IdSpace::Group:
        return "group";
    case IdSpace::None:
        return "none";
    }
    return "unknown";
}

std::string_view idClassName(IdClass idClass) noexcept
{
    switch (idClass)
    {
    case IdClass::MassElement:
        return "mass element";
    case IdClass::RigidElement:
        return "rigid element";
    case IdClass::ShellProperty:
        return "shell property";
    case IdClass::SolidProperty:
        return "solid property";
    case IdClass::BarProperty:
        return "bar property";
    case IdClass::BeamProperty:
        return "beam property";
    case IdClass::RodProperty:
        return "rod property";
    case IdClass::TubeProperty:
        return "tube property";
    case IdClass::BushProperty:
        return "bushing property";
    case IdClass::SpringProperty:
        return "spring property";
    case IdClass::DamperProperty:
        return "damper property";
    case IdClass::ViscousDamperProperty:
        return "viscous damper property";
    case IdClass::ShearPanelProperty:
        return "shear panel property";
    case IdClass::MassProperty:
        return "mass property";
    case IdClass::GapProperty:
        return "gap property";
    case IdClass::FastenerProperty:
        return "fastener property";
    case IdClass::Shared:
        break;
    }
    return "";
}

std::string idClassPlural(IdClass idClass)
{
    std::string name(idClassName(idClass));
    if (!name.empty() && name.back() == 'y')
        return name.substr(0, name.size() - 1) + "ies";
    return name + "s";
}

IdSpace idSpaceOfClass(IdClass idClass) noexcept
{
    switch (idClass)
    {
    case IdClass::MassElement:
    case IdClass::RigidElement:
        return IdSpace::Element;
    case IdClass::ShellProperty:
    case IdClass::SolidProperty:
    case IdClass::BarProperty:
    case IdClass::BeamProperty:
    case IdClass::RodProperty:
    case IdClass::TubeProperty:
    case IdClass::BushProperty:
    case IdClass::SpringProperty:
    case IdClass::DamperProperty:
    case IdClass::ViscousDamperProperty:
    case IdClass::ShearPanelProperty:
    case IdClass::MassProperty:
    case IdClass::GapProperty:
    case IdClass::FastenerProperty:
        return IdSpace::Property;
    case IdClass::Shared:
        break;
    }
    return IdSpace::None;
}

} // namespace oor::base
