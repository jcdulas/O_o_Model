#pragma once

#include <optional>
#include <string>

namespace oor::model
{

// creepOption: the creep model of the job. explicitCreepModel (0 Maxwell, 1 explicit viscoplastic by the user
// subroutine CRPLAW) and explicitCreepOption (0, or 1 reserved) are the explicit creep; implicitCreep (0 off, 1 on) and
// implicitCreepTangent (0 elastic tangent, 1 secant tangent, 2 radial return) the implicit creep.
struct NonlinearMatOptionsCreep
{
    int explicitModel = 0;
    int explicitOption = 0;
    int implicitCreep = 0;
    int implicitTangent = 0;
};

// hemicubeOption: the view factor calculation method. viewFactorMethod is 0 for the finite difference, contour or
// Gaussian integration and 1 for the pixel based modified hemicube method; pixelCount (500) the number of pixels;
// viewFactorCutoff (0.0) the fraction of the maximum view factor under which view factors are ignored; implicitFraction
// (0.01) the fraction of the maximum view factors that is treated implicitly; explicitReflection (0 or 1) activates the
// explicit treatment of the reflection matrix; reflectionTolerance (absent when blank) is the tolerance of its
// iteration.
struct NonlinearMatOptionsHemicube
{
    static constexpr int DEFAULT_PIXEL_COUNT = 500;
    static constexpr double DEFAULT_IMPLICIT_FRACTION = 1.0e-2;

    int method = 0;
    int pixelCount = DEFAULT_PIXEL_COUNT;
    double viewFactorCutoff = 0.0;
    double implicitFraction = DEFAULT_IMPLICIT_FRACTION;
    int explicitReflection = 0;
    std::optional<double> reflectionTolerance;
};

// propertyMapOption: the automatic inclusion of the nonlinear property extensions. propertyMapping is -1 (no mapping)
// to 3; propertyBehaviour is the property behaviour (1D, 3D, PlaneStrain, PlaneStress or Axisymmetric; blank is the
// default of the element); layerDirection (1 to 3) the layer direction; outOfPlaneThickness (1.0) the out of plane
// thickness of 2D solids; printFlag (0 to 3) the print and punch flag of the generated properties.
struct NonlinearMatOptionsPropertyMap
{
    int mapping = 0;
    std::string behaviour;
    int layerDirection = 1;
    double outOfPlaneThickness = 1.0;
    int printFlag = 0;
};

// deactivationOption: the default rules and the diagnostics of element deactivation. deactivationRule (-1 to 2) is
// absent when blank (the default depends on the analysis, -1 for a single physics and 0 for a coupled one);
// deactivationOutput (0 to 3) is the diagnostic output.
struct NonlinearMatOptionsDeactivation
{
    std::optional<int> rule;
    int output = 0;
};

// enthalpyOption: the scheme of the capacitance matrix (capacitanceScheme, 0 to 3) and of the enthalpy vector
// (enthalpyScheme, 0 to 2) of elements with nonlinear property extensions in transient heat transfer.
struct NonlinearMatOptionsEnthalpy
{
    int capacitanceScheme = 0;
    int enthalpyScheme = 0;
};

// interlaminarOption: the composite options. interlaminarFrame selects the coordinate system of the interlaminar stress
// output (blank, BottomSurface or Top), axisProjection (Off, the default, or On) the projection of the X axis of
// MatFrameDefault onto the layer plane, and strainOutput (0 or 1) the strain output.
struct NonlinearMatOptionsInterlaminar
{
    std::string frame;
    std::string axisProjection = "Off";
    int strainOutput = 0;
};

// One NonlinearMatOptions card: the nonlinear material, composite and control options of SOL 400.
//
// Record: NonlinearMatOptions;<keyed sections>
//   Creep;explicitCreepModel;explicitCreepOption;implicitCreep;implicitCreepTangent
//   AssumedStrainOption;assumedStrain
//   TransverseShear;transverseShear
//   LargeStrain;largeStrain
//   Hemicube;viewFactorMethod;pixelCount;viewFactorCutoff;implicitFraction;explicitReflection;reflectionTolerance
//   TemperatureDistribution;temperatureDistribution
//   GridMapping;gridMapping
//   PropertyMap;propertyMapping;propertyBehaviour;layerDirection;outOfPlaneThickness;printFlag
//   ConstraintRamp;spcRamp
//   Deactivation;deactivationRule;deactivationOutput
//   Enthalpy;capacitanceScheme;enthalpyScheme
//   MapTolerance;mapTolerance
//   Interlaminar;interlaminarFrame;axisProjection;strainOutput
// An option that has only a word keeps it in a string (blank when the field is); a missing option is absent. The card
// has no ID. It is written with the options in the order above.
struct NonlinearMatOptionsCard
{
    std::optional<NonlinearMatOptionsCreep> creep;
    std::optional<std::string> assumedStrain;
    std::optional<std::string> transverseShear;
    std::optional<int> largeStrain;
    std::optional<NonlinearMatOptionsHemicube> hemicube;
    std::optional<std::string> temperatureDistribution;
    std::optional<std::string> gridMapping;
    std::optional<NonlinearMatOptionsPropertyMap> propertyMap;
    std::optional<int> spcRamp;
    std::optional<NonlinearMatOptionsDeactivation> deactivation;
    std::optional<NonlinearMatOptionsEnthalpy> enthalpy;
    std::optional<double> mapTolerance;
    std::optional<NonlinearMatOptionsInterlaminar> interlaminar;
};

} // namespace oor::model
