#include "TypeRules.hpp"
#include "oor/analysis/validation/compatibility/CompatibilityChecks.hpp"

namespace oor::analysis
{

namespace
{

// The elements whose property card is of a kind of its own: the cohesive interface elements (CohesiveProp), the
// acoustic infinite elements (AcousticInfiniteProp), the two-dimensional bush (Bushing2DProp), the crack tip and seam
// elements (CrackTip2DProp, CrackTip3DProp, SeamProp), the axisymmetric line element and the SOL 700 spring
// (ShellAxisymProp, SpringOffsetProp), and the SOL 700 scalar springs and dampers. The format of each element
// names the property card it takes; SpringPropTable may only be named by a SpringDofExplicit, which the check
// of the ordinary scalar elements already refuses.
class SpecialPropertyTypeCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{
        "compat.special-property-type", base::Severity::Error, "compatibility",
        "A cohesive, infinite acoustic, two-dimensional bush, crack tip, seam, axisymmetric "
        "line, SOL 700 spring or SOL 700 damper element uses a property of another kind."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        reportWrongPropertyType(context, sink,
                                {"CohesiveHexa", "CohesivePenta", "CohesiveAxisymQuad", "CohesiveQuad"},
                                {"CohesiveProp"});
        reportWrongPropertyType(context, sink, {"AcousticInfiniteTria3", "AcousticInfiniteQuad4"},
                                {"AcousticInfiniteProp"});
        reportWrongPropertyType(context, sink, {"Bushing2D"}, {"Bushing2DProp"});
        reportWrongPropertyType(context, sink, {"CrackTip2D"}, {"CrackTip2DProp"});
        reportWrongPropertyType(context, sink, {"CrackTip3D"}, {"CrackTip3DProp"});
        reportWrongPropertyType(context, sink, {"Seam"}, {"SeamProp"});
        reportWrongPropertyType(context, sink, {"ShellAxisym"}, {"ShellAxisymProp"});
        reportWrongPropertyType(context, sink, {"SpringOffsetExplicit"}, {"SpringOffsetProp"});
        reportWrongPropertyType(context, sink, {"SpringDofExplicit"}, {"SpringProp", "SpringPropTable"});
        // The format names a damper property for the SOL 700 damper; ViscousDamperPropNonlinear is the nonlinear
        // damper property of SOL 700.
        reportWrongPropertyType(context, sink, {"DamperDofExplicit"},
                                {"DamperProp", "HeatCapacityProp", "ViscousDamperPropNonlinear"},
                                {"DamperProp", "ViscousDamperPropNonlinear"});
    }
};

} // namespace

void addSpecialPropertyTypeCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<SpecialPropertyTypeCheck>());
}

} // namespace oor::analysis
