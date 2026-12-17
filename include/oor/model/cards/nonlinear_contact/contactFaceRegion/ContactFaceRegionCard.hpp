#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One entry of the Face form of a ContactFaceRegion: an element (or a TypedIdList of elements) and the face of it
// that is in contact.
struct ContactFaceRegionFace
{
    base::EntityId id = 0; // faceElemId<i>: an element ID, or a TypedIdList ID with idtype Set
    std::string face; // faceId<i>: S1..S6, E1..E4, Top, Bottom, Both, EndA or EndB; blank for both sides of a shell or
                      // the whole beam
    std::string idType = "Elements"; // idType<i>: Elements or Set

    [[nodiscard]] bool operator==(const ContactFaceRegionFace&) const = default;
};

// One entry of the Node form: an element and the three corner grid points of the face of it that is in contact.
struct ContactFaceRegionGridFace
{
    base::EntityId elemId = 0; // elemId<i>
    std::array<base::EntityId, 3>
        grids{}; // Gi1 to Gi3: the corners of the face; all 0 for both sides of a shell or the whole beam

    [[nodiscard]] bool operator==(const ContactFaceRegionGridFace&) const = default;
};

// One ContactFaceRegion card: a contact region made of element faces (SOLs 101, 103 to 112, 200 and 400), named by
// ContactPair. Its form selects one of three layouts:
//   Face (the default): the faces, each an element, a face number and a kind of ID
//   Node: the faces, each an element and three corner points
//   Rigid: surfaceId and rigidMotionId
struct ContactFaceRegionCard
{
    // id: unique among ContactFaceRegion, ContactBodyWithParams and ContactNodeRegion
    base::EntityId id = 0;
    base::EntityId bodyParamsId = 0;                  // the ContactBodyParams of the body parameters; 0 when blank
    std::string dimension = "ThreeDimensional";       // 2D or 3D
    std::string form = "Face";                        // Face, Node or Rigid
    std::string includeThickness = "Yes";             // Yes or No: include the thickness offset of the shells
    std::int32_t edgeContact = 1;                     // 1 beam and bar edges, 10 free and hard shell edges, 11 both
    std::vector<ContactFaceRegionFace> faces;         // Face form
    std::vector<ContactFaceRegionGridFace> gridFaces; // Node form
    // Rigid form: a ContactRigidSurfaceList, ContactPatchSurface, ContactBezierSurface, ContactNurbsCurve or
    // ContactNurbsSurface
    base::EntityId surfaceId = 0;
    base::EntityId rigidMotionId = 0; // Rigid form: the ContactRigidMotion of the motion; 0 when blank
};

} // namespace oor::model
