/* ray_intersection.cpp - RayIntersection */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x0100E9B4  (file offset 0x0E9B4)  swvRayIntersection_New ====================================== */
/* GUESS: name. A new RayIntersection (swv_types.h, RayIntersection; 0x4c bytes, swv_New_2, r1 0, which it
   does not read; SWVT_RAYINTERSECTION), its constructors inlined: the root table 0x0100203C and 0x01001E5C
   at +4, +8 cleared; then the Object3D's 0x01002248 and its +8; then the RayIntersection's 0x01002324 and
   its +8; its fields cleared, +0x30 and +0x48 1.0 (the two pairs at +0x18 / +0x20 in a loop). Returns the
   object (NULL when the allocation fails; Ghidra had made it void). Nothing calls it directly (GUESS: the
   class factory's). The same code as swvPick_NewRecord. Evidence: 0x0100e9b4 - 0x0100ea6c (as 0x01009a04 -
   0x01009abc). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
RayIntersection *RayIntersection::create()
{
  RayIntersection *record = new RayIntersection;

  return (RayIntersection *)record;
}

/* ==== 0x01010384  (file offset 0x10384)  swvRayIntersection_GetRayValue ============================== */
/* JSR-184 1.1, RayIntersection.getRay, native: a ray array of fewer than 6 floats throws -1301
   (IllegalArgumentException, as the spec's ray.length < 6); otherwise the pick ray's origin (+0x34,
   +0x38, +0x3c) and direction (+0x40, +0x44, +0x48), float bits, are copied into it in that order.
   Called by swvRayIntersection_GetRay (slot 11), which has already thrown for a NULL ray. Evidence:
   0x01010384 - 0x010103cc (`cmp r1, #6` / `ldrlt r0, [pc, #0x38]` / `bllt swv_Throw`, six `ldr r0, [r4,
   #0x34..0x48]` / `str r0, [r5, #0..0x14]`). */
void RayIntersection::getRay(int32 length, float *out) const
{
  if (length < 6)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  out[0] = rayOrigin.x;
  out[1] = rayOrigin.y;
  out[2] = rayOrigin.z;
  out[3] = rayDirection.x;
  out[4] = rayDirection.y;
  out[5] = rayDirection.z;
}

/* ==== 0x0101F0B0  (file offset 0x1F0B0)  swvM3G_ReadRayIntersection ================================== */
/* A routine Ghidra has no function for, reached only through slot +0x4 of the RayIntersection's
   first engine vtable, 0x01002324 (every class's first table: +0 its destructor, +4 its M3G record reader,
   called with the object and the stream; then its second table, the object's +4); written from its
   disassembly (0x0101f0b0 - 0x0101f0b0). GUESS: name. The RayIntersection's M3G record reader, which
   reads nothing: the M3G file format has no RayIntersection record (section 12, ObjectType Values: 0 - 22
   and 255), and its base's table (0x01002248) has the pure virtual trap there (0x01000128:
   raise_signal_and_exit with 12, GUESS SIGPVFN). Neither intersection nor stream is read. The class:
   swv_types.h, RayIntersection. Evidence: `bx lr`. */
void RayIntersection::read(uint8 *stream)
{
}

