#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// The values of the cohesiveModel field of a CohesiveMat: the law of the cohesive zone. A positive value is a model of
// the nonlinear solution (SOL 400), -1 is the user subroutine UCOHES (a UserMatService card must go with it) and -2 is
// the linear material that the linear solution sequences use.
inline constexpr int COHESIVE_MAT_MODEL_BILINEAR = 1;
inline constexpr int COHESIVE_MAT_MODEL_EXPONENTIAL = 2;
inline constexpr int COHESIVE_MAT_MODEL_LINEAR_EXPONENTIAL = 3;
inline constexpr int COHESIVE_MAT_MODEL_USER = -1;
inline constexpr int COHESIVE_MAT_MODEL_LINEAR = -2;

// One CohesiveMat card: the material of the interface cohesive zone elements that simulate the onset and the growth of
// a delamination. SOL 400 uses it with a fully nonlinear element, and the linear solution sequences when cohesiveModel
// is -2.
//
// Record: CohesiveMat;id;cohesiveModel;tableId;cohesiveEnergy;criticalOpening;maxOpening;shearNormalStressRatio;
//     exponent;viscousDissipation;referenceDisplacementRate;compressionStiffening;shearNormalEnergyRatio;
//     inPlaneStiffness;normalStiffness
// Fields 3, 5 to 8 and 18 are blank in the grid of the format, and the card refuses a value there.
//
// id is a material ID: the format says it must differ from the ID of every other material card (IsoMat, AnisoMat2D,
// AxisymOrthoMat, OrthoMat2D, MicromechanicsCompositeMat, GasketMat, HyperelasticMat, HyperelasticPolynomialMat,
// MATNLE, OrthoMat3DNonlinear, PoroElasticMat, ShapeMemoryMat, UserMat, MIXTURE, MATD*), so the card is a primary
// material in the shared material space (category Material, IdSpace::Material), although the format files it with the
// elements. cohesiveModel is 1 (bilinear), 2 (exponential), 3 (linear-exponential), -1 (user subroutine) or -2
// (linear), 1 when blank: the description reads an integer of -2 or more but names only these five values, and the card
// accepts those. tableId (0 when blank) is the number of the TableStress or TableStressTemperature that gives the
// cohesive energy against the temperature (a stress table). cohesiveEnergy (the cohesive energy), criticalOpening (the
// critical opening distance) and maxOpening (the maximum opening displacement, bilinear model) are not negative and
// have no default: a blank one is `std::nullopt`. shearNormalStressRatio, exponent and shearNormalEnergyRatio (1.0) are
// greater than zero, compressionStiffening (1.0), viscousDissipation (0.0), referenceDisplacementRate (0.0),
// inPlaneStiffness (0.0) and normalStiffness (0.0) are not negative.
//
// Which fields a model uses is not enforced: exponent serves the linear-exponential model, maxOpening the bilinear one,
// referenceDisplacementRate only a viscousDissipation that is not zero, inPlaneStiffness and normalStiffness the linear
// material only, and an exponent given with another model is not an error. An unused field is a value the solver
// ignores.
struct CohesiveMatCard
{
    base::EntityId id = 0;
    int cohesiveModel = COHESIVE_MAT_MODEL_BILINEAR;
    // a TableStress or TableStressTemperature of cohesive energy against temperature, 0 for none
    base::EntityId tableId = 0;
    std::optional<double> cohesiveEnergy;   // cohesive energy
    std::optional<double> criticalOpening;  // critical opening distance
    std::optional<double> maxOpening;       // maximum opening displacement
    double shearNormalStressRatio = 1.0;    // shear normal stress ratio, greater than zero
    double exponent = 1.0;                  // exponential decay factor, greater than zero
    double viscousDissipation = 0.0;        // factor of viscous energy dissipation
    double referenceDisplacementRate = 0.0; // reference rate of relative displacement, 0.0 computes it
    double compressionStiffening = 1.0;     // stiffening factor in compression
    double shearNormalEnergyRatio = 1.0;    // shear normal energy ratio, greater than zero
    double inPlaneStiffness = 0.0;          // stiffness in the plane of the element (linear solutions)
    double normalStiffness = 0.0;           // stiffness normal to the plane of the element (linear solutions)
};

} // namespace oor::model
