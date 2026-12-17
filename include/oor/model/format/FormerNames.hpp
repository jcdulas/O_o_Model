#pragma once

#include <string>
#include <string_view>

namespace oor::model
{

// The names that card types had before version 0.7.0. They are still read wherever a card type is named (a record of a
// model file, a word of a field, a call of the interfaces, the containers of a result archive), and never written.
// They go away in version 0.8.0.

// True for a name a card type no longer has.
[[nodiscard]] bool isFormerCardName(std::string_view name) noexcept;

// The name a card type has now, for one it had before; `name` itself for any other text. The result of a former name
// lives as long as the program.
[[nodiscard]] std::string_view currentCardName(std::string_view name) noexcept;

// The same for an element type of the results, which may say more than its card: SpringDofPropertyNonlinear.
[[nodiscard]] std::string currentResultName(std::string name);

// What a warning says of a former name.
[[nodiscard]] std::string formerNameMessage(std::string_view former);

} // namespace oor::model