/* ==== 0x01021B7C  (file offset 0x21B7C)  swvRayIntersection_SetIntersected =========================== */
/* GUESS: name. Sets a RayIntersection's intersected Node (+0xc; JSR-184 1.1,
   RayIntersection.getIntersected), NULL for none, through swv_AssignReference on the interface parts (+4,
   the result - 4), as the engine's other reference setters do. Callers: the pick routines (with NULL to
   clear the record, swvPick_Record, before and after a pick; with the node hit) and
   swvRayIntersection_Assign (the record copied into the caller's RayIntersection). Returns nothing: the
   binary's r0 is a leftover (the stored value). Evidence: 0x01021b7c - 0x01021ba8 (`ldr r0, [r0, #0xc]`,
   `cmp r1, #0` / `addne r1, r1, #4`, `cmp r0, #0` / `addne r0, r0, #4`, `bl 0x01004848`, `subne r0, r0,
   #4` / `str r0, [r4, #0xc]`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void RayIntersection::setIntersected(Node *node)
{
  Node *old = intersected;
  Node *kept;

  kept = static_cast<Node *>(swv::assignReference(old, node));
  intersected = kept;
}

/* ==== 0x01022A94  (file offset 0x22A94)  swvRayIntersection_SetRay =================================== */
/* GUESS: name. Stores the pick ray in the RayIntersection native intersection (JSR-184 1.1,
   RayIntersection.getRay: ox, oy, oz, dx, dy, dz): the origin at +0x34 and the direction at +0x40
   (swv_Vec3Copy; floats as uint32 bits). The direction is copied to the stack first, so it may alias the
   intersection. Called by swvGroup_PickRayValue and swvGroup_PickCameraValue on the engine's pick record.
   No result: void. Evidence: 0x01022a94 - 0x01022ac8 (`ldr r0, [r2]` / `str r0, [sp]`, `[r2, #4]`, `[r2,
   #8]`, `add r0, r4, #0x34` / `bl 0x010279d0` (r1 the origin), `mov r1, sp` / `add r0, r4, #0x40` / `bl
   0x010279d0`). Verified against the binary under emulation (unicorn, callees stubbed): 3,500 cases
   with the others of its round, the same. */
void RayIntersection::setRay(const Vec3 *origin, const float *direction)
{
  float copy[3];

  copy[0] = direction[0];
  copy[1] = direction[1];
  copy[2] = direction[2];
  swv::vec3Copy(&rayOrigin, origin);
  swv::vec3Copy(&rayDirection, (const Vec3 *)copy);
}

/* ==== 0x01026188  (file offset 0x26188)  swvRayIntersection_GetType ================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002340 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the RayIntersection's second engine vtable 0x0100232C (the object's +4;
   its first, 0x01002324: the destructor 0x0102AA48 swvRayIntersection_Destroy, slot +0x4
   swvM3G_ReadRayIntersection; the tables stored by swvPick_NewRecord and swvRayIntersection_New); written
   from its disassembly (0x01026188 - 0x0102618c). GUESS: name. The RayIntersection's getType: returns 26
   (SWVT_RAYINTERSECTION, SwerveObjectType; one of Swerve's own types). object is not read.
   Evidence: `mov r0, #0x1a` / `bx lr`. */
int32 RayIntersection::getType() const
{
  return SWVT_RAYINTERSECTION;
}

/* ==== 0x01027A54  (file offset 0x27A54)  swvRayIntersection_Assign =================================== */
/* GUESS: name. Copies the RayIntersection source (swv_types.h, RayIntersection) into intersection: the
   intersected node by reference (swvRayIntersection_SetIntersected), the submesh index (+0x10), the
   distance (+0x14), the normal (+0x28), the ray's origin (+0x34) and direction (+0x40) (swv_Vec3Copy
   each), and the two units' texture S and T (+0x18 / +0x20, a loop of two). Returns intersection. Its
   callers are swvGroup_PickRayValue and swvGroup_PickCameraValue (the caller's ri filled from the engine's
   pick record on a hit). Evidence: 0x01027a54 - 0x01027ac8 (`ldr r1, [r1, #0xc]` / `bl 0x01021b7c`, `ldr
   r0, [r5, #0x10]` / `str r0, [r4, #0x10]`, the three `bl 0x010279d0` at +0x28, +0x34, +0x40, the loop
   `ldr r3, [r2, #0x18]` / `ldr r2, [r2, #0x20]` / `cmp r0, #2`, `mov r0, r4`). Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
RayIntersection *RayIntersection::assign(const uint8 *source)
{
  int32 i;

  setIntersected((Node *)(*(uint8 * const *)(source + 0xc)));
  submeshIndex = *(const int32 *)(source + 0x10);
  distance = *(const float *)(source + 0x14);
  swv::vec3Copy(&normal, (const Vec3 *)(source + 0x28));
  swv::vec3Copy(&rayOrigin, (const Vec3 *)(source + 0x34));
  swv::vec3Copy(&rayDirection, (const Vec3 *)(source + 0x40));
  for (i = 0; i < 2; i++) {
    ((uint32 *)(textureS))[i] = ((const uint32 *)(source + 0x18))[i];
    ((uint32 *)(textureT))[i] = ((const uint32 *)(source + 0x20))[i];
  }
  return this;
}

/* ==== 0x0102AA48  (file offset 0x2AA48)  swvRayIntersection_Destroy ================================== */
/* A routine Ghidra has no function for, reached only through slot +0x0 of the RayIntersection's
   first engine vtable, 0x01002324 (and the thunk at 0x01002338, slot +0x0 of its second, 0x0100232C);
   written from its disassembly (0x0102aa48 - 0x0102aa9c). GUESS: name. The RayIntersection's destructor:
   its two tables (0x01002324, and 8 bytes on at +4), the intersected node (+0xc) released when set
   (swv_NativeRelease on its +4 part), the base tables 0x0100203C / 0x01001E5C stored together; when
   deleting is set the object is freed (helper_free's second entry, 0x0102990c; a tail jump). Evidence:
   `ldr r0, [pc, #0x44]` / `add r0, pc, r0` / `str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`,
   `ldr r0, [r4, #0xc]` / `cmp r0, #0` / `addne r0, r0, #4` / `blne 0x01019f28`, `stm r4, {r0, r1}`, `cmp
   r5, #0` / `bne 0x0102990c`. */
