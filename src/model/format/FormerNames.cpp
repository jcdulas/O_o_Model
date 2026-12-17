#include "oor/model/format/FormerNames.hpp"

#include <algorithm>
#include <array>

namespace oor::model
{

namespace
{

struct FormerName
{
    std::string_view former;
    std::string_view current;
};

// In the order of the former names.
constexpr std::array<FormerName, 136> FORMER_NAMES = {{
    {"AcousticAbsorberBrickProp", "AcousticAbsorberHexaProp"},
    {"AeroBeamSpline2", "AeroBeamSpline"},
    {"AeroBeamSpline5", "AeroBeamSplineBoxList"},
    {"AeroBody2", "AeroBody"},
    {"AeroBodyProp2", "AeroBodyProp"},
    {"AeroFiniteBeamSpline7", "AeroFiniteBeamSpline"},
    {"AeroFiniteSurfaceSpline6", "AeroFiniteSurfaceSpline"},
    {"AeroLiftingPanel1", "AeroLiftingPanel"},
    {"AeroLiftingPanelProp1", "AeroLiftingPanelProp"},
    {"AeroMachBoxPanel3", "AeroMachBoxPanel"},
    {"AeroMachBoxProp3", "AeroMachBoxProp"},
    {"AeroMachFreqPairs2", "AeroMachFreqPairs"},
    {"AeroMachFreqTable1", "AeroMachFreqTable"},
    {"AeroPistonPanel5", "AeroPistonPanel"},
    {"AeroPistonProp5", "AeroPistonProp"},
    {"AeroPrismNodeSet2", "AeroPrismNodeSet"},
    {"AeroSplineEquation3", "AeroSplineEquation"},
    {"AeroStripPanel4", "AeroStripPanel"},
    {"AeroStripProp4", "AeroStripProp"},
    {"AeroSurfaceSpline1", "AeroSurfaceSpline"},
    {"AeroSurfaceSpline4", "AeroSurfaceSplineBoxList"},
    {"AnalysisDofSet1", "AnalysisDofSetList"},
    {"AxisymQuad", "AxisymQuad9"},
    {"AxisymShellProp", "ShellAxisymProp"},
    {"AxisymTria6", "AxisymTria6InlineMat"},
    {"BeamProp3", "Beam3Prop"},
    {"BushProp", "BushingProp"},
    {"BushProp1D", "Bushing1DProp"},
    {"BushProp2D", "Bushing2DProp"},
    {"BushProp2DFreq", "Bushing2DPropFreq"},
    {"BushPropFreq", "BushingPropFreq"},
    {"ConicalShellProp", "ShellConicalProp"},
    {"ContactBody1", "ContactBodyWithParams"},
    {"ContactTable1", "ContactPairList"},
    {"CrackTipProp2D", "CrackTip2DProp"},
    {"CrackTipProp3D", "CrackTip3DProp"},
    {"CylindricalFrame1", "CylindricalFrameByNodes"},
    {"CylindricalFrame2", "CylindricalFrameByPoints"},
    {"DamperDofProperty", "DamperDof"},
    {"DamperDofPropertyExplicit", "DamperDofExplicit"},
    {"DamperScalarProperty", "DamperScalar"},
    {"DesignElemRelation1", "DesignElemRelationLinear"},
    {"DesignElemRelation2", "DesignElemRelationEquation"},
    {"DesignLoadRelation1", "DesignLoadRelationLinear"},
    {"DesignMatRelation1", "DesignMatRelationLinear"},
    {"DesignMatRelation2", "DesignMatRelationEquation"},
    {"DesignPropRelation1", "DesignPropRelationLinear"},
    {"DesignPropRelation2", "DesignPropRelationEquation"},
    {"DesignResp1", "DesignRespStructural"},
    {"DesignResp2", "DesignRespCombined"},
    {"DesignResp3", "DesignRespUserRoutine"},
    {"FixedBoundaryDofSet1", "FixedBoundaryDofSetList"},
    {"FixedBoundaryDofs", "ReductionFixedDofs"},
    {"FixedBoundaryDofs1", "ReductionFixedDofList"},
    {"FreeBoundaryDofSet1", "FreeBoundaryDofSetList"},
    {"FreeBoundaryDofs", "ReductionFreeDofs"},
    {"FreeBoundaryDofs1", "ReductionFreeDofList"},
    {"FreqBetweenModes3", "FreqBetweenModes"},
    {"FreqLinearSteps1", "FreqLinearSteps"},
    {"FreqLogSteps2", "FreqLogSteps"},
    {"FreqModeFractions5", "FreqModeFractions"},
    {"FreqResponseLoad1", "FreqResponseLoadRealImag"},
    {"FreqResponseLoad2", "FreqResponseLoadAmplitudePhase"},
    {"FreqSpreadAroundModes4", "FreqSpreadAroundModes"},
    {"GeneralFrame3", "GeneralFrame"},
    {"GeneralizedDofSet1", "GeneralizedDofSetList"},
    {"HeatCapacityProp5", "HeatCapacityProp"},
    {"HeatFluxBoundaryLoad3", "HeatFluxControlledLoad"},
    {"HeatFluxNodalLoad2", "HeatFluxNodalLoad"},
    {"HeatFluxSurfaceLoad1", "HeatFluxUniformLoad"},
    {"HeatSurfaceProperty", "HeatSurfacePointOrLine"},
    {"IdListSet1", "IdList"},
    {"MassDofProperty", "MassDof"},
    {"MassScalarProperty", "MassScalar"},
    {"ModuleMirror1", "ModuleMirrorByPoints"},
    {"ModuleMirror2", "ModuleMirrorByFrame"},
    {"ModuleRotation1", "ModuleRotationByPoints"},
    {"ModuleRotation2", "ModuleRotationByFrame"},
    {"MonitorElemLoad2", "MonitorElemLoad"},
    {"MonitorIntegratedLoad1", "MonitorIntegratedLoad"},
    {"MonitorNodeForceSum3", "MonitorNodeForceSum"},
    {"MultiPointConstrValue", "MultiPointConstrValueByLoad"},
    {"NonStructMass1", "NonStructMassList"},
    {"NonStructMassLumped1", "NonStructMassLumpedList"},
    {"NonlinearBushForceTables", "NonlinearBushingForceTables"},
    {"NonlinearBushLoad3D", "NonlinearBushingLoad3D"},
    {"NonlinearNegativePowerLoad4", "NonlinearNegativePowerLoad"},
    {"NonlinearPositivePowerLoad3", "NonlinearPositivePowerLoad"},
    {"NonlinearProductLoad2", "NonlinearProductLoad"},
    {"NonlinearTableLoad1", "NonlinearTableLoad"},
    {"OmittedDofSet1", "OmittedDofSetList"},
    {"PlaneStrainQuad", "PlaneStrainQuad9"},
    {"PointForceLoad1", "PointForceLoadAlongLine"},
    {"PointForceLoad2", "PointForceLoadNormal"},
    {"PointMomentLoad1", "PointMomentLoadAlongLine"},
    {"PointMomentLoad2", "PointMomentLoadNormal"},
    {"PropertyListSet4", "PropertyIdList"},
    {"RadiationCavityList", "RadiationCavityElems"},
    {"RadiationCavitySet", "RadiationCavitySelection"},
    {"RectFrame1", "RectFrameByNodes"},
    {"RectFrame2", "RectFrameByPoints"},
    {"RectFrame3", "RectFrameMoving"},
    {"ResidualVectorDofs1", "ResidualVectorDofList"},
    {"RigidBar1", "RigidBarFromA"},
    {"RigidTriaPlate1", "RigidTriaPlateFromA"},
    {"SphericalFrame1", "SphericalFrameByNodes"},
    {"SphericalFrame2", "SphericalFrameByPoints"},
    {"SpringDofProperty", "SpringDof"},
    {"SpringDofPropertyExplicit", "SpringDofExplicit"},
    {"SpringScalarProperty", "SpringScalar"},
    {"SuperelementDesignResp2", "SuperelementDesignRespCombined"},
    {"SuperelementDesignResp3", "SuperelementDesignRespUserRoutine"},
    {"SuperelementFixedDofSet1", "SuperelementFixedDofSetList"},
    {"SuperelementFreeDofSet1", "SuperelementFreeDofSetList"},
    {"SuperelementGeneralizedDofSet1", "SuperelementGeneralizedDofSetList"},
    {"SuperelementUserDofSet1", "SuperelementUserDofSetList"},
    {"TableDynamic1", "TableDynamic"},
    {"TableDynamic2", "TableDynamicShifted"},
    {"TableDynamic3", "TableDynamicScaled"},
    {"TableDynamic4", "TableDynamicPolynomial"},
    {"TableDynamic5", "TableDynamicTwoVariables"},
    {"TableHeat1", "TableHeat"},
    {"TableMaterial1", "TableMaterial"},
    {"TableMaterial2", "TableMaterialShifted"},
    {"TableMaterial3", "TableMaterialScaled"},
    {"TableMaterial4", "TableMaterialPolynomial"},
    {"TableModalDamping1", "TableModalDamping"},
    {"TableMultiVariable0", "TableOneVariable"},
    {"TableMultiVariable1", "TableMultiVariableOrdered"},
    {"TableMultiVariable2", "TableMultiVariableByPoint"},
    {"TableRandomSpectrum1", "TableRandomSpectrum"},
    {"TableStress1", "TableStress"},
    {"TransientFormulaLoad2", "TransientFormulaLoad"},
    {"TransientTableLoad1", "TransientTableLoad"},
    {"TypedListSet3", "TypedIdList"},
    {"UserDofSet1", "UserDofSetList"},
}};
static_assert(std::ranges::is_sorted(FORMER_NAMES, {}, &FormerName::former));

constexpr std::string_view NONLINEAR = "Nonlinear";

} // namespace

bool isFormerCardName(std::string_view name) noexcept
{
    return std::ranges::binary_search(FORMER_NAMES, name, {}, &FormerName::former);
}

std::string_view currentCardName(std::string_view name) noexcept
{
    const auto found = std::ranges::lower_bound(FORMER_NAMES, name, {}, &FormerName::former);
    return found != FORMER_NAMES.end() && found->former == name ? found->current : name;
}

std::string currentResultName(std::string name)
{
    const std::string_view text = name;
    if (isFormerCardName(text))
        return std::string(currentCardName(text));
    if (text.ends_with(NONLINEAR))
    {
        const std::string_view card = text.substr(0, text.size() - NONLINEAR.size());
        if (isFormerCardName(card))
            return std::string(currentCardName(card)) + std::string(NONLINEAR);
    }
    return name;
}

std::string formerNameMessage(std::string_view former)
{
    return std::string(former) + " is the former name of " + std::string(currentCardName(former)) +
           ": write the new one, version 0.8.0 will no longer read the former";
}

} // namespace oor::model
