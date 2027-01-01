/* collision_shape.cpp - CollisionShape */
#include "kh_mod.hpp"

/* ==== 0x0010B9B4  (file offset 0x0B9B4)  collision_shape_create ====================================== */
/* GUESS: name. Sets up a collision shape (allocating its 0x48 bytes when `shape` is 0) with no vertices;
   returns it, or 0 when out of memory. collision_shape_setup fills it in. Verified against the binary
   under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
CollisionShape::CollisionShape()   /* 0x48 bytes */
{
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  vertices = 0;
  vertexCount = 0;
  clockwise = 0;
  vertexEntities = (ISwerveObject **)0x0;
}

/* ==== 0x0010CC9C  (file offset 0x0CC9C)  collision_shape_destroy ===================================== */
/* GUESS: names. A collision shape's destructor (level_object_destroy, for each of a level object's
   shapes): a "poly" shape's vertex entities (the scene's "%dtransform" entities, one per vertex) are
   released and their array freed (helper_free; the pointer is not cleared), the vertices are freed (the
   helper table's free) and cleared, and the shape itself is freed when `freeIt` is set (the binary's tail
   jump to helper_free at 0x0010cd20). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases with the others of its round, the same. */
CollisionShape::~CollisionShape()
{
  int32 i;

  if (vertexEntities != (ISwerveObject **)0x0) {
    for (i = 0; i < vertexCount; i++) {
      if (vertexEntities[i] != (ISwerveObject *)0x0)
        vertexEntities[i]->Release();
    }
    operator delete[](vertexEntities);
  }
  if (vertices != 0) {
    (*g_pHelperFuncs->free)(vertices);   /* helper[27] (AEEHelperFuncs +0x6c) */
    vertices = 0;
  }
}

/* ==== 0x00113DA4  (file offset 0x13DA4)  collision_shape_turn_direction ============================== */
/* GUESS: names (the algorithm is certain: Franklin Antonio's segment intersection test, "Faster Line
   Segment Intersection", Graphics Gems III, 1992, run against each edge of the shape). Which way a mover
   blocked by `shape` turns to slide along it (character_block_move, which turns by 5 degrees times the
   result): the move from (x1, y1) to (x2, y2) is tested against the shape's edges in vertex order (vertex
   i to i + 1, the last to the first); for the crossed one nearest the move's start, the edge's normal (its direction_to
   minus 90, wrapped) is compared with the mover's heading: 1 when the normal minus the heading is not
   above 0, -1 when it is, both negated for a clockwise poly and again for an "outer" shape; 0 when no edge
   is crossed. A cuboid's test starts at the shape's position instead (GUESS: so the side the target lies
   beyond is found). Each edge is rejected first by the two segments' X and then Y bounding boxes, then by
   the move's parameter d / f and the edge's e / f (each between 0 and f), then when f is 0 (parallel).
   Ghidra had lost the soft-float compares' results; written from the disassembly (0x00113da4 -
   0x00114118).
   FIXED (GAME_BUGS.md, "A blocked move turns by the first crossed edge, not the nearest"): the binary
   returned at the first crossed edge in vertex order (0x00114090). Here every edge is tested and the one
   crossed nearest the move's start (the smallest d / f) decides, its normal worked out after the loop.
   Differs from the binary since (only when the move crosses more than one edge). */