RayIntersection::~RayIntersection()
{
  if (intersected != NULL)
    swv_NativeRelease(static_cast<RootInterface *>(intersected));
}

/* ==== 0x01038340  (file offset 0x38340)  swvRayIntersection_GetDistance ============================== */
/* JSR-184 1.1, RayIntersection.getDistance: ISwerveObject slot 3 (+0xc) of RayIntersection (kh_types.h
   SwerveRayIntersectionVtbl.GetDistance): *pDistance = the native object's (po->pNative, less 4 when not
   NULL) +0x14, the distance from the ray's origin in lengths of its direction (swvGroup_PickRayValue
   and swvGroup_PickCameraValue start it at FLT_MAX); no error frame, the spec lists no exception. No
   result: r0 is left holding the distance (the game's camera_avoid_walls reads only *pDistance).
   Evidence: 0x01038340 - 0x01038354 (`subne r0, r0, #0x4`, `ldr r0, [r0, #0x14]` / `str r0, [r1,
   #0x0]` / `bx lr`). */
void api::RayIntersection_GetDistance(ISwerveObject *po, uint32 *pDistance)
{
  const RayIntersection *ray = static_cast<RayIntersection *>((RootInterface *)po->pNative);
  *pDistance = Math::floatBits(ray->distance);
}

/* ==== 0x01038358  (file offset 0x38358)  swvRayIntersection_GetIntersected =========================== */
/* JSR-184 1.1, RayIntersection.getIntersected: ISwerveObject slot 4 (+0x10) of RayIntersection
   (kh_types.h SwerveRayIntersectionVtbl.GetIntersected): in an error frame, the native object's
   (po->pNative, less 4 when not NULL) intersected node (+0x0c; its +4 part, NULL kept) wrapped as a
   BREW object in *ppo (swv_WrapObject). Returns its result, or on an error the error's result code
   (swv_ErrorToResult). Evidence: 0x01038358 - 0x010383c0 (`subne r0, r0, #4`, `ldr r0, [r0, #0xc]` /
   `addne r0, r0, #4`, `bl swv_WrapObject` with r1 ppo). */
