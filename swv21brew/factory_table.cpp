/* factory_table.cpp - FactoryTable */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x010082CC  (file offset 0x082CC)  swvFactoryTable_Init ======================================== */
/* A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only by swvFactoryTable_Create's tail jump. GUESS:
   name. Clears the type factory table's 29 "new" routines (+4 .. +0x74) and the type 0xff one (+0x78),
   then fills it (swvFactoryTable_RegisterAll, a tail jump). Evidence: 0x010082cc - 0x010082ec (`mov r1,
   #0` / `mov r2, #0`, the loop `add r3, r0, r1, lsl #2` / `add r1, r1, #1` / `cmp r1, #0x1d` / `str r2,
   [r3, #4]` / `blt`, `str r2, [r0, #0x78]`, `b 0x0102f7b0`). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
void FactoryTable::init()
{
  int32 i;

  for (i = 0; i < 0x1d; i++)
    ((uint32 *)this)[i + 1] = 0;
  creators[29] = 0;
  registerAll();
}

/* ==== 0x010098FC  (file offset 0x098FC)  swvFactoryTable_Create ====================================== */
/* GUESS: name. Makes the engine's type factory table (the engine state's +0: 0x7c bytes, engine vtable
   0x01002268, swvFactoryTable_Destroy; at +4 + 4 * type the "new" routine of the M3G object types 0 ..
   0x1c, at +0x78 the one of type 0xff, the external reference) at start-up (swv_EngineStartup):
   swv_New_2(0x7c) (r1 0, which it does not read); when it gives a table, the root table 0x0100203C and
   then the factory table's 0x01002268 stored as the inlined constructors chain them; the table (NULL too)
   stored at the engine state's +0; then swvFactoryTable_Init on it, a tail jump (with NULL too: the binary
   does not test it there). Ghidra had read swvFactoryTable_Init and swvFactoryTable_RegisterAll as this
   function's code. r0 is left the table as the chain of tail jumps leaves it, and the caller does not read
   it, hence void. Evidence: 0x010098fc - 0x01009938 (`bl 0x0102ecec` / `mov r4, r0`, `mov r0, #0x7c` /
   `mov r1, #0` / `bl 0x0102cbe0`, the two `strne r1, [r0]`, `str r0, [r4]`, `pop {r4, lr}` / `b
   0x010082cc`; the literals 0x0100993c / 0x01009940). Verified against the binary under emulation
   (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
void FactoryTable::create()
{
  EngineState *engine = swv::engineState();
  FactoryTable *table = new FactoryTable;

  engine->factoryTable = table;
  table->init();
}

/* ==== 0x01019F00  (file offset 0x19F00)  swvFactoryTable_Register ==================================== */
/* GUESS: name. Sets the type factory table's routine for an M3G object type: create (a routine's address)
   at +0x78 for type 0xff, otherwise at +4 + 4 * type. The table written is the engine state's (+0, through
   swv_EngineState), not table: the callers pass the same one, and it is not read. Evidence: 0x01019f00 -
   0x01019f24 (`mov r4, r1` / `mov r5, r2`, `bl 0x0102ecec` / `ldr r0, [r0]`, `cmp r4, #0xff` / `addne r0,
   r0, r4, lsl #2` / `strne r5, [r0, #4]` / `streq r5, [r0, #0x78]`). Verified against the binary under
   emulation (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
void FactoryTable::register_(FactoryTable *table, int32 type, uint32 create)
{
  uint8 *factories = *(uint8 **)swv::engineState();

  if (type == 0xff)
    *(uint32 *)(factories + 0x78) = create;
  else
    *(uint32 *)(factories + type * 4 + 4) = create;
}

/* ==== 0x0102A84C  (file offset 0x2A84C)  swvFactoryTable_Destroy ===================================== */
/* GUESS: name. A routine Ghidra has no function for (CreateHandWrittenFunctions.java makes it), slot +0x0
   of the engine vtable 0x01002268: the destructor of the engine's type factory table (0x7c bytes, the
   engine globals' field 0; swvFactoryTable_Create makes it, swvFactoryTable_RegisterTypes /
   swvFactoryTable_RegisterExtraTypes fill it through swvFactoryTable_Register, swvFactory_New jumps
   through it): its vtable stored again, the 29 "new" routines (+4 .. +0x74, M3G types 0 .. 28) cleared,
   the root table 0x0100203C stored, the type 255 one (+0x78, swvExternalReference_New) cleared and, when
   deleting is set, the table freed (helper_free's second entry, 0x0102990c; a tail jump at 0x0102a888).
   Evidence: 0x0102a84c - 0x0102a88c (`str r2, [r0]`, the loop `str r3, [ip, #4]` with `cmp r2, #0x1d` /
   `blt`, `str r2, [r0]`, `str r3, [r0, #0x78]`, `cmp r1, #0` / `bne 0x0102990c`; the literals 0x0102a890 /
   0x0102a894). Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with
   the other six, the same. */
FactoryTable::~FactoryTable()
{
  int32 i;

  for (i = 0; i < 0x1d; i++)
    ((uint32 *)this)[i + 1] = 0;
  creators[29] = 0;
}

/* ==== 0x0102F514  (file offset 0x2F514)  swvFactoryTable_RegisterTypes =============================== */
/* GUESS: name. Registers the "new" routines of the M3G object types (swvFactoryTable_Register): those of
   the M3G file format's types 1 .. 0x16 (AnimationController .. World, the same numbers in
   SwerveObjectType), 0x1a (the RayIntersection, swvRayIntersection_New) and 0x1b (the Transform,
   swvTransform_New), and last 0xff, the external reference (swvExternalReference_New, a tail jump; Ghidra
   had written that last call inline). Each routine's address is PC-relative. Evidence: 0x0102f514 -
   0x0102f70c (`mov r4, r0`, for each type `ldr r2, [pc, #..]` / `add r2, pc, r2` / `mov r1, #type` / `bl
   0x01019f00`, the last `mov r1, #0xff` / `b 0x01019f00`; the literals from 0x0102f710). Verified against
   the binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of its round, the
   same. */
