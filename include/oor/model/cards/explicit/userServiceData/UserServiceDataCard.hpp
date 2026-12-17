#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One UserServiceData card (SOL 700): integer, real and character data that is handed to the notify method of a user
// service at the start and the end of a load case and of an increment. No other entry of the format has this
// name.
//
// Record: UserServiceData;serviceId;<keyed sections>
//   IntegerBlock;<integers: integerData>
//   RealBlock;<reals: realData>
//   TextBlock;<words: textData>
// serviceId is the identifier that the ServiceConnection statement of the file management section gives the service
// (the service must implement the RuntimeInfo interface); it is a name of at most eight characters and the card has no
// numeric ID, so its table has IdSpace::None and Python finds a card by its serviceId. The blocks may come in any order
// and each at most once, with at least one value; the card is written with IntegerBlock, RealBlock and TextBlock in
// that order. A textData<i> is a word of at most eight characters and is never one of the three keywords. The words are
// kept in capitals. The layout is the one of UserMatService (SOL 400 material services) with the service name alone in
// front of the blocks, and is written here on its own.
struct UserServiceDataCard
{
    std::string serviceId;
    std::vector<std::int32_t> integers; // the IntegerBlock block
    std::vector<double> reals;          // the RealBlock block
    std::vector<std::string> words;     // the TextBlock block
};

} // namespace oor::model
