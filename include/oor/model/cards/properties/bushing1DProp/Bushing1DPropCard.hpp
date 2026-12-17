#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// How a nonlinear relationship of a Bushing1DProp is given: by TableDynamic entries (Table, the default) or by
// DesignEquation equations.
enum class Bushing1DPropDefinition : std::uint8_t
{
    Table,
    Equation
};

// The ShockAbsorber continuation of a Bushing1DProp: F(u, v) = CV S(u) sign(v) |v|^EXPV, a shock absorber.
//
// Record: Bushing1DProp;id;stiffness;damping;mass;stressFactor;strainFactor;<keyed sections>
//   ShockAbsorber;kind;dampingTension;dampingCompression;velocityExponentTension;velocityExponentCompression;
//     scaleTableId;scaleTensionEquationId;scaleCompressionEquationId;scaleTensionDerivativeEquationId;
//     scaleCompressionDerivativeEquationId
//   Spring;kind;tensionCurveId;compressionCurveId;tensionDisplacementDerivativeId;compressionDisplacementDerivativeId
//   Damper;kind;tensionCurveId;compressionCurveId;tensionVelocityDerivativeId;compressionVelocityDerivativeId
//   General;kind;tensionCurveId;compressionCurveId;tensionDisplacementDerivativeId;
//     compressionDisplacementDerivativeId;tensionVelocityDerivativeId;compressionVelocityDerivativeId
//
// dampingCompression, velocityExponentTension and velocityExponentCompression have defaults that depend on other fields
// (dampingTension, 1.0 and velocityExponentTension): stored resolved. With kind = Table the scale factor S is the
// TableDynamic scaleTableId; with kind = Equation it is the DesignEquation scaleTensionEquationId (tension) and
// scaleCompressionEquationId (compression, scaleTensionEquationId when blank), and scaleTensionDerivativeEquationId and
// scaleCompressionDerivativeEquationId (scaleTensionDerivativeEquationId when blank) are the equations of its
// derivative.
struct Bushing1DPropShock
{
    bool present = false;
    Bushing1DPropDefinition type = Bushing1DPropDefinition::Table;
    double dampingTension = 0.0;
    double dampingCompression = 0.0;
    double velocityExponentTension = 1.0;
    double velocityExponentCompression = 1.0;
    base::EntityId scaleTableId = 0;
    base::EntityId scaleTensionEquationId = 0;
    base::EntityId scaleCompressionEquationId = 0;
    base::EntityId scaleTensionDerivativeEquationId = 0;
    base::EntityId scaleCompressionDerivativeEquationId = 0;
};

// The Spring (force against displacement) or Damper (force against velocity) continuation of a Bushing1DProp.
//
//
// With kind = Table tensionCurveId is the TableDynamic of tension and compression; with kind = Equation tensionCurveId
// and compressionCurveId are the DesignEquation equations of tension and compression and IDTD and IDCD those of the
// derivative (tensionDisplacementDerivativeId/IDCDU of a spring, tensionVelocityDerivativeId/IDCDV of a damper).
// compressionCurveId defaults to tensionCurveId and IDCD to IDTD: stored resolved.
struct Bushing1DPropCurve
{
    bool present = false;
    Bushing1DPropDefinition type = Bushing1DPropDefinition::Table;
    base::EntityId tensionCurveId = 0;
    base::EntityId compressionCurveId = 0;
    base::EntityId tensionDerivativeId = 0;
    base::EntityId compressionDerivativeId = 0;
};

// The General continuation of a Bushing1DProp: a general force against displacement and velocity, given by equations
// only.
//
//
// compressionCurveId, compressionDisplacementDerivativeId and compressionVelocityDerivativeId default to
// tensionCurveId, tensionDisplacementDerivativeId and tensionVelocityDerivativeId: stored resolved. kind is blank or
// Equation, always an equation.
struct Bushing1DPropGeneral
{
    bool present = false;
    base::EntityId tensionCurveId = 0;
    base::EntityId compressionCurveId = 0;
    base::EntityId tensionDisplacementDerivativeId = 0;
    base::EntityId compressionDisplacementDerivativeId = 0;
    base::EntityId tensionVelocityDerivativeId = 0;
    base::EntityId compressionVelocityDerivativeId = 0;
};

// One Bushing1DProp card: the property of a rod type spring-and-damper (Bushing1D).
//
// and the optional continuations ShockAbsorber, Spring, Damper and General, each starting a line, in any order, each at
// most once. The card is written with them in that order.
struct Bushing1DPropCard
{
    base::EntityId id = 0;
    double stiffness = 0.0;    // stiffness
    double damping = 0.0;      // viscous damping
    double mass = 0.0;         // mass of the element
    double stressFactor = 0.0; // stress recovery coefficient
    double strainFactor = 0.0; // strain recovery coefficient
    Bushing1DPropShock shock;
    Bushing1DPropCurve spring;
    Bushing1DPropCurve damper;
    Bushing1DPropGeneral general;
};

} // namespace oor::model
