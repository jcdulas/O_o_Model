# Former names of cards

Version 0.7.0 gives 136 card types a new name. The new names follow four rules:

- an element and its property have the same root (`Beam3` and `Beam3Prop`, `Bushing` and `BushingProp`), and an element
  that refers to a property does not say so (`SpringDof`); one that holds its own values does (`SpringDofInline`);
- a number at the end of the name of an element is its number of grid points, the largest when it varies
  (`AxisymQuad9`);
- two cards that do the same thing in two ways are told apart by a word (`RectFrameByNodes` and `RectFrameByPoints`,
  `DesignPropRelationLinear` and `DesignPropRelationEquation`); `List` ends the form that gives one value or one set of
  components to a list of grid points or elements;
- no other card has a number at the end of its name, except `AeroTrim2` and the elements `UserDefined1` to
  `UserDefined9`.

## Models and programs that use the former names

Version 0.7.0 still reads the former names, and writes the new ones only. Version 0.8.0 will no longer read them.

| Where | What happens with a former name |
| --- | --- |
| A record of a `.oos` file, or a field whose value is a card type | Read as the new name, with the warning `card.former-name`, given once for each name |
| A card given from Python (`add_card`, `add_cards`) | Read as the new name, with a `FutureWarning` |
| `cardTable`, `cardRecordForms` and the other calls that take a card type | Read as the new name |
| A `.ooh5` archive written by an earlier version | Its cards and its result tables have the new names |
| The names the library gives: `cardCounts`, `cardTypes`, the columns and the results | The new names only: change the programs that look for the former ones |

A label, a title or another text of the user is never changed, even when it is the same as a former name.

To change a file, read it and write it again: the records keep their fields and their order. An earlier version of the
library cannot read a model that holds a card with a new name.

## The names

