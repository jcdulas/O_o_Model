#include "MassProvider.hpp"
#include "oor/analysis/mass/MassErrors.hpp"
#include "oor/model/cards/elements/axisymQuad4/AxisymQuad4Table.hpp"
#include "oor/model/cards/elements/axisymQuad8/AxisymQuad8Table.hpp"
#include "oor/model/cards/elements/axisymQuad9/AxisymQuad9Table.hpp"
#include "oor/model/cards/elements/axisymTria/AxisymTriaTable.hpp"
#include "oor/model/cards/elements/axisymTria6InlineMat/AxisymTria6InlineMatTable.hpp"
#include "oor/model/cards/elements/planeStrainQuad4/PlaneStrainQuad4Table.hpp"
#include "oor/model/cards/elements/planeStrainQuad8/PlaneStrainQuad8Table.hpp"
#include "oor/model/cards/elements/planeStrainQuad9/PlaneStrainQuad9Table.hpp"
#include "oor/model/cards/elements/planeStrainTria3/PlaneStrainTria3Table.hpp"
#include "oor/model/cards/elements/planeStrainTria6/PlaneStrainTria6Table.hpp"
#include "oor/model/cards/elements/planeStressQuad4/PlaneStressQuad4Table.hpp"
#include "oor/model/cards/elements/planeStressQuad8/PlaneStressQuad8Table.hpp"
#include "oor/model/cards/elements/planeStressTria3/PlaneStressTria3Table.hpp"
#include "oor/model/cards/elements/planeStressTria6/PlaneStressTria6Table.hpp"
#include "oor/model/cards/elements/shearPanel4/ShearPanel4Table.hpp"
#include "oor/model/cards/elements/shellQuad4/ShellQuad4Table.hpp"
#include "oor/model/cards/elements/shellQuad4Drilling/ShellQuad4DrillingTable.hpp"
#include "oor/model/cards/elements/shellQuad8/ShellQuad8Table.hpp"
#include "oor/model/cards/elements/shellTria3/ShellTria3Table.hpp"
#include "oor/model/cards/elements/shellTria3Drilling/ShellTria3DrillingTable.hpp"
#include "oor/model/cards/elements/shellTria6/ShellTria6Table.hpp"

// The mass of the shells, the shear panels, the plane elements and the axisymmetric elements.
//
//   ShellProp, ShearPanelProp  area times (density times the thickness of the element + NonStructMass); the thickness
//   is the effective one of the element (the mean of its corner thicknesses when it has some, else the property's), the
//                              density is the one of membraneMatId (bendingMatId when there is no membraneMatId)
//   CompProp, CompPropGlobal  area times (the sum over the plies of density times thickness + NonStructMass)
//   PlanePropNonlinear  density times the volume of the element: a plane strain element is one unit deep and an
//                       axisymmetric
//                    one is a ring of 360 degrees (the geometry gives both)
//   AxisymTria6InlineMat      the same, with the material on the element card

namespace oor::analysis::detail
{

namespace
{

constexpr std::uint8_t SHELL_QUANTITIES = bit(Quantity::Center) | bit(Quantity::Area) | bit(Quantity::Volume) |
                                          bit(Quantity::Thickness) | bit(Quantity::Normal);

// The offset of the card in `row` (the distance from the plane of the grid points to the reference plane of the
// shell, along its normal; the format of ShellQuad4), 0 for a card that has none.
template <typename TableT>
double offsetOf(const TableT& table, std::uint32_t row)
{
    if constexpr (requires { table.card(row).offset; })
        return table.card(row).offset;
    else
        return 0.0;
}

// An element with a property: a shell, a shear panel, a plane or axisymmetric element.
template <typename TableT>
struct ShellShape
{
    static constexpr std::uint8_t QUANTITIES = SHELL_QUANTITIES;

