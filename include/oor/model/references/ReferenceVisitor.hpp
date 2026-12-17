#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <string_view>

namespace oor::model
{

// What a reference field points to. Most are ID spaces; the others are sets that several cards share.
enum class ReferenceTarget
{
    Node,        // a Node, or any other point of the node ID space (a scalar point is one)
    NodeInRange, // a node ID in a Through range: renumbered like a node, but allowed not to exist (the solver skips the
                 // gaps); also the grid point of the WeightReferenceNode parameter, which may name no grid point
                 // (ParameterReferences.hpp)
    // a field that takes a grid point or a scalar point (SpringDof node1, Beam2 warpingPointA): renumbered like a node;
    // it may name a scalar point that no ScalarPoint defines (the format lets a scalar element define its scalar points
    // by naming them), so it is allowed not to exist
    ScalarOrGridPoint,
    Element,
    // an element ID in a Through range (ShellPressureLoad, PlateTemperatureLoad, LineElemTemperatureLoad): renumbered
    // like an element, but allowed not to exist (the solver skips the gaps)
    ElementInRange,
    // a HeatSurfaceSide, HeatSurfaceNodes or HeatSurfacePointOrLine: the heat transfer surface element (FreeConvection,
    // HeatFluxUniformLoad, RadiationToSpace, ...)
    SurfaceElement,
    SurfaceElementInRange, // a surface element in a Through list: renumbered like one, but allowed not to exist
    Property,
    // a property ID of a non-structural mass card (NonStructMass, NonStructMassList, NonStructMassLumped,
    // NonStructMassLumpedList): renumbered like a property, but allowed not to exist (undefined property IDs are
    // ignored)
    PropertyInRange,
    // an IsoMat, AnisoMat2D, ...; a field that names the material of a property may also name a HeatIsoMat or
    // HeatAnisoMat (below)
    Material,
    // a HeatIsoMat or HeatAnisoMat (the id of a HeatIsoMatTemperature, HeatAnisoMatTemperature, FreeConvectionProp,
    // ForcedConvectionProp)
    ThermalMaterial,
    Coordinate,
    DynamicTable,
    MaterialTable,
    // a TableStress or TableStressTemperature (IsoMatStressDependent, CreepMat, HyperelasticPolynomialMat, ...)
    StressTable,
    HeatTable, // a TableHeat or TableHeatTwoVariables
    // a TableModalDamping (ModalDampingSelection also takes a TableDynamic: it is looked for in the dynamic table space
    // too)
    HybridDampingRotorOptionsTable,
    RandomTable, // a TableRandomSpectrum or TableGustSpectrum (RandomSpectralDensity)
    Method,
    LoadCombinationSet,  // the set ID of a LoadCombination, a PointForceLoad, ...
    ConstraintSet,       // a SinglePointConstr/SinglePointConstrUnion/MultiPointConstr set ID
    // the set ID of a FreqResponseLoadRealImag/TransientTableLoad/DynamicLoadScale/... card (a DynamicLoadCombination
    // term)
    DynamicLoadSet,
    ExcitationSet, // the set a dynamic load excites with: a DynamicLoadScale set or a static load set (excitationId)
    // the excitationId that a StaticLoadSequence card defines: not reported (it is the definition), renumbered like
    // ExcitationSet, and found by an excitationId that names it
    ExcitationDefined,
    FrequencySet,  // the set ID of FreqList, FreqLinearSteps, FreqLogSteps, FreqBetweenModes, FreqSpreadAroundModes,
                   // FreqModeFractions
    ComplexMethod, // the ID of a ComplexEigenMethod (and of the ComplexEigenPoles cards that go with it):
                   // ComplexEigenMethodSelection
    DelaySet,      // the set ID of a DynamicLoadDelay (the DynamicLoadDelay field of a dynamic load)
    PhaseSet,            // the set ID of a DynamicLoadPhase
    TimeStepSet,         // the ID of a TransientTimeSteps or NonlinearTimeSteps
    NonlinearSet,        // the ID of a NonlinearStaticParams (and of its ArcLengthParams)
    RandomSet,           // the set ID of RandomSpectralDensity and RandomTimeLags cards
    TransferFunctionSet, // the set ID of TransferFunction cards
    // the set ID of TransientInitialCondition cards (InitialConditionSelection also names a set of temperatures: a
    // NodeTemperatureLoad or DefaultTemperatureLoad set)
    InitialConditionSet,
    Set,                      // an IdList/TypedIdList ID
    HeatBoundaryProperty,     // the id of a HeatSurfaceProp (HeatSurfacePointOrLine)
    ConvectionProperty,       // the id of a FreeConvectionProp (FreeConvection)
    ForcedConvectionProperty, // the id of a ForcedConvectionProp (ForcedConvection)
    RadiationMaterial,    // the id of a RadiationProp (the frontRadiationPropId and backRadiationPropId of the surface
                          // elements)
    ViewFactorFaceFactor, // the id of a ViewFactorFace (the frontViewId and backViewId of the surface elements)
    // the id of a RadiationCavity, RadiationCavityElems, RadiationExchangeMatrix or ViewFactorIntegration
    RadiationCavity,
    // ContactBody, ContactBodyWithParams, ContactFaceRegion, ContactNodeRegion: a body of a contact pair
    ContactBody,
    // ContactElemSurface, ContactPropertyRegion, ContactBoxRegion, ... and the rigid surfaces ContactPatchSurface,
    // ContactBezierSurface, ...: what a body is made of
    ContactSurface,
    ContactRigid,   // ContactRigidMotion: the motion of a rigid contact body
    ContactBodyParameters,      // ContactBodyParams: the parameters of a contact body
    ContactGeometricParameters, // ContactPairGeomParams: the geometric parameters of a contact pair
    ContactPhysicalParameters,  // ContactPairPhysicalParams: the physical parameters of a contact pair
    ContactPair,                // ContactPair and ModuleContactPair: a contact pair
    // ContactPairList, ContactTable, ContactSetUnion, ContactSet and ModuleContactTable: a contact table
    ContactTable,
    // what Case Control ContactSelection=n selects: a ContactPairList or ContactTable, or directly a ContactPair
    ContactSelection,
    TrimmingCurve,              // ContactTrimCurve: the trimming curve of a NURBS surface
    SlidelineSegments,          // SlidelineSegments: the line segments of a slideline contact region
    SlidelineContact,           // ContactSlideline: a slideline contact region
    SlidelineFriction,          // SlidelineFriction: the friction of a slideline contact region
    NonlinearStep,              // NonlinearStepControl: the load or time stepping of a nonlinear analysis
    NonlinearHarmonic,          // NonlinearHarmonicParams: the parameters of a nonlinear harmonic response
    // NonlinearHarmonicFreqList, NonlinearHarmonicFreqSteps and NonlinearHarmonicFreqContinuation: the forcing
    // frequencies of a nonlinear harmonic response
    NonlinearFrequency,
    // DeflagrationStateEquation, GammaLawStateEquation, IgnitionGrowthStateEquation, ...: the equation of state an
    // EulerMat names
    EquationOfState,
    // ElasticShearModel, PolynomialShearModel, UserShearModel: the shear model an EulerMat names
    ShearModel,
    // HydrodynamicYield, JohnsonCookYield, VonMisesYield, ...: the yield model an EulerMat names
    YieldModel,
    // JohnsonCookFailure, MaxPlasticStrainFailure, UserFailureModel: the failure model an EulerMat names
    FailureModel,
    SpallModel, // ConstantSpallation: the spall model an EulerMat names
    // EulerMeshGenerator: an Euler mesh (an EulerLagrangeCoupling, EulerBarrier or flow boundary names it)
    EulerMesh,
    MeshBias,                   // EulerMeshBias: the mesh size variation an EulerMeshGenerator names
    EulerBodyForce,             // EulerBodyForce and EulerBodyForceSet: a body force on Euler elements
    EulerRegionSet,             // EulerForceRegion: the set of Euler regions an EulerBodyForceSet names
    // InitialSurfaceVolume, CylinderShape, SphereShape: a geometric shape that defines an Euler region
    EulerRegionShape,
    Coupling,                   // EulerLagrangeCoupling: an Euler-Lagrange coupling surface
    CouplingOptions,            // CouplingOptions: the set of coupling options an EulerLagrangeCoupling names (setId)
    CohesiveFriction,           // CohesiveFriction: a cohesive friction model
    // CouplingCohesiveFriction: the set of cohesive frictions an EulerLagrangeCoupling names (setId)
    CohesiveFrictionSet,
    CouplingFailure,            // CouplingFailedSegmentFlow: the surroundings of a failed coupling surface segment
    HydrostaticPreset,          // EulerHydrostaticPreset: a hydrostatic preset of the Euler densities
    GasBag,                     // GasBag: a gas bag with a uniform pressure
    // GasBagLeakage: the set of porosity definitions a GasBag or EulerLagrangeCoupling names (setId)
    Leakage,
    // SurfacePermeability, GasBagPermeableLink, CouplingHoleToCoupling, CouplingHoleToGasBag, PorousFlowBoundary,
    // PorousTimeFlowBoundary, GasBagVentHole, PorousHydrostaticBoundary, PorousUserBoundary: the porosity model a
    // GasBagLeakage names
    Porosity,
    InflatorSet, // InflatorInlet: the set of inflators a GasBag or EulerLagrangeCoupling names (inflatorId)
    // ColdGasInflator, HybridInflator, TankTestInflator, StandardInflator: the inflator model an InflatorInlet names
    Inflator,
    InflatorGas, // InflatorGas: a gas of an inflator or of an initial gas composition
    GasFractions,         // HybridInflatorFractions: the gas fractions of a hybrid inflator as a function of time
    InitialGas,           // InitialGasComposition: the initial gas composition of a gas bag or a coupling surface
    DesignVariable,       // the ID of a DesignVar (designVarIds<i>, dependentVarId, independentId)
    DesignEquation,       // the id of a DesignEquation
    // a DesignRespStructural, DesignRespCombined or DesignRespUserRoutine (responseId of a DesignConstr, responseIds<k>
    // and combinedResponseIds<k> of a DesignRespCombined, DesignObjectiveSelection)
    DesignResponse,
    // the constraintSetId of a DesignConstr or a DesignConstrUnion (memberSetId<i> of a DesignConstrUnion,
    // SubcaseDesignConstrSelection, GlobalDesignConstrSelection)
    DesignConstraintSet,
    // the ID of a DesignPropRelationLinear or a DesignPropRelationEquation (DPIPi, DPI2Pi of a DesignRespCombined or
    // DesignRespUserRoutine)
    PropertyRelation,
    MaterialRelation,     // the ID of a DesignMatRelationLinear or a DesignMatRelationEquation (matRelationIds,
                          // matRelation2Ids)
    ConnectivityRelation, // the ID of a DesignElemRelationLinear or a DesignElemRelationEquation (elemRelationIds,
                          // elemRelation2Ids)
    // an AeroLiftingPanel, AeroBody, AeroMachBoxPanel, AeroStripPanel, AeroPistonPanel (the aerodynamic panel or body
    // of a spline, a B of an AeroLiftingPanelProp, an aerodynamic panel or body list of an AeroComponent)
    AeroElement,
    // the aerodynamic panel or body of an AeroSurfaceSplineBoxList: an AeroLiftingPanel, AeroBody, AeroMachBoxPanel,
    // AeroStripPanel, AeroPistonPanel, or the component (componentId) of the AeroQuad4 and AeroTria3 of an aerodynamic
    // mesh (AeroSurfaceSplineBoxList: "aerodynamic component"); renumbered like an aerodynamic panel or body where an
    // aerodynamic panel or body has the ID
    AeroPanelOrComponent,
    AeroBox, // an aerodynamic box: an ID in the range an aerodynamic panel or body takes from its id on (BOX1, ID1,
             // boxId of a spline, the items of an AeroBoxList). It may name nothing (an AeroBoxList of a Mach box or an
             // aerodynamic mesh holds other numbers) and is renumbered with the aerodynamic panel or body that owns it
    AeroProperty, // an AeroLiftingPanelProp, AeroBodyProp, AeroMachBoxProp, AeroStripProp, AeroPistonProp (the id of
                  // an aerodynamic panel or body)
    // an AeroBoxList (an AeroControlSurface, an AeroComponent, an AeroSurfaceSplineBoxList or an AeroBeamSplineBoxList)
    AeroList,
    // an AeroFactorList (the divisions of an aerodynamic panel or body, the arrays of an aerodynamic property, the data
    // of an AeroControlSchedule)
    AeroFactor,
    AeroFlutterFactor,  // an AeroFlutterFactors (the densityFactorsId, machFactorsId and reducedFreqFactorsId or
                        // detonationSpeed of an AeroFlutter)
    AeroControlSurface, // an AeroControlSurface (the controlSurfaceId of an AeroControlSchedule)
    AeroTrimSet,        // an AeroTrim or AeroTrim2 (Case Control TrimSelection)
    AeroFlutterSet,     // an AeroFlutter (Case Control FlutterMethodSelection)
    AeroGustSet,        // an AeroGust (Case Control AeroGust)
    DivergenceSet,      // an AeroDivergence (Case Control AeroDivergence)
    ControlSchedule,    // an AeroControlSchedule (Case Control AeroControlSchedule)
    // an AeroControlVector (Case Control AeroReferenceControlVector, the controlVectorId of an AeroDownwash,
    // AeroForceVector or AeroPressureVector)
    ControlVector,
    AeroNode,           // an AeroNode (the points of an AeroQuad4 or an AeroTria3)
    AeroScale,          // an AeroNodeScale (the id of an AeroNode)
    // a superelement number: a part ([model;SuperelementPart;n]), a list superelement (SuperelementInteriorNodes,
    // SuperelementElemTransfer, SuperelementBulkOptions, SuperelementExteriorPoints, SuperelementCopyPoints, or the
    // superelementId of a Node) or 0, the residual structure (the superelementId of nearly every card of the family,
    // and of the Case Control SuperelementSelection, SuperelementAllSteps, SuperelementDataRecovery, ...)
    Superelement,
    MassIncrement, // the number of a mass increment: [model;MassModel;n], or the MassModel of
                   // [model;SuperelementPart;n] MassModel=m (the IDi of a MassCaseCombination); 0 is the base mass case
    MassCombination, // a MassCaseCombination (Case Control MassCaseCombination)
    // an AeroSurfaceSpline, AeroBeamSpline, their BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline,
    // AeroFiniteBeamSpline, AeroUserSpline, AeroSplineStripBlend, AeroSplineCurveBlend or AeroRigidSpline (splineId1
    // and splineId2 of an AeroSplineStripBlend, AeroSplineCurveBlend or AeroSplineRelaxation)
    AeroSpline,
    HybridDampingRotorOptionsSpecification, // a HybridDampingRotorOptions (Case Control RotorDampingSelection and
                                            // SuperelementDampingSelection)
    // a HybridDamping (the hybridDampingId of a HybridDampingRotorOptions, the HybridDamping of a RotorHybridDamping)
    HybridDamping,
    ElementList, // a FluidMassElemList (oneSideElemListId and bothSidesElemListId of a FluidVirtualMass)
    // a ModuleTranslation, ModuleRotationByPoints, ModuleRotationByFrame, ModuleMirrorByPoints or ModuleMirrorByFrame
    // (the id<i> of a ModuleMoveSequence)
    ModuleMove,
    // a TableOneVariable, TableMultiVariableOrdered or TableMultiVariableByPoint or TableScattered3D (the SOL 400
    // materials, a GeneralFrame); a TableMaterial field falls back to it
    MultiDimensionalTable,
    // the stressStrainTableId of an ElastoPlasticMat: a TableStress or TableStressTemperature, or a TableOneVariable,
    // TableMultiVariableOrdered or TableMultiVariableByPoint (ElastoPlasticMat: "TableStress or table
    // of several variables"); looked up and renumbered like StressTable where a stress table has the ID
    StressOrMultiDimensionalTable,
    FatigueTable,         // a TableFatigueHistory (the id of a FatigueLoad)
    ImperfectionCase,     // an ImperfectionCase (Case Control ImperfectionSelection)
    ImperfectionGeometry, // an ImperfectionGeometry (the id<i> of an ImperfectionCase)
    GeometricBoundary,    // a GeomBoundaryCurve (the BIDs of the boundaryList of a LineInterface)
    AdaptivityCriterion,  // an AdaptiveRefineCriterion (the id of an AdaptiveRefineControl)
    AdaptivitySet,        // an AdaptiveRefineControl (Case Control MeshAdaptivitySelection)
    // a RotorLineNodes, RotorModel3D, RotorAxisym or RotorSuperelement (the id of a RotorRelativeSpin,
    // RotorTransientSpin, ReferenceRotor, SuperelementReferenceRotor, RotorInitialBend and RotorHybridDamping)
    Rotor,
    // a DesignDiscreteValues (the DesignDiscreteValues of a DesignVar, the discreteValuesId of a DesignTopometryRegion,
    // the discreteValuesId of a CampbellDiagram)
    DiscreteValueSet,
    // a UserFileName (the userNumber of the load history file table, the id of a ResultFileModules, a FatigueLoad file)
    UserDefinedName,
    FatigueProperty,     // a FatigueProp (the fatiguePropIds of a FatigueDefinition)
    FatigueLoad,         // a FatigueLoad (the fatigueLoadId<i> of a FatigueEvent)
    FatigueEvent,        // a FatigueEvent or a FatigueSequence (the eventOrSequenceId<i> of a FatigueSequence)
    EulerInitialization, // an EulerInitialRegions (the id of an EulerRegionProp)
    // the group of InitialConditionRegion cards that share a groupId (the groupId of an EulerInitialRegions)
    EulerInitialRegions,
    InitialValueSet, // an InitialConditionValues (the second id of an InitialConditionRegion)
    // the GasBagHeatTransfer cards that share a setId (the setId of an EulerLagrangeCoupling and of a GasBag)
    HeatLossSet,
    HeatTransferModel,   // a GasBagConvection or a GasBagRadiation (the modelId of a GasBagHeatTransfer)
    CosimulationGroup,   // a CosimulationArea (the id1 and id2 of a CosimulationService)
    CosimulationInput,   // a CosimulationInputs (the inputId of a CosimulationService)
    CosimulationOutput,  // a CosimulationOutputs (the id of a CosimulationService)
    CosimulationService, // a CosimulationService (the id<i> of a CosimulationSelection)
    WettedElement,       // a WettedElemSide or a WettedElemNodes (the id<i> of a WettedSurface)
    WettedSurface,       // a WettedSurface (the id of a WettedSurfaceLoad)
    BrakeProperty,       // a BrakeProp (the BProp_ID of a BrakeSystem)
    BrakeMotion,         // a BrakeMotion (the motion IDs of a BrakeSystem)
    BrakeSqueal,         // a BrakeSqueal, a BrakeSystem or a ModuleBrakeSystem (Case Control BrakeSqueal)
    // a FrfComponent (the id of a FrfConnection, FrfFlexibleConnection, FrfReleasedDofs, FrfSinglePointConstr,
    // FrfAssemblyLoadDelay, FrfAssemblyLoadScale and FrfAssemblyLoadPhase)
    FrfComponent,
    BushingForceSet,  // a NonlinearBushingForceTables (the id of a NonlinearBushingLoad3D)
    LoadStepControl,  // a StepControlCriteria (the table of a NonlinearStepControl)
    TemperatureGroup, // a TemperatureTimeGroup (the groupId of a TimeTemperatureLoad)
    MonteCarloSet,    // a MonteCarloParams (Case Control MonteCarloParams)
    DeactivatedElementSet, // a DeactivatedElems (Case Control DeactivatedElems)
    TransferPathSet,       // a TransferPathSetup (Case Control TransferPathSelection)
    IterativeSolver,       // an IterativeSolverOptions (Case Control IterativeSolverSelection)
    // a MetadataGroup (the id of a MetadataBooleanPairs, MetadataIntegerPairs, MetadataRealPairs and
    // MetadataTextPairs)
    MetadataGroup,
    Other
};

// Visits the ID fields of a card that point to other cards. Renumbering, validation and reference resolution are
// visitors: each card type lists its references once (CardTable::visitReferences), so that those operations work on
// every card type.
//
// visit() receives the field name, what it points to and the current ID (0 where the field is blank); it returns the
// ID the field should hold afterwards. A visitor that only looks returns `id` unchanged.
class ReferenceVisitor
{
public:
    virtual ~ReferenceVisitor() = default;
    virtual base::EntityId visit(std::string_view field, ReferenceTarget target, base::EntityId id) = 0;