int32 api::RayIntersection_GetIntersected(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result;
  int32 error;
  const RayIntersection *ray;
  Node *node;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    ray = static_cast<RayIntersection *>((RootInterface *)po->pNative);
    node = ray->intersected;
    result = swv_WrapObject(node, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010383C4  (file offset 0x383C4)  swvRayIntersection_GetNormalX =============================== */
/* JSR-184 1.1, RayIntersection.getNormalX: ISwerveObject slot 6 (+0x18) of RayIntersection (kh_types.h
   SwerveRayIntersectionVtbl.GetNormalX): *pX = the native object's (po->pNative, less 4 when not NULL)
   surface normal's X (+0x28, float bits). No error frame, the spec lists no exception. Evidence:
   0x010383c4 - 0x010383d8 (`subne r0, r0, #4`, `ldr r0, [r0, #0x28]` / `str r0, [r1]` / `bx lr`). */
void api::RayIntersection_GetNormalX(ISwerveObject *po, uint32 *pX)
{
  const RayIntersection *ray = static_cast<RayIntersection *>((RootInterface *)po->pNative);
  *pX = Math::floatBits(ray->normal.x);
}

/* ==== 0x010383DC  (file offset 0x383DC)  swvRayIntersection_GetNormalY =============================== */
/* JSR-184 1.1, RayIntersection.getNormalY: ISwerveObject slot 7 (+0x1c) of RayIntersection (kh_types.h
   SwerveRayIntersectionVtbl.GetNormalY): *pY = the native object's (po->pNative, less 4 when not NULL)
   surface normal's Y (+0x2c, float bits). No error frame, the spec lists no exception. Evidence:
   0x010383dc - 0x010383f0 (`subne r0, r0, #4`, `ldr r0, [r0, #0x2c]` / `str r0, [r1]` / `bx lr`). */
void api::RayIntersection_GetNormalY(ISwerveObject *po, uint32 *pY)
{
  const RayIntersection *ray = static_cast<RayIntersection *>((RootInterface *)po->pNative);
  *pY = Math::floatBits(ray->normal.y);
}

/* ==== 0x010383F4  (file offset 0x383F4)  swvRayIntersection_GetNormalZ =============================== */
/* JSR-184 1.1, RayIntersection.getNormalZ: ISwerveObject slot 8 (+0x20) of RayIntersection (kh_types.h
   SwerveRayIntersectionVtbl.GetNormalZ): *pZ = the native object's (po->pNative, less 4 when not NULL)
   surface normal's Z (1.0 from the constructor, the spec's default normal (0 0 1)) (+0x30, float bits).
   No error frame, the spec lists no exception. Evidence: 0x010383f4 - 0x01038408 (`subne r0, r0, #4`,
   `ldr r0, [r0, #0x30]` / `str r0, [r1]` / `bx lr`). */
void api::RayIntersection_GetNormalZ(ISwerveObject *po, uint32 *pZ)
{
  const RayIntersection *ray = static_cast<RayIntersection *>((RootInterface *)po->pNative);
  *pZ = Math::floatBits(ray->normal.z);
}

/* ==== 0x0103840C  (file offset 0x3840C)  swvRayIntersection_GetRay =================================== */
/* JSR-184 1.1, RayIntersection.getRay: ISwerveObject slot 11 (+0x2c) of RayIntersection (kh_types.h
   SwerveRayIntersectionVtbl.GetRay): in an error frame, a NULL ray throws -1302 (NullPointerException,
   as the spec), then swvRayIntersection_GetRayValue(the native object's (po->pNative, less 4 when not
   NUL), length, ray) checks the length and copies the origin and direction. Returns 0, or on an error
   its result code (swv_ErrorToResult). Evidence: 0x0103840c - 0x01038480 (`subne r6, r0, #4`, `cmp r4,
   #0` / `ldreq r0, [pc, #0x2c]` / `bleq swv_Throw`, `bl 0x01010384` with r1 length, r2 ray). */
int32 api::RayIntersection_GetRay(ISwerveObject *po, int32 length, float *ray)
{
  int32 result = 0;
  int32 error;
  const RayIntersection *native;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    native = static_cast<RayIntersection *>((RootInterface *)po->pNative);
    if (ray == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    native->getRay(length, ray);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038488  (file offset 0x38488)  swvRayIntersection_GetSubmeshIndex ========================== */
/* JSR-184 1.1, RayIntersection.getSubmeshIndex: ISwerveObject slot 5 (+0x14) of RayIntersection
   (kh_types.h SwerveRayIntersectionVtbl.GetSubmeshIndex): *pIndex = the native object's (po->pNative,
   less 4 when not NULL) intersected submesh index (+0x10). No error frame, the spec lists no exception,
   and it is always 0 for a Sprite3D. Evidence: 0x01038488 - 0x0103849c (`subne r0, r0, #4`, `ldr r0,
   [r0, #0x10]` / `str r0, [r1]` / `bx lr`). */
void api::RayIntersection_GetSubmeshIndex(ISwerveObject *po, int32 *pIndex)
{
  const RayIntersection *ray = static_cast<RayIntersection *>((RootInterface *)po->pNative);
  *pIndex = ray->submeshIndex;
}

/* ==== 0x010384A0  (file offset 0x384A0)  swvRayIntersection_GetTextureS ============================== */
/* JSR-184 1.1, RayIntersection.getTextureS: ISwerveObject slot 9 (+0x24) of RayIntersection (kh_types.h
   SwerveRayIntersectionVtbl.GetTextureS): in an error frame, an index not below 2 (unsigned, so
   negatives too) throws -1101 (IndexOutOfBoundsException, as the spec: this engine has 2 texturing
   units); otherwise *pCoord = the native object's (po->pNative, less 4 when not NULL) S texture
   coordinate of that unit (+0x18 + index * 4, float bits). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x010384a0 - 0x01038510 (`cmp r4, #2` / `ldrhs r0, [pc, #0x28]` /
   `blhs swv_Throw`, `add r0, r6, r4, lsl #2` / `ldr r0, [r0, #0x18]` / `str r0, [r7]`). */
int32 api::RayIntersection_GetTextureS(ISwerveObject *po, uint32 index, uint32 *pCoord)
{
  int32 result = 0;
  int32 error;
  const RayIntersection *ray;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    ray = static_cast<RayIntersection *>((RootInterface *)po->pNative);
    if (index > 1)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    *pCoord = Math::floatBits(ray->textureS[index]);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01038518  (file offset 0x38518)  swvRayIntersection_GetTextureT ============================== */
/* JSR-184 1.1, RayIntersection.getTextureT: ISwerveObject slot 10 (+0x28) of RayIntersection
   (kh_types.h SwerveRayIntersectionVtbl.GetTextureT): in an error frame, an index not below 2
   (unsigned, so negatives too) throws -1101 (IndexOutOfBoundsException, as the spec: this engine has 2
   texturing units); otherwise *pCoord = the native object's (po->pNative, less 4 when not NULL) T
   texture coordinate of that unit (+0x20 + index * 4, float bits). Returns 0, or on an error its result
   code (swv_ErrorToResult). Evidence: 0x01038518 - 0x01038588 (`cmp r4, #2` / `ldrhs r0, [pc, #0x28]` /
   `blhs swv_Throw`, `add r0, r6, r4, lsl #2` / `ldr r0, [r0, #0x20]` / `str r0, [r7]`). */
int32 api::RayIntersection_GetTextureT(ISwerveObject *po, uint32 index, uint32 *pCoord)
{
  int32 result = 0;
  int32 error;
  const RayIntersection *ray;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    ray = static_cast<RayIntersection *>((RootInterface *)po->pNative);
    if (index > 1)
      swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
    *pCoord = Math::floatBits(ray->textureT[index]);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01009A04  (file offset 0x09A04)  swvRayIntersection_Construct =========================================== */
/* The constructor of RayIntersection: inlined by the compiler into swvPick_NewRecord (0x01009A04), the 0x4c bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
RayIntersection::RayIntersection()
{
  int32 i;
  refCount = 0;
  intersected = 0;
  submeshIndex = 0;
  distance = 0;
  normal.x = 0;
  normal.y = 0;
  normal.z = 0;
  rayOrigin.x = 0;
  rayOrigin.y = 0;
  normal.z = 1.0f;
  rayDirection.x = 0;
  rayDirection.y = 0;
  rayDirection.z = 1.0f;
  rayOrigin.z = 0;
  for (i = 0; i < 2; i++) {
    textureT[i] = 0;
    textureS[i] = 0;
  }
}


}   /* namespace swv */