    static void evaluate(const TableT& table, std::uint32_t row, MassContext& context, const ElementValues& geometry,
                         MassValue& value)
    {
        const base::EntityId pid = table.card(row).propId;
        const Owner owner{TableT::NAME.data(), table.idAtRow(row), TableT::INFO.propertyClass};
        const ShellData& data = context.shell(pid, owner);
        value.property = pid;
        value.material = data.material;
        value.center = geometry.center;
        switch (data.kind)
        {
        case ShellData::Kind::Plate:
            value.structural = data.density * geometry.thickness * geometry.area;
            value.nonStructural = data.nsm * geometry.area;
            break;
        case ShellData::Kind::Laminate:
            value.structural = data.massPerArea * geometry.area;
            value.nonStructural = data.nsm * geometry.area;
            break;
        case ShellData::Kind::Volume:
            value.structural = data.density * geometry.volume;
            break;
        case ShellData::Kind::None:
            throw MassError(owner.text(context.model()) + " refers to property " + std::to_string(pid) +
                            ", which is not a shell, shear panel or plane property");
        }
        // Under ModelParams OffsetDefinition ElemOffsetsOnly, the solver's default, the mass stays on the plane of the
        // grid points (an offset leaves the mass properties as they are); under LoadRecoveryOffsets and ElemOffsetZ it
        // is on the reference plane, offset from the grid points along the normal (the element normal:
        // LoadRecoveryOffsets's normals at the grid points are not computed; MassCalculator::offsetMassOf). The
        // bottomOffset of a CompProp or CompPropGlobal moves the plies, not the mass, whatever OFFDEF: the solver uses
        // ElemOffsetsOnly for bottomOffset whatever ModelParams says (ModelParams OffsetDefinition note, bottomOffset
        // does not change the reference plane), and its grid point weight generator keeps the mass of a bottomOffset
        // laminate on the grid point plane.
        const double height = offsetOf(table, row);
        if (context.massOnOffsets() && height != 0.0 && isDefined(geometry.normal))
            value.center = geometry.center + height * geometry.normal;
    }
};

// AxisymTria6InlineMat: the material is on the element.
struct AxisymTria6InlineMatShape
{
    static constexpr std::uint8_t QUANTITIES = bit(Quantity::Center) | bit(Quantity::Volume);

    static void evaluate(const model::AxisymTria6InlineMatTable& table, std::uint32_t row, MassContext& context,
                         const ElementValues& geometry, MassValue& value)
    {
        const model::AxisymTria6InlineMatCard card = table.card(row);
        value.material = card.matId;
        value.center = geometry.center;
        value.structural = context.density(card.matId, Owner{model::AxisymTria6InlineMatTable::NAME.data(), card.id}) *
                           geometry.volume;
    }
};

} // namespace

void registerShellMass(MassRegistry& registry)
{
    registry.add<model::ShellTria3Table, ShellShape<model::ShellTria3Table>>();
    registry.add<model::ShellTria6Table, ShellShape<model::ShellTria6Table>>();
    registry.add<model::ShellTria3DrillingTable, ShellShape<model::ShellTria3DrillingTable>>();
    registry.add<model::ShellQuad4Table, ShellShape<model::ShellQuad4Table>>();
    registry.add<model::ShellQuad8Table, ShellShape<model::ShellQuad8Table>>();
    registry.add<model::ShellQuad4DrillingTable, ShellShape<model::ShellQuad4DrillingTable>>();
    registry.add<model::PlaneStrainQuad9Table, ShellShape<model::PlaneStrainQuad9Table>>();
    registry.add<model::ShearPanel4Table, ShellShape<model::ShearPanel4Table>>();
    registry.add<model::PlaneStrainTria3Table, ShellShape<model::PlaneStrainTria3Table>>();
    registry.add<model::PlaneStrainQuad4Table, ShellShape<model::PlaneStrainQuad4Table>>();
    registry.add<model::PlaneStrainTria6Table, ShellShape<model::PlaneStrainTria6Table>>();
    registry.add<model::PlaneStrainQuad8Table, ShellShape<model::PlaneStrainQuad8Table>>();
    registry.add<model::PlaneStressTria3Table, ShellShape<model::PlaneStressTria3Table>>();
    registry.add<model::PlaneStressQuad4Table, ShellShape<model::PlaneStressQuad4Table>>();
    registry.add<model::PlaneStressTria6Table, ShellShape<model::PlaneStressTria6Table>>();
    registry.add<model::PlaneStressQuad8Table, ShellShape<model::PlaneStressQuad8Table>>();
    registry.add<model::AxisymQuad9Table, ShellShape<model::AxisymQuad9Table>>();
    registry.add<model::AxisymQuad4Table, ShellShape<model::AxisymQuad4Table>>();
    registry.add<model::AxisymQuad8Table, ShellShape<model::AxisymQuad8Table>>();
    registry.add<model::AxisymTriaTable, ShellShape<model::AxisymTriaTable>>();
    registry.add<model::AxisymTria6InlineMatTable, AxisymTria6InlineMatShape>();
}

} // namespace oor::analysis::detail
