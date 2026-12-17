#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/DesignGroups.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

// One DesignRespCombined card: a response computed from design variables, constants and other responses, by a
// DesignEquation equation or by one of the functions of the format.
//
// Record: DesignRespCombined;id;entryLabel;equationId;function;regionId;methodName;constant1;constant2;constant3;
//     <keyed sections>
//   DesignVar;<designVariables: designVarId>
//   DesignConstants;<constants: constantLabel>
//   DesignRespStructural;<responses: responseId>
//   DesignNodes;<nodeComponents: nodeId;nodeComponent>
//   DesignPropRelationLinear;<propRelations: propRelationId>
//   DesignElemRelationLinear;<elemRelations: elemRelationId>
//   DesignMatRelationLinear;<matRelations: matRelationId>
//   DesignPropRelationEquation;<propRelations2: propRelation2Id>
//   DesignElemRelationEquation;<elemRelations2: elemRelation2Id>
//   DesignMatRelationEquation;<matRelations2: matRelation2Id>
//   DesignRespCombined;<combinedResponses: combinedResponseId>
//   DesignLoadRelationLinear;<loadRelations: loadRelationId>
// The third field is the number of a DesignEquation, or the name of a function applied to every argument: Sum,
// SafetyFactorMax, Average, SumOfSquares, RootSumSquare, Maximum, Minimum, BetaFunction or MatchedResponses. methodName
// and constant1 to constant3 belong to BetaFunction and MatchedResponses: methodName is Minimum or Maximum with
// BetaFunction and LeastSquares or BetaFunction with MatchedResponses, and blank means Minimum with BetaFunction and
// LeastSquares with MatchedResponses, so it stays blank here and means nothing for an equation; the constants default
// to 1.0, 0.005 and 10.0 (the defaults of constant1 and constant2 have changed over the life of the format; these are
// the current ones). The responses of DesignRespStructural, DesignRespCombined and DesignRespUserRoutine share one
// number space.
//
// Two functions are envelopes of every argument, for the constraints of an optimisation (they are not of the format ):
// - KreisselmeierSteinhauser: m + (constant2/C1)·ln Σ exp(constant1·(a_i − m)/C2), m the largest argument: a smooth
//   maximum never below the largest argument. constant1 is its parameter (50 when blank), constant2 the value its
//   arguments are measured in (1 when blank; an allowable for stresses); methodName Minimum gives its smooth minimum,
//   never above the smallest argument (Kreisselmeier and Steinhauser, IFAC Symposium on Computer Aided Design of
//   Control Systems, 1979).
// - PNorm: (Σ |a_i|^constant1)^(1/C1), constant1 its exponent (6 when blank, at least 2).
struct DesignRespCombinedCard
{
    static constexpr double DEFAULT_CONSTANT1 = 1.0;
    static constexpr double DEFAULT_CONSTANT2 = 0.005;
    static constexpr double DEFAULT_CONSTANT3 = 10.0;
    static constexpr std::string_view KS_FUNCTION = "KreisselmeierSteinhauser";
    static constexpr std::string_view P_NORM_FUNCTION = "PNorm";
    static constexpr double DEFAULT_KS_PARAMETER = 50.0;
    static constexpr double DEFAULT_KS_SCALE = 1.0;
    static constexpr double DEFAULT_P_NORM_EXPONENT = 6.0;
    static constexpr double SMALLEST_P_NORM_EXPONENT = 2.0;

    // What a blank constant1 and a blank constant2 mean with a function: the settings of an envelope function, else the
    // defaults of the format.
    [[nodiscard]] static constexpr double defaultConstant1Of(std::string_view function) noexcept
    {
        if (function == KS_FUNCTION)
            return DEFAULT_KS_PARAMETER;
        return function == P_NORM_FUNCTION ? DEFAULT_P_NORM_EXPONENT : DEFAULT_CONSTANT1;
    }
    [[nodiscard]] static constexpr double defaultConstant2Of(std::string_view function) noexcept
    {
        return function == KS_FUNCTION ? DEFAULT_KS_SCALE : DEFAULT_CONSTANT2;
    }

    base::EntityId id = 0;
    std::string entryLabel;
    base::EntityId equationId = 0; // the DesignEquation, or 0 when a function is named
    std::string function;          // upper case; empty when an equation is named
    base::EntityId regionId = 0;   // 0: blank
    std::string methodName;        // upper case, empty when blank
    double constant1 = DEFAULT_CONSTANT1;
    double constant2 = DEFAULT_CONSTANT2;
    double constant3 = DEFAULT_CONSTANT3;
    std::vector<DesignGroup> groups; // in the order of DESIGN_RESP_COMBINED_GROUPS
};

} // namespace oor::model