    // A reference to an ID that lives in the model of another superelement: the grid points of SuperelementConnection,
    // SuperelementBoundarySearch and SuperelementExcludedNodes name those of superelement superelementIdA, and the
    // design variables of SuperelementDesignLink those of the part they name. The ID is looked up (and, in a
    // renumbering, rewritten) in `Model::superelementModel(superelement)`: the part
    // [model;SuperelementPart]=superelement when the deck has one, else the residual structure. A visitor that does not
    // follow references across the parts keeps the default, which leaves the ID as it is.
    virtual base::EntityId visitInSuperelement([[maybe_unused]] std::string_view field,
                                               [[maybe_unused]] ReferenceTarget target, base::EntityId id,
                                               [[maybe_unused]] base::EntityId superelement)
    {
        return id;
    }

    // A reference to an ID that lives in a part of the deck named by its BEGIN kind and number: the IdList and
    // TypedIdList of a TrimComponentCoupling or TrimComponentCoupling1D are in the part [model;TrimComponent;id], the
    // grid points an MD card places in module n are in [model;ModuleSection;n] (or in the primary module that module n
    // copies). The ID is looked up (and, in a renumbering, rewritten) in the models PartScopes::modelsOfPart gives. A
    // visitor that does not follow references across the parts keeps the default, which leaves the ID as it is.
    virtual base::EntityId visitInPart([[maybe_unused]] std::string_view field, [[maybe_unused]] ReferenceTarget target,
                                       base::EntityId id, [[maybe_unused]] std::string_view partKind,
                                       [[maybe_unused]] std::int64_t partId)
    {
        return id;
    }
};

} // namespace oor::model