int32 CollisionShape::turnDirection(float x1, float y1, float x2, float y2, float heading)
{
  int32 sign = 1;                 /* sp+0x0c */
  int32 i;
  int32 next = 0;
  float x3, y3, x4, y4;          /* the edge, from vertex i to vertex next */
  float ax, ay, bx, by, cx, cy;  /* Antonio's A = move end - start, B = edge start - end, C = move start -
                                     edge start */
  float d, e, f;                 /* f the denominator; d / f along the move, e / f along the edge */
  float along;                   /* d / f of the edge being tested */
  float nearest = 0;             /* the smallest d / f so far, and its edge */
  float nearX3 = 0, nearY3 = 0, nearX4 = 0, nearY4 = 0;
  int32 crossed = 0;
  float lo, hi;
  float product;
  float normal;                  /* sp+0x08 */
  float turn;                    /* sp+0x04 */

  if (clockwise != 0)
    sign = -1;
  if (kind == 2)
    sign = -sign;
  if (form == 5) {
    x1 = position[0];
    y1 = position[1];
  }
  ax = (x2 - x1);
  ay = (y2 - y1);
  for (i = 0; i < vertexCount; i++) {
    next++;
    if (next == vertexCount)
      next = 0;
    x3 = vertices[i * 3];
    y3 = vertices[i * 3 + 1];
    x4 = vertices[next * 3];
    y4 = vertices[next * 3 + 1];
    /* the X bounding boxes */
    bx = (x3 - x4);
    if ((ax < 0)) {
      lo = x2;
      hi = x1;
    }
    else {
      lo = x1;
      hi = x2;
    }
    if ((bx > 0)) {
      if (((hi < x4)) ||
          ((x3 < lo)))
        continue;
    }
    else if (((hi < x3)) ||
             ((x4 < lo)))
      continue;
    /* the Y bounding boxes */
    by = (y3 - y4);
    if ((ay < 0)) {
      lo = y2;
      hi = y1;
    }
    else {
      lo = y1;
      hi = y2;
    }
    if ((by > 0)) {
      if (((hi < y4)) ||
          ((y3 < lo)))
        continue;
    }
    else if (((hi < y3)) ||
             ((y4 < lo)))
      continue;
    /* the move's parameter: 0 <= d <= f (f > 0) or f <= d <= 0 */
    cx = (x1 - x3);
    cy = (y1 - y3);
    product = (by * cx);
    d = (product - (bx * cy));   /* by * cx - bx * cy */
    product = (ay * bx);
    f = (product - (ax * by));   /* ay * bx - ax * by */
    if ((f > 0)) {
      if (((d < 0)) ||
          ((d > f)))
        continue;
    }
    else if (((d > 0)) ||
             ((d < f)))
      continue;
    /* the edge's parameter, the same way */
    product = (ax * cy);
    e = (product - (ay * cx));   /* ax * cy - ay * cx */
    if ((f > 0)) {
      if (((e < 0)) ||
          ((e > f)))
        continue;
    }
    else if (((e > 0)) ||
             ((e < f)))
      continue;
    if ((f == 0))   /* parallel */
      continue;
    along = d / f;
    if (crossed == 0 || along < nearest) {
      crossed = 1;
      nearest = along;
      nearX3 = x3;
      nearY3 = y3;
      nearX4 = x4;
      nearY4 = y4;
    }
  }
  if (crossed == 0)
    return 0;
  normal = (app->context->directionTo(nearX3, nearY3, nearX4, nearY4) - FLOAT_90);
  app->context->wrapAngle(&normal);
  turn = (normal - heading);
  app->context->wrapAngle(&turn);
  if ((turn > 0))
    return -sign;
  return sign;
}

