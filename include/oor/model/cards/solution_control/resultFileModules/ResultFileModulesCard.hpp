#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// A module and the UserFileName that names the HDF5 file of its output (moduleIds<i> and userNameIds<i>).
struct ResultFileModulesModule
{
    int moduleId = 0;              // the module number, 0 for the residual structure (the main Bulk Data)
    base::EntityId userNameId = 0; // the UserFileName of the file

    [[nodiscard]] bool operator==(const ResultFileModulesModule&) const noexcept = default;
};

// One ResultFileModules card: the list of the modules whose output goes to a dedicated or appended HDF5 file, and the
// file of each (a module [model;ModuleSection] keeps its own Bulk Data, a part of the deck).
//
// Record: ResultFileModules;id;configuration;<modules: moduleId;userNameId>
// The pairs are on the continuation lines, from their field 2, and fields 3 to 9 of the first line are empty.
// configuration is the UserFileName that names the assembly configuration (at most 64 characters long: a rule of the
// file name, not of this card), 0 or blank for none. Every module of the model, the residual structure included, has a
// pair, so at least one pair is needed, and a module has one pair: a repeated moduleIds is refused. The userNameIds<i>
// are not unique (two modules may write to one file), and need not exist as a module here (a module is text in this
// model), so the moduleIds<i> are plain numbers and the userNameIds<i> and configuration are UserDefinedName
// references.
//
// The ID is unique among the ResultFileModules cards (IdSpace::PerCardType, category Other: the Case Control
// ResultFileModules command names it).
struct ResultFileModulesCard
{
    base::EntityId id = 0;
    base::EntityId configuration = 0; // a UserFileName, 0 when blank
    std::vector<ResultFileModulesModule> modules;
};

} // namespace oor::model