| Former name | Name since version 0.7.0 |
| --- | --- |
| `AcousticAbsorberBrickProp` | `AcousticAbsorberHexaProp` |
| `AeroBeamSpline2` | `AeroBeamSpline` |
| `AeroBeamSpline5` | `AeroBeamSplineBoxList` |
| `AeroBody2` | `AeroBody` |
| `AeroBodyProp2` | `AeroBodyProp` |
| `AeroFiniteBeamSpline7` | `AeroFiniteBeamSpline` |
| `AeroFiniteSurfaceSpline6` | `AeroFiniteSurfaceSpline` |
| `AeroLiftingPanel1` | `AeroLiftingPanel` |
| `AeroLiftingPanelProp1` | `AeroLiftingPanelProp` |
| `AeroMachBoxPanel3` | `AeroMachBoxPanel` |
| `AeroMachBoxProp3` | `AeroMachBoxProp` |
| `AeroMachFreqPairs2` | `AeroMachFreqPairs` |
| `AeroMachFreqTable1` | `AeroMachFreqTable` |
| `AeroPistonPanel5` | `AeroPistonPanel` |
| `AeroPistonProp5` | `AeroPistonProp` |
| `AeroPrismNodeSet2` | `AeroPrismNodeSet` |
| `AeroSplineEquation3` | `AeroSplineEquation` |
| `AeroStripPanel4` | `AeroStripPanel` |
| `AeroStripProp4` | `AeroStripProp` |
| `AeroSurfaceSpline1` | `AeroSurfaceSpline` |
| `AeroSurfaceSpline4` | `AeroSurfaceSplineBoxList` |
| `AnalysisDofSet1` | `AnalysisDofSetList` |
| `AxisymQuad` | `AxisymQuad9` |
| `AxisymShellProp` | `ShellAxisymProp` |
| `AxisymTria6` | `AxisymTria6InlineMat` |
| `BeamProp3` | `Beam3Prop` |
| `BushProp` | `BushingProp` |
| `BushProp1D` | `Bushing1DProp` |
| `BushProp2D` | `Bushing2DProp` |
| `BushProp2DFreq` | `Bushing2DPropFreq` |
| `BushPropFreq` | `BushingPropFreq` |
| `ConicalShellProp` | `ShellConicalProp` |
| `ContactBody1` | `ContactBodyWithParams` |
| `ContactTable1` | `ContactPairList` |
| `CrackTipProp2D` | `CrackTip2DProp` |
| `CrackTipProp3D` | `CrackTip3DProp` |
| `CylindricalFrame1` | `CylindricalFrameByNodes` |
| `CylindricalFrame2` | `CylindricalFrameByPoints` |
| `DamperDofProperty` | `DamperDof` |
| `DamperDofPropertyExplicit` | `DamperDofExplicit` |
| `DamperScalarProperty` | `DamperScalar` |
| `DesignElemRelation1` | `DesignElemRelationLinear` |
| `DesignElemRelation2` | `DesignElemRelationEquation` |
| `DesignLoadRelation1` | `DesignLoadRelationLinear` |
| `DesignMatRelation1` | `DesignMatRelationLinear` |
| `DesignMatRelation2` | `DesignMatRelationEquation` |
| `DesignPropRelation1` | `DesignPropRelationLinear` |
| `DesignPropRelation2` | `DesignPropRelationEquation` |
| `DesignResp1` | `DesignRespStructural` |
| `DesignResp2` | `DesignRespCombined` |
| `DesignResp3` | `DesignRespUserRoutine` |
| `FixedBoundaryDofSet1` | `FixedBoundaryDofSetList` |
| `FixedBoundaryDofs` | `ReductionFixedDofs` |
| `FixedBoundaryDofs1` | `ReductionFixedDofList` |
| `FreeBoundaryDofSet1` | `FreeBoundaryDofSetList` |
| `FreeBoundaryDofs` | `ReductionFreeDofs` |
| `FreeBoundaryDofs1` | `ReductionFreeDofList` |
| `FreqBetweenModes3` | `FreqBetweenModes` |
| `FreqLinearSteps1` | `FreqLinearSteps` |
| `FreqLogSteps2` | `FreqLogSteps` |
| `FreqModeFractions5` | `FreqModeFractions` |
| `FreqResponseLoad1` | `FreqResponseLoadRealImag` |
| `FreqResponseLoad2` | `FreqResponseLoadAmplitudePhase` |
| `FreqSpreadAroundModes4` | `FreqSpreadAroundModes` |
| `GeneralFrame3` | `GeneralFrame` |
| `GeneralizedDofSet1` | `GeneralizedDofSetList` |
| `HeatCapacityProp5` | `HeatCapacityProp` |
| `HeatFluxBoundaryLoad3` | `HeatFluxControlledLoad` |
| `HeatFluxNodalLoad2` | `HeatFluxNodalLoad` |
| `HeatFluxSurfaceLoad1` | `HeatFluxUniformLoad` |
| `HeatSurfaceProperty` | `HeatSurfacePointOrLine` |
| `IdListSet1` | `IdList` |
| `MassDofProperty` | `MassDof` |
| `MassScalarProperty` | `MassScalar` |
| `ModuleMirror1` | `ModuleMirrorByPoints` |
| `ModuleMirror2` | `ModuleMirrorByFrame` |
| `ModuleRotation1` | `ModuleRotationByPoints` |
| `ModuleRotation2` | `ModuleRotationByFrame` |
| `MonitorElemLoad2` | `MonitorElemLoad` |
| `MonitorIntegratedLoad1` | `MonitorIntegratedLoad` |
| `MonitorNodeForceSum3` | `MonitorNodeForceSum` |
| `MultiPointConstrValue` | `MultiPointConstrValueByLoad` |
| `NonStructMass1` | `NonStructMassList` |
| `NonStructMassLumped1` | `NonStructMassLumpedList` |
| `NonlinearBushForceTables` | `NonlinearBushingForceTables` |
| `NonlinearBushLoad3D` | `NonlinearBushingLoad3D` |
| `NonlinearNegativePowerLoad4` | `NonlinearNegativePowerLoad` |
| `NonlinearPositivePowerLoad3` | `NonlinearPositivePowerLoad` |
| `NonlinearProductLoad2` | `NonlinearProductLoad` |
| `NonlinearTableLoad1` | `NonlinearTableLoad` |
| `OmittedDofSet1` | `OmittedDofSetList` |
| `PlaneStrainQuad` | `PlaneStrainQuad9` |
| `PointForceLoad1` | `PointForceLoadAlongLine` |
| `PointForceLoad2` | `PointForceLoadNormal` |
| `PointMomentLoad1` | `PointMomentLoadAlongLine` |
| `PointMomentLoad2` | `PointMomentLoadNormal` |
| `PropertyListSet4` | `PropertyIdList` |
| `RadiationCavityList` | `RadiationCavityElems` |
| `RadiationCavitySet` | `RadiationCavitySelection` |
| `RectFrame1` | `RectFrameByNodes` |
| `RectFrame2` | `RectFrameByPoints` |
| `RectFrame3` | `RectFrameMoving` |
| `ResidualVectorDofs1` | `ResidualVectorDofList` |
| `RigidBar1` | `RigidBarFromA` |
| `RigidTriaPlate1` | `RigidTriaPlateFromA` |
| `SphericalFrame1` | `SphericalFrameByNodes` |
| `SphericalFrame2` | `SphericalFrameByPoints` |
| `SpringDofProperty` | `SpringDof` |
| `SpringDofPropertyExplicit` | `SpringDofExplicit` |
| `SpringScalarProperty` | `SpringScalar` |
| `SuperelementDesignResp2` | `SuperelementDesignRespCombined` |
| `SuperelementDesignResp3` | `SuperelementDesignRespUserRoutine` |
| `SuperelementFixedDofSet1` | `SuperelementFixedDofSetList` |
| `SuperelementFreeDofSet1` | `SuperelementFreeDofSetList` |
| `SuperelementGeneralizedDofSet1` | `SuperelementGeneralizedDofSetList` |
| `SuperelementUserDofSet1` | `SuperelementUserDofSetList` |
| `TableDynamic1` | `TableDynamic` |
| `TableDynamic2` | `TableDynamicShifted` |
| `TableDynamic3` | `TableDynamicScaled` |
| `TableDynamic4` | `TableDynamicPolynomial` |
| `TableDynamic5` | `TableDynamicTwoVariables` |
| `TableHeat1` | `TableHeat` |
| `TableMaterial1` | `TableMaterial` |
| `TableMaterial2` | `TableMaterialShifted` |
| `TableMaterial3` | `TableMaterialScaled` |
| `TableMaterial4` | `TableMaterialPolynomial` |
| `TableModalDamping1` | `TableModalDamping` |
| `TableMultiVariable0` | `TableOneVariable` |
| `TableMultiVariable1` | `TableMultiVariableOrdered` |
| `TableMultiVariable2` | `TableMultiVariableByPoint` |
| `TableRandomSpectrum1` | `TableRandomSpectrum` |
| `TableStress1` | `TableStress` |
| `TransientFormulaLoad2` | `TransientFormulaLoad` |
| `TransientTableLoad1` | `TransientTableLoad` |
| `TypedListSet3` | `TypedIdList` |
| `UserDofSet1` | `UserDofSetList` |