/* ==== 0x00118ED8  (file offset 0x18ED8)  collision_shape_setup ======================================= */
/* GUESS: name. Fills a collision shape for the scene node `node` from `text`, whose words (string_split)
   are: the kind and form ("inner..." / "outer...", "...circle", "...cylinder", "...cuboid", "...rect",
   "...poly", "...sphere"), then up to three sizes (string_to_float; -1.0 when missing), or "use verts" as
   the second word. The shape starts at the entity's position (node_get_world_position) with an empty box;
   when no size is given, the box is the entity's own (game_extend_bounds, from its vertices with "use
   verts"), made relative to the position. Then by form: circle, cylinder  radius: size 1, else the larger
   half of the box's x and y; height: size 2 (the box then spans -height/2..height/2 in z), else the box's
   z size; sphere            radius: size 1, else the largest half of the box's sizes; poly one vertex per
   child of the node, at the entities named "1transform", "2transform", ... (JSR-184 1.1, Object3D.find);
   "Clockwise" tag; collision_shape_update_bounds (with the node in r1 as well, 0x00119448); height: size
   1, the box from 0 to it in z when given; others (cuboid, rect)  the box: sizes 1 and 2 across x and y
   (when both are given), 0..size 3 in z; its 4 corners as vertices (x, y only); height: the box's z size.
   The float comparisons leave their results in the flags (float_compare_equal equality,
   float_compare_greater `bhi`; double_compare_equal compares the size as a double with -1.0), written
   after the commas. Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
void CollisionShape::setup(ISwerveObject *node, char *text)
{
  char name[16];
  char **words;
  int32 wordCount;
  int32 useVertices = 0;
  float size1 = FLOAT_MINUS_1;
  float size2 = FLOAT_MINUS_1;
  float size3 = FLOAT_MINUS_1;
  float half;
  double value;   /* a size as a double (float_to_double), r0:r1 */
  int32 i;

  wordCount = app->context->stringSplit(text, (char *)DATA_AT_00126FCC, 0, 0);
  words = (char **)operator new[](wordCount << 2);
  app->context->stringSplit(text, (char *)DATA_AT_00126FCC, words, wordCount);
  if (wordCount > 1) {
    if ((*g_pHelperFuncs->strcmp)(words[1], (char *)STRING_USE_VERTS) == 0)
      useVertices = 1;
    else
      size1 = app->context->stringToFloat(words[1]);
  }
  if (wordCount > 2)
    size2 = app->context->stringToFloat(words[2]);
  if (wordCount > 3)
    size3 = app->context->stringToFloat(words[3]);
  if ((*g_pHelperFuncs->strbegins)((char *)STRING_OUTER, words[0]) != 0)
    kind = 2;
  else if ((*g_pHelperFuncs->strbegins)((char *)STRING_INNER, words[0]) != 0)
    kind = 1;
  if ((*g_pHelperFuncs->strends)((char *)STRING_CIRCLE, words[0]) != 0)
    form = 3;
  else if ((*g_pHelperFuncs->strends)((char *)STRING_CYLINDER, words[0]) != 0)
    form = 4;
  else if ((*g_pHelperFuncs->strends)((char *)STRING_CUBOID, words[0]) != 0)
    form = 5;
  else if ((*g_pHelperFuncs->strends)((char *)STRING_RECT, words[0]) != 0)
    form = 6;
  else if ((*g_pHelperFuncs->strends)((char *)STRING_POLY, words[0]) != 0)
    form = 8;
  else if ((*g_pHelperFuncs->strends)((char *)STRING_SPHERE, words[0]) != 0)
    form = 7;
  for (i = 0; i < wordCount; i++)
    operator delete[](words[i]);
  operator delete[](words);

  ((AppContext *)app->context)->nodeGetWorldPosition(position, (ISwerveObject *)node);
  for (i = 0; i < 3; i++)
    minimum[i] = maximum[i] = position[i];
  if (((size1 == FLOAT_MINUS_1)) &&
      ((size2 == FLOAT_MINUS_1)) &&
      ((size3 == FLOAT_MINUS_1))) {
    ((Game *)app->pGame)->extendBounds((ISwerveObject *)node, minimum, maximum, useVertices);
    for (i = 0; i < 3; i++)
      minimum[i] = (minimum[i] - position[i]);
    for (i = 0; i < 3; i++)
      maximum[i] = (maximum[i] - position[i]);
  }

  switch (form) {
  case 3:                                            /* circle */
  case 4:                                            /* cylinder */
    if (value = (double)size1,
        !(value == DOUBLE_MINUS_ONE))
      radius = size1;
    else {
      radius = ((maximum[0] - minimum[0]) * 0.5f);
      half = ((maximum[1] - minimum[1]) * 0.5f);
      if ((half > radius))
        radius = half;
    }
    if (value = (double)size2,
        !(value == DOUBLE_MINUS_ONE)) {
      height = size2;
      minimum[2] = (-size2 * 0.5f);   /* -size2 * 0.5 */
      maximum[2] = (size2 * 0.5f);
      return;
    }
    break;
  case 7:                                            /* sphere */
    if (value = (double)size1,
        !(value == DOUBLE_MINUS_ONE)) {
      radius = size1;
      return;
    }
    radius = ((maximum[0] - minimum[0]) * 0.5f);
    half = ((maximum[1] - minimum[1]) * 0.5f);
    if ((half > radius))
      radius = half;
    half = ((maximum[2] - minimum[2]) * 0.5f);
    if ((half > radius))
      radius = half;
    return;
  case 8:                                            /* poly */
    ((ISwerveGroup *)node)->GetChildCount(&vertexCount);
    vertices = (float *)operator new[](vertexCount * 0xc);
    clockwise = app->context->nodeHasTag(node, STRING_CLOCKWISE);
    vertexEntities = (ISwerveObject * *)operator new[](vertexCount << 2);
    for (i = 0; i < vertexCount; i++) {
      (*g_pHelperFuncs->sprintf)(name, (char *)STRING_PERCENT_DTRANSFORM, i + 1);
      vertexEntities[i] = (ISwerveObject *)0x0;
      ((ISwerveObject3D *)node)->Find(app->context->stringHash((const char *)name), &vertexEntities[i]);
    }
    updateBounds();
    height = size1;
    minimum[2] = 0;
    if (!(size1 == FLOAT_MINUS_1))
      maximum[2] = height;
    return;
  default:                                           /* cuboid, rect (and no form) */
    if ((!(size1 == FLOAT_MINUS_1)) &&
        (!(size2 == FLOAT_MINUS_1))) {
      minimum[0] = (-size1 * 0.5f);   /* -size1 * 0.5 */
      maximum[0] = (size1 * 0.5f);
      minimum[1] = (-size2 * 0.5f);
      maximum[1] = (size2 * 0.5f);
    }
    if (!(size3 == FLOAT_MINUS_1)) {
      minimum[2] = 0;
      maximum[2] = size3;
    }
    vertexCount = 4;
    vertices = (float *)operator new[](0x30);
    vertices[0] = (position[0] + minimum[0]);   /* corner 0: minimum x, y */
    vertices[1] = (position[1] + minimum[1]);
    vertices[9] = (position[0] + minimum[0]);   /* corner 3: minimum x, maximum y */
    vertices[10] = (position[1] + maximum[1]);
    vertices[6] = (position[0] + maximum[0]);   /* corner 2: maximum x, y */
    vertices[7] = (position[1] + maximum[1]);
    vertices[3] = (position[0] + maximum[0]);   /* corner 1: maximum x, minimum y */
    vertices[4] = (position[1] + minimum[1]);
    break;
  }
  height = (maximum[2] - minimum[2]);
}

