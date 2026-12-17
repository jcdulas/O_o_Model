#pragma once

#include "oor/analysis/superelements/SuperelementCatalogue.hpp"

#include <optional>
#include <string>

namespace oor::analysis
{

// The file an external superelement's matrices are read from (the `assigned_file` column of `parts_table`): for the
// SuperelementBulkOptions partType of the external binary results, of the external matrix file and ExternalReducedModel
// the file of the File Management FileAssignment statement whose UNIT is the SuperelementBulkOptions unitNumber
// (FileAssignment INPUTT4='se.mat' UNIT=31 for unitNumber 31), as the statement writes it. External reads a database
// that DatabaseLocate or the FileAssignment of a DBset names, and ExternalPunchFile the DirectMatrixNodal entries of
// its own part: neither has a unit, so neither has a file here.
class ExternalSuperelementFiles
{
public:
    // The file, or nullopt (not an external superelement of a unit, or no FileAssignment of that unit).
    [[nodiscard]] static std::optional<std::string> assignedFile(const model::Model& model,
                                                                 const SuperelementEntry& entry);
};

} // namespace oor::analysis