void FactoryTable::registerTypes()
{
  FactoryTable::register_(this, 0x1, (uint32) & AnimationController::create);
  FactoryTable::register_(this, 0x2, (uint32) & AnimationTrack::create);
  FactoryTable::register_(this, 0x3, (uint32) & Appearance::create);
  FactoryTable::register_(this, 0x4, (uint32) & Background::create);
  FactoryTable::register_(this, 0x5, (uint32) & Camera::create);
  FactoryTable::register_(this, 0x6, (uint32) & CompositingMode::create);
  FactoryTable::register_(this, 0x7, (uint32) & Fog::create);
  FactoryTable::register_(this, 0x9, (uint32) & Group::create);
  FactoryTable::register_(this, 0x8, (uint32) & PolygonMode::create);
  FactoryTable::register_(this, 0xa, (uint32) & Image2D::create);
  FactoryTable::register_(this, 0x13, (uint32) & KeyframeSequence::create);
  FactoryTable::register_(this, 0xc, (uint32) & Light::create);
  FactoryTable::register_(this, 0xd, (uint32) & Material::create);
  FactoryTable::register_(this, 0xe, (uint32) & Mesh::create);
  FactoryTable::register_(this, 0xf, (uint32) & MorphingMesh::create);
  FactoryTable::register_(this, 0x1a, (uint32) & RayIntersection::create);
  FactoryTable::register_(this, 0x10, (uint32) & SkinnedMesh::create);
  FactoryTable::register_(this, 0x12, (uint32) & Sprite3D::create);
  FactoryTable::register_(this, 0x11, (uint32) & Texture2D::create);
  FactoryTable::register_(this, 0x1b, (uint32) & Transform::create);
  FactoryTable::register_(this, 0xb, (uint32) & TriangleStripArray::create);
  FactoryTable::register_(this, 0x14, (uint32) & VertexArray::create);
  FactoryTable::register_(this, 0x15, (uint32) & VertexBuffer::create);
  FactoryTable::register_(this, 0x16, (uint32) & World::create);
  FactoryTable::register_(this, 0xff, (uint32) & ExternalReference::create);
}

/* ==== 0x0102F774  (file offset 0x2F774)  swvFactoryTable_RegisterExtraTypes ========================== */
/* GUESS: name. Registers the "new" routines of the M3G object types 0x17 (swvProceduralImage_New, the
   procedural image) and 0x18 (swvDepthImage_New, the DepthImage) past the file format's
   (swvFactoryTable_Register, the second a tail jump; Ghidra had written it inline). Evidence: 0x0102f774 -
   0x0102f7a0 (`ldr r2, [pc, #0x20]` / `add r2, pc, r2` / `mov r1, #0x17` / `bl 0x01019f00`, `ldr r2, [pc,
   #0x14]` / `add r2, pc, r2` / `mov r1, #0x18` / `b 0x01019f00`; the literals 0x0102f7a4 / 0x0102f7a8).
   Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases with the others of
   its round, the same. */
void FactoryTable::registerExtraTypes()
{
  FactoryTable::register_(this, 0x17, (uint32) & ProceduralImage::create);
  FactoryTable::register_(this, 0x18, (uint32) & DepthImage::create);
}

/* ==== 0x0102F7AC  (file offset 0x2F7AC)  swvFactoryTable_RegisterNone ================================ */
/* A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only by swvFactoryTable_RegisterAll's tail jump.
   GUESS: name. Empty (a `bx lr`): a registration step with nothing in it in this build (GUESS: a group of
   types compiled out); table is not read. Evidence: 0x0102f7ac (`bx lr`). Verified against the binary
   under emulation (unicorn, callees stubbed): 4,000 cases with the others of its round, the same. */
void FactoryTable::registerNone(FactoryTable *table)
{
}

/* ==== 0x0102F7B0  (file offset 0x2F7B0)  swvFactoryTable_RegisterAll ================================= */
/* A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), reached only by swvFactoryTable_Init's tail jump. GUESS:
   name. Fills the type factory table: type 0 (the M3G header, no object) set to 0, then
   swvFactoryTable_RegisterTypes, swvFactoryTable_RegisterExtraTypes and swvFactoryTable_RegisterNone (a
   tail jump), each given the table. Evidence: 0x0102f7b0 - 0x0102f7dc (`mov r4, r0` / `mov r2, #0` / `mov
   r1, #0` / `bl 0x01019f00`, `mov r0, r4` / `bl 0x0102f514`, `mov r0, r4` / `bl 0x0102f774`, `mov r0, r4`
   / `pop {r4, lr}` / `b 0x0102f7ac`). Verified against the binary under emulation (unicorn, callees
   stubbed): 4,000 cases with the others of its round, the same. */
void FactoryTable::registerAll()
{
  FactoryTable::register_(this, 0, 0);
  registerTypes();
  registerExtraTypes();
  FactoryTable::registerNone(this);
}

/* ==== 0x010098FC  (file offset 0x098FC)  swvFactoryTable_Construct ====================================== */
/* The constructor of FactoryTable: inlined by the compiler into swvFactoryTable_Create (0x010098FC), the 0x7c bytes it allocates;
   written out here as the class constructor the C++ needs (the factory calls it). */
FactoryTable::FactoryTable()
{
}


}   /* namespace swv */