/* ==== 0x00119D58  (file offset 0x19D58)  collision_shape_allows ====================================== */
/* GUESS: names. Whether a body standing at (x, y, z) (its feet; floats, their bits) with `radius` and
   `height` is allowed by the shape: an inner one (kind 1) must hold it, an outer one (kind 2) must not
   overlap it. 1 or 0. By the shape's form: 3 circle, 4 cylinder: the horizontal distance to the shape's
   position, plus (inner) or less (outer) the radius, against the shape's radius; a cylinder also tests the
   height, the body overlapping the box's z range (inner) or above or below it (outer). 5 cuboid, 6 rect:
   the body's square (x, y +- radius) inside the box (inner) or apart from it on x or y (outer); a cuboid
   also tests z the same way, outer with a 0.0001 margin on the body's feet (WORD_HEXADECIMAL_38D1B717). 8
   poly: (x, y) inside the box and the polygon (collision_shape_poly_contains) (inner) or not (outer); with
   a height above 0, also the z range from position[2] to position[2] + height. 7 sphere: the distance to
   the body's middle (z + height / 2) plus the radius, under the shape's radius (inner), or less the radius and not under it (outer). any
   other form: 1. The compares are the binary's float_compare_greater / float_compare_less with their
   branches, written after the comma. level_object_find_blocking_shape returns the first of an object's
   shapes that does not allow a position.
   FIXED (GAME_BUGS.md, "An outer sphere lets a body overlap it"): the binary's outer sphere test added the
   radius (float_add at 0x0011a2d0) where the circle's and cylinder's subtract it, so a body could sink
   into an outer sphere by twice its radius. Here it subtracts. Differs from the binary since (outer
   spheres only). */
uint32 CollisionShape::allows(float x, float y, float z, float radius, float height)
{
  float top = (z + height);
  float vector[3];
  float distance;
  float edge;
  float left;
  float right;
  float front;
  float back;
  float boxLeft;
  int32 inX = 1;
  int32 inY = 1;
  int32 inZ = 1;
  int32 inside;

  if (form == 4 || form == 3) {
    vector[0] = 0;
    vector[1] = 0;
    vector[2] = 0;
    vector[0] = (position[0] - x);
    vector[1] = (position[1] - y);
    distance = app->context->vectorLength(vector);
    if (kind == 1) {
      distance = (distance + radius);
      if ((distance >= this->radius))
        inX = 0;
      if (form == 4) {
        edge = (position[2] + maximum[2]);
        if ((edge < z))
          inZ = 0;
        else {
          edge = (position[2] + minimum[2]);
          if ((edge > top))
            inZ = 0;
        }
      }
      return inX != 0 && inZ != 0;
    }
    distance = (distance - radius);
    if ((distance >= this->radius))
      return 1;
    if (form != 4)
      return 0;
    edge = (position[2] + maximum[2]);
    if ((edge <= z))
      return 1;
    edge = (position[2] + minimum[2]);
    if ((edge >= top))
      return 1;
    return 0;
  }
  if (form == 5 || form == 6) {
    back = (y + radius);
    front = (y - radius);
    right = (x + radius);
    boxLeft = (position[0] + minimum[0]);
    left = (x - radius);
    if (kind == 1) {
      if ((boxLeft > left))
        inX = 0;
      else {
        edge = (position[0] + maximum[0]);
        if ((edge < right))
          inX = 0;
      }
      edge = (position[1] + minimum[1]);
      if ((edge > front))
        inY = 0;
      else {
        edge = (position[1] + maximum[1]);
        if ((edge < back))
          inY = 0;
      }
      if (form != 5)
        return inX != 0 && inY != 0;
      edge = (position[2] + maximum[2]);
      if ((edge < z))
        inZ = 0;
      else {
        edge = (position[2] + minimum[2]);
        if ((edge > top))
          inZ = 0;
      }
      return inX != 0 && inY != 0 && inZ != 0;
    }
    if ((boxLeft < right)) {
      edge = (position[0] + maximum[0]);
      if ((edge > left))
        inX = 0;
    }
    edge = (position[1] + minimum[1]);
    if ((edge < back)) {
      edge = (position[1] + maximum[1]);
      if ((edge > front))
        inY = 0;
    }
    if (form != 5)
      return inX != 0 || inY != 0;
    z = (z + 0.0001f);           /* + 0.0001 */
    edge = (position[2] + maximum[2]);
    if ((edge > z)) {
      edge = (position[2] + minimum[2]);
      if ((edge < top))
        inZ = 0;
    }
    return inX != 0 || inY != 0 || inZ != 0;
  }
  if (form == 8) {
    inside = 0;
    if (kind == 1) {
      if (((x >= minimum[0])) &&
          ((x <= maximum[0])) &&
          ((y >= minimum[1])) &&
          ((y <= maximum[1])))
        inside = polyContains(x, y);
      if ((this->height <= 0))
        return inside != 0;
      edge = (position[2] + this->height);
      if (((edge < z)) ||
          ((top < position[2])))
        inZ = 0;
      return inside != 0 && inZ != 0;
    }
    inside = 1;                                            /* outside the box, or 1 - the poly's */
    if (((x >= minimum[0])) &&
        ((x <= maximum[0])) &&
        ((y >= minimum[1])) &&
        ((y <= maximum[1])))
      inside = 1 - polyContains(x, y);
    if ((this->height <= 0))
      return inside != 0;
    edge = (position[2] + this->height);
    if (((edge > z)) &&
        ((top > position[2])))
      inZ = 0;
    return inside != 0 || inZ != 0;
  }
  if (form != 7)
    return 1;
  vector[0] = 0;
  vector[1] = 0;
  vector[2] = 0;
  vector[0] = (x - position[0]);
  vector[1] = (y - position[1]);
  edge = (height * 0.5f);                /* * 0.5 */
  edge = (edge + z);
  vector[2] = (edge - position[2]);
  distance = app->context->vectorLength(vector);
  if (kind == 1) {
    distance = (distance + radius);
    return ((distance < this->radius));
  }
  distance = (distance - radius);
  return ((distance >= this->radius));
}

/* ==== 0x0011D168  (file offset 0x1D168)  collision_shape_poly_contains =============================== */
/* GUESS: name. 1 when the point (x, y) (floats, their bits) is inside the "poly" shape, by the even-odd
   rule: for each edge from vertex i to the next (wrapping), when one end is below y and the other at or
   above it, the edge's x at y is worked out, and each one left of x flips the result. The vertices' z is
   not used; the compares follow the binary's branches (a NaN never counts as a crossing). Used by the
   collision test collision_shape_allows for shapes of form 8 ("poly"). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 CollisionShape::polyContains(float x, float y)
{
  int32 inside = 0;
  int32 i;
  int32 j = 0;
  float *a;
  float *b;
  float offset;
  float ratio;
  float cross;

  for (i = 0; i < vertexCount; i++) {
    if (++j == vertexCount)
      j = 0;
    a = &vertices[i * 3];
    b = &vertices[j * 3];
    if ((((a[1] < y)) &&
         ((b[1] >= y))) ||
        (((b[1] < y)) &&
         ((a[1] >= y)))) {
      offset = (y - a[1]);
      ratio = (offset / (b[1] - a[1]));   /* offset / (yj - yi) */
      cross = (((b[0] - a[0]) * ratio) + a[0]);
      if ((cross < x))
        inside = 1 - inside;
    }
  }
  return inside;
}

/* ==== 0x00121AB0  (file offset 0x21AB0)  collision_shape_update_bounds =============================== */
/* GUESS: name. Recomputes a "poly" shape's box from its vertices: the box starts as the shape's position;
   each vertex with an entity gets that entity's world position (node_get_world_position) and widens the
   box in x and y only (float_compare_less / float_compare_greater; z stays the position's). Called by
   collision_shape_setup and when the shape's object moves. Verified against the binary under emulation
   (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void CollisionShape::updateBounds()
{
  int32 i;

  minimum[0] = position[0];
  minimum[1] = position[1];
  minimum[2] = position[2];
  maximum[0] = position[0];
  maximum[1] = position[1];
  maximum[2] = position[2];
  for (i = 0; i < vertexCount; i++)
    if (vertexEntities[i] != (ISwerveObject *)0x0) {
      app->context->nodeGetWorldPosition(&vertices[i * 3], vertexEntities[i]);
      if (((vertices[i * 3]) < minimum[0]))
        minimum[0] = vertices[i * 3];
      if (((vertices[i * 3]) > maximum[0]))
        maximum[0] = vertices[i * 3];
      if (((vertices[i * 3 + 1]) < minimum[1]))
        minimum[1] = vertices[i * 3 + 1];
      if (((vertices[i * 3 + 1]) > maximum[1]))
        maximum[1] = vertices[i * 3 + 1];
    }
}

