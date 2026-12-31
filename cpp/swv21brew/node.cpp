/* node.cpp - Node */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01003474  (file offset 0x03474)  swvNode_AlignSubtree ======================================== */
/* GUESS: name. The Node alignment of node and its subtree (JSR-184 1.1, Node.align: "aligns this node and
   all its descendants"): swvNode_AlignOne with reference (used for the NULL alignment references) when
   either target is not NONE (swvNode_AlignmentTargetZ, then swvNode_AlignmentTargetY only when z is NONE),
   then the same for each child (+0x38 the first, +0x34 the next). swvNode_AlignValue reaches it with a
   tail jump. Evidence: 0x01003474 - 0x010034c8 (`bl 0x01011a0c` / `cmp r0, #0x90` / `bne`, `bl 0x010119e8`
   / `beq`, `bl 0x0100a02c`, `ldr r4, [r4, #0x38]`, `bl 0x01003474` / `ldr r4, [r4, #0x34]`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its
   round, the same. */
void Node::alignSubtree(Node *reference)
{
  Node *child;

  if (alignmentTargetZ() != 0x90 || alignmentTargetY() != 0x90)
    alignOne(reference);
  for (child = firstChild; child != NULL; child = child->nextSibling)
    child->alignSubtree(reference);
}

/* ==== 0x010034CC  (file offset 0x034CC)  swvNode_AlignValue ========================================== */
/* JSR-184 1.1, Node.align(reference) on the node node: a NULL reference is the node itself; otherwise
   error -1301 (IllegalArgumentException) unless it is in the node's scene graph (swvNode_SameSceneGraph);
   then swvNode_AlignSubtree's work on the node and its children (swvNode_AlignOne for each aligned node,
   with the reference), a tail jump in the binary (Ghidra had repeated its code here). Only the BREW
   wrapper swvNode_Align (slot 42) calls it. Evidence: 0x010034cc - 0x01003504 (`movs r4, r1` / `moveq r4,
   r5`, `bl 0x01012508` with r0 the reference, r1 the node, `bleq` -1301, `mov r1, r4` / `mov r0, r5` / `b
   0x01003474`). */
void Node::align(Node *reference)
{
  if (reference == NULL)
    reference = this;
  else if (Node::sameSceneGraph(reference, this) == 0)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  alignSubtree(reference);
}

/* ==== 0x010048E4  (file offset 0x048E4)  swvNode_TransformTo ========================================= */
/* GUESS: name. The transform from the node node to the node target (JSR-184 1.1, Node.getTransformTo:
   node's coordinates into target's) into the matrix matrix, returning their common ancestor, or NULL when
   there is no path or either node is NULL (the matrix then untouched; the -1302 NullPointerException
   checks are in the BREW wrapper swvNode_GetTransformTo, slot 40). The matrix is made the identity
   (swv_Matrix4SetIdentity) first; the same node: that, and the node returned. A World target (getType, its
   engine vtable +4, 0x16): the node's world matrix (swvNode_WorldMatrix; Ghidra had dropped its argument)
   copied in (swv_Matrix4Assign), the World returned when it is an ancestor of the node
   (swvNode_IsAncestorOf), else NULL. Otherwise both depths (swvNode_Depth): the deeper side walked up its
   parents (+0x30) to the other's depth, then both together until they meet, each node's transform
   (swvTransformable_CompositeMatrix) multiplied in (swv_Matrix4PreMultiply), the node's side into a stack
   matrix (made identity with swv_Matrix4ConstructIdentity), the target's into matrix; matrix inverted
   (swv_Matrix4Invert, error -1000 ArithmeticException when it is singular, as the spec) and multiplied by
   the stack one (swv_Matrix4PostMultiply). swvNode_GetTransformToValue is the boolean getTransformTo on
   it; the others: the alignment (swvNode_AlignOne), the bone matrices (swvSkinnedMesh_BoneMatrix,
   swvSkinnedMesh_AddTransformValue), the pick (swvSprite3D_Pick, swvGroup_PickCameraValue) and
   swvGraphics3D_BindWorld (the camera and the lights). Evidence: 0x010048e4 - 0x01004a60 (`movs r7, r0` /
   `cmpne r5, #0` / `beq`, `bl 0x01012568`, `cmp r7, r5` / `moveq r0, r7`, `ldr r1, [r5, #4]` / `ldr r2,
   [r1, #4]` / `blx r1` / `cmp r0, #0x16`, `mov r0, r7` / `bl 0x0100f950` / `bl 0x01027acc`, `mov r1, r7` /
   `mov r0, r5` / `bl 0x01013ab0`, two `bl 0x01010cc8`, `mov r1, #0x3f` (not read) / `bl 0x01029620`, the
   three loops (`cmp r6, r8` / `ble`, `cmp r8, r6` / `ble`, `cmp r6, #0` / `ble`, each with `cmp r4, r5` or
   `cmp r5, r7`), `movne r4, #0`, `bl 0x0101376c` / `bleq 0x0102f7e0`, `mov r1, sp` / `bl 0x010275fc`, `mov
   r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed): 5,000 cases with the
   others of its round, the same. */
Node *Node::transformTo(Node *target, Matrix4 *matrix)
{
  Matrix4 path;
  Node *from;
  int32 nodeDepth;
  int32 targetDepth;

  if (this == NULL || target == NULL)
    return NULL;
  swv::matrix4SetIdentity(matrix);
  if (this == target)
    return this;
  if (target->getType() == SWVT_WORLD) {
    swv::matrix4Assign(matrix, worldMatrix());
    if (isAncestorOf(target) != 0)
      return target;
    return NULL;
  }
  nodeDepth = getDepth();
  targetDepth = target->getDepth();
  swv::matrix4ConstructIdentity(&path);
  from = this;
  while (nodeDepth > targetDepth && from != target) {
    swv::matrix4PreMultiply(&path, from->compositeMatrix());
    from = from->parent;
    nodeDepth--;
  }
  while (targetDepth > nodeDepth && target != this) {
    swv::matrix4PreMultiply(matrix, target->compositeMatrix());
    target = target->parent;
    targetDepth--;
  }
  while (nodeDepth > 0 && from != target) {
    swv::matrix4PreMultiply(&path, from->compositeMatrix());
    from = from->parent;
    swv::matrix4PreMultiply(matrix, target->compositeMatrix());
    target = target->parent;
    nodeDepth--;
  }
  if (from != target)
    from = NULL;
  if (swv::matrix4Invert(matrix) == 0)
    swv::throwError(SWVE_ARITHMETIC);
  swv::matrix4PostMultiply(matrix, &path);
  return from;
}

/* ==== 0x01006DA4  (file offset 0x06DA4)  swvNode_CopyFrom ============================================ */
/* GUESS: name. Makes a Node a copy of source (JSR-184 1.1, Object3D.duplicate, the Node part): the
   Transformable part by swvTransformable_CopyFrom, the flags byte +0x3d (bits 0 - 1 kept from source, bit
   3, the transform changed, set), +0x28 and the scope +0x2c copied, the alignment (+0x24: z reference, z
   target, y reference, y target; NONE 0x90 and NULL without a block) set again by
   swvNode_SetAlignmentValue (JSR-184 1.1, Node.setAlignment), the parent and next sibling (+0x30, +0x34)
   cleared; then, for a node with children (a Group's +0x38), each child duplicated by its engine vtable
   slot +0x10, held on the cleanup stack while it is linked: the first given the new node as parent, the
   others put after the one before (swvNode_InsertAfter) and released (swvCleanupHolder_Release_3,
   swvCleanupHolder_Destroy_2 for the holder); last the first copy taken from its holder and stored as the
   first child through swv_AssignReference (the +4 parts). Returns node (Ghidra had it return r0:r1 and
   take r2, r3: the two words of stack it reserves for the holders). Called by the scene-graph classes'
   copies (swvMesh_CopyFrom, swvSprite3D_CopyFrom, swvWorld_Clone and the others). Evidence: 0x01006da4 -
   0x01006ef8 (`push {r1, r2, r3, ...}`, `bl 0x01006b38`, `and r0, r0, #3` / `orr r0, r0, #8` / `strb r0,
   [r4, #0x3d]`, `ldrne r3, [r1, #4]` / `ldrne r0, [r1, #0xc]` / `ldrne r2, [r1]` / `ldrne r1, [r1, #8]` /
   `moveq #0x90`, `bl 0x01020104`, `str r0, [r4, #0x30]` / `[r4, #0x34]`, `ldr r2, [r1, #0x10]` / `blx r1`
   / `str r0, [sp, #8]` / `bl 0x0100f8e8` / `bl 0x0101807c`, `str r4, [r7, #0x30]`, the loop on `[r5,
   #0x34]` with `bl 0x01014510` / `add r0, sp, #4` / `bl 0x010386cc` / `bl 0x0102b194`, `bl 0x01004848` /
   `str r0, [r4, #0x38]`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
Node *Node::copyFrom(Node *source)
{
  const NodeAlignment *theAlignment = source->alignment;
  Node *zReference = NULL;
  int32 zTarget = 0x90;
  Node *yReference = NULL;
  int32 yTarget = 0x90;
  Node *child;
  CleanupHolder<Node> first;
  CleanupHolder<Node> copy;
  Node *previous;
  Node *old;
  Node *taken;

  Transformable::copyFrom(source);
  nodeFlags = (uint8)((source->nodeFlags & 3) | 8);
  alphaFactor = source->alphaFactor;
  scope = source->scope;
  if (theAlignment != NULL) {
    zReference = theAlignment->zReference;
    zTarget = theAlignment->zTarget;
    yReference = theAlignment->yReference;
    yTarget = theAlignment->yTarget;
  }
  setAlignment(zReference, zTarget, yReference, yTarget);
  parent = NULL;
  nextSibling = NULL;
  child = source->firstChild;
  if (child != NULL) {
    /* engine virtual call, slot +0x10: the child's duplicate */
    first = static_cast<Node *>((child->clone()));
    if (first != NULL)
      swv::cleanupStack()->push(first);
    first->parent = this;
    previous = first;
    child = child->nextSibling;
    while (child != NULL) {
      /* engine virtual call, slot +0x10: the child's duplicate */
      copy = static_cast<Node *>((child->clone()));
      if (copy != NULL)
        swv::cleanupStack()->push(copy);
      copy->insertAfter(previous);
      previous = (Node *)(copy.release());
      child = child->nextSibling;
      copy.destroy();
    }
    old = firstChild;
    taken = (Node *)(first.release());
    taken = static_cast<Node *>(swv::assignReference(old, taken));
    firstChild = taken;
    first.destroy();
  }
  return this;
}

/* ==== 0x0100A02C  (file offset 0x0A02C)  swvNode_AlignOne ============================================ */
/* The alignment of one aligned node node (JSR-184 1.1, Node.align); reference is the reference given to
   Node.align (the node align was called on when that was NULL), used where an alignment reference is NULL
   (JSR-184 1.1, Node.setAlignment). The targets come from swvNode_AlignmentTargetZ (z) and
   swvNode_AlignmentTargetY (y), the references from swvNode_AlignmentReferenceZ / Y; error -1300
   (IllegalStateException, swv_Throw, which does not return) for a reference of -1 (a destroyed reference
   node: swvNode_ForgetAlignmentReference; GUESS: engine behaviour, 1.1 has no such case), the node itself,
   a reference with no path to the node's parent (swvNode_TransformTo gives NULL: another scene graph, and
   so also any aligned node without a parent) or, when the path ends at the parent, a descendant of the
   node (swvNode_IsAncestorOf): the 1.1 IllegalStateExceptions for a node aligned to itself or its
   descendant and for a reference in another scene graph. Each reference's transform to the node's parent
   is pre-multiplied by the translation by minus the node's translation (its component block +0x20, its
   first three words; swv_Vec3Negate, swv_Matrix4ConstructTranslation): the frame A of the spec, the T
   component alone. Both targets set: the z and y target vectors (swvNode_AlignmentVector, normalized by
   swv_Vec3NormalizeFloat; the y reference's matrix the z's when they are the same node, swv_Matrix4Assign)
   give x = y x z (normalized) and y = z x x (swv_Vec3Cross), z kept, as 1.1 says; the orientation is the
   quaternion of the matrix with those columns (swv_QuaternionFromMatrix; the stack matrix has the
   classification word 1). One target NONE (0x90): the other axis's (z when set, else y) target vector v;
   the quaternion (axis x v, |v| + v's z or y), the shortest rotation taking the axis to v (half-angle
   form; |v| by swv_fmul / swv_fadd / math_sqrt). Either way it is copied over the identity the routine
   starts with (swv_Vec4Copy), normalized (swv_QuaternionNormalize) and set
   (swvTransformable_SetOrientationQuaternion). Called by swvNode_AlignSubtree. Evidence: 0x0100a02c -
   0x0100a468 (`bl 0x01011a0c` / `bl 0x010119e8`, `str r0, [sp, #0x150]` 1.0, `cmp r7, #0x90` / `cmpne r8,
   #0x90` / `beq`, `bl 0x0102c7a8` / `bl 0x01029650`, `cmn r6, #1` / `cmnne r5, #1` / `bleq 0x0102f7e0`,
   `bl 0x010048e4` / `cmp r0, #0` / `cmpne r6, r4` / `ldr r1, [r4, #0x30]` / `cmp r1, r0` / `bl
   0x01013ab0`, `bl 0x0101749c`, `cmp r5, r6` / `bl 0x01027acc`, `bl 0x0100f350` / `bl 0x010263e8`, `bl
   0x0102c6b4` twice, the stores to sp + 0x10 .. 0x50 / `bl 0x01028030`; `subs r5, r7, #0x90` / `movne r8,
   r7`, `bl 0x0103f604` / `bl 0x0103eee8` / `bl 0x01000810`, `eor r0, r0, #0x80000000`, `bl 0x01027a30` /
   `bl 0x01015128` / `bl 0x01022140`). Before: the both-targets matrix came out of Ghidra scrambled (its
   stack slots reused), and param_2 had been read as the parent. Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
void Node::alignOne(Node *reference)
{
  int32 zTarget = alignmentTargetZ();
  int32 yTarget = alignmentTargetY();
  float quaternion[4];
  float negated[3];
  Matrix4 translation;
  Matrix4 zMatrix;
  Matrix4 yMatrix;
  Matrix4 matrix;
  float result[4];
  float z[3];
  float y[3];
  float x[3];
  float vector[3];
  float axis[3];
  float square;
  float sum;
  float length;
  float component;
  Node *zReference;
  Node *yReference;
  Node *root;
  int32 hasZ;

  quaternion[0] = 0;
  quaternion[1] = 0;
  quaternion[2] = 0;
  quaternion[3] = 1.0f;
  if (zTarget != 0x90 && yTarget != 0x90) {
    swv::vec3Negate((Vec3 *)negated, (const Vec3 *)components);
    swv::matrix4ConstructTranslation(&translation, (const Vec3 *)negated);
    zReference = alignmentReferenceZ();
    yReference = alignmentReferenceY();
    if (zReference == (Node * ) - 1 || yReference == (Node * ) - 1)
      swv::throwError(SWVE_ILLEGAL_STATE);
    if (zReference == NULL)
      zReference = reference;
    if (yReference == NULL)
      yReference = reference;
    swv::matrix4ConstructIdentity(&zMatrix);
    root = zReference->transformTo(parent, &zMatrix);
    if (root == NULL || zReference == this ||
        (parent == root && zReference->isAncestorOf(this) != 0))
      swv::throwError(SWVE_ILLEGAL_STATE);
    swv::matrix4PreMultiply(&zMatrix, &translation);
    swv::matrix4ConstructIdentity(&yMatrix);
    if (yReference == zReference)
      swv::matrix4Assign(&yMatrix, &zMatrix);
    else {
      root = yReference->transformTo(parent, &yMatrix);
      if (root == NULL || yReference == this ||
          (parent == root && yReference->isAncestorOf(this) != 0))
        swv::throwError(SWVE_ILLEGAL_STATE);
      swv::matrix4PreMultiply(&yMatrix, &translation);
    }
    Node::alignmentVector(z, this, &zMatrix, zTarget);
    swv::vec3NormalizeFloat((Vec3 *)z);
    Node::alignmentVector(y, this, &yMatrix, yTarget);
    swv::vec3NormalizeFloat((Vec3 *)y);
    swv::vec3Cross((Vec3 *)x, (const Vec3 *)y, (const Vec3 *)z);
    swv::vec3NormalizeFloat((Vec3 *)x);
    swv::vec3Cross((Vec3 *)y, (const Vec3 *)z, (const Vec3 *)x);
    /* the rotation matrix with the columns x, y, z (and the classification word 1, general) */
    matrix.m[0] = x[0];
    matrix.m[1] = x[1];
    matrix.m[2] = x[2];
    matrix.m[3] = 0;
    matrix.m[4] = y[0];
    matrix.m[5] = y[1];
    matrix.m[6] = y[2];
    matrix.m[7] = 0;
    matrix.m[8] = z[0];
    matrix.m[9] = z[1];
    matrix.m[10] = z[2];
    matrix.m[11] = 0;
    matrix.m[12] = 0;
    matrix.m[13] = 0;
    matrix.m[14] = 0;
    matrix.m[15] = 1.0f;
    matrix.flags = 1;
    swv::quaternionFromMatrix(result, &matrix);
  }
  else {
    swv::vec3Negate((Vec3 *)negated, (const Vec3 *)components);
    swv::matrix4ConstructTranslation(&translation, (const Vec3 *)negated);
    hasZ = zTarget != 0x90;
    if (hasZ)
      yTarget = zTarget;
    zReference = (Node *)(hasZ ? alignmentReferenceZ() : alignmentReferenceY());
    if (zReference == (Node * ) - 1)
      swv::throwError(SWVE_ILLEGAL_STATE);
    if (zReference == NULL)
      zReference = reference;
    swv::matrix4ConstructIdentity(&zMatrix);
    root = zReference->transformTo(parent, &zMatrix);
    if (root == NULL || zReference == this ||
        (parent == root && zReference->isAncestorOf(this) != 0))
      swv::throwError(SWVE_ILLEGAL_STATE);
    swv::matrix4PreMultiply(&zMatrix, &translation);
    Node::alignmentVector(vector, this, &zMatrix, yTarget);
    square = (vector[0] * vector[0]);
    sum = ((vector[1] * vector[1]) + square);
    sum = ((vector[2] * vector[2]) + sum);
    length = (float)Math::sqrt((double)sum);
    component = zTarget == 0x90 ? vector[1] : vector[2];
    if (hasZ) {
      /* z x vector: (-vy, vx, 0) */
      axis[0] = -vector[1];
      axis[1] = vector[0];
      axis[2] = 0;
    }
    else {
      /* y x vector: (vz, 0, -vx) */
      axis[0] = vector[2];
      axis[1] = 0;
      axis[2] = -vector[0];
    }
    result[0] = axis[0];
    result[1] = axis[1];
    result[2] = axis[2];
    result[3] = (length + component);
  }
  swv::vec4Copy(quaternion, result);
  swv::quaternionNormalize(quaternion);
  setOrientationQuaternion(quaternion);
}

/* ==== 0x0100ED84  (file offset 0x0ED84)  swvNode_FindCopy ============================================ */
/* GUESS: name. In a duplicated scene subtree, the copy of node: original is the subtree's root and copy
   its duplicate (made child for child, so both trees have the same shape); walks the two in step (+0x38
   the first child, +0x34 the next sibling), depth first, and returns the copy's node at node's place, or
   NULL when node is not in original's subtree. Used after a duplicate (JSR-184 1.1, Object3D.duplicate) to
   point the copy's references at its own nodes: a SkinnedMesh's bones (swvSkinnedMesh_CopyFrom), a World's
   active camera (swvWorld_Clone), the alignment references (swvNode_RemapAlignment). Evidence: 0x0100ed84
   - 0x0100edd0 (`cmp r6, r1` / `mov r0, r2` / `popeq`, `ldr r4, [r1, #0x38]` / `ldr r5, [r0, #0x38]` /
   `mov r0, #0`, `bl 0x0100ed84`, `ldr r4, [r4, #0x34]` / `ldr r5, [r5, #0x34]`, `cmp r4, #0` / `popeq`,
   `cmp r0, #0` / `beq`). Verified against the binary under emulation (unicorn, the recursion run): 3,000
   cases, the same. */
World *Node::findCopy(const Node *original, Node *copy) const
{
  const Node *child;
  Node *copyChild;
  World *found = NULL;

  if (this == original)
    return (World *)copy;
  child = original->firstChild;
  copyChild = copy->firstChild;
  while (child != NULL && found == NULL) {
    found = findCopy(child, copyChild);
    child = child->nextSibling;
    copyChild = copyChild->nextSibling;
  }
  return found;
}

/* ==== 0x0100F030  (file offset 0x0F030)  swvNode_RemapAlignment ====================================== */
/* GUESS: name. After a duplicate (JSR-184 1.1, Object3D.duplicate), points the copied subtree's alignment
   references at the copy's own nodes: for node (in the original subtree whose root is original) and its
   copy, when node has a z or y alignment reference (not NULL, not -1, a destroyed one), each reference
   inside original's subtree (swvNode_HasAncestor) is replaced by its copy (swvNode_FindCopy into
   copyRoot's subtree) and the others kept as the copy has them (swvNode_AlignmentReferenceZ / Y of copy);
   the alignment is set again with node's targets (swvNode_SetAlignmentValue, JSR-184 1.1
   Node.setAlignment). Then the same for each child, walking both child lists in step (+0x38 the first
   child, +0x34 the next). No return value (r0 is what the last call left). Called by the Node classes'
   clones with (copy, source, source, copy). Ghidra had given the recursive call a phantom fifth argument
   and four callers one too. Evidence: 0x0100f030 - 0x0100f150 (`bl 0x010119fc` / `bl 0x010119d8` on r1,
   `cmp r5, #0` / `cmnne r5, #1`, the same on r0 (`mov fp, r0` / `mov sl, r0`), `bl 0x01013ac8` / `bl
   0x0100ed84` twice, `bl 0x010119e8` before `bl 0x01011a0c`, `str r4, [sp]` / `bl 0x01020104`, `ldr r4,
   [r7, #0x38]` / `ldr r5, [r8, #0x38]`, the loop `bl 0x0100f030` / `ldr r5, [r5, #0x34]` / `ldr r4, [r4,
   #0x34]` / `cmp r4, #0`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void Node::remapAlignment(Node *copy, const Node *original, Node *copyRoot)
{
  Node *zReference = alignmentReferenceZ();
  Node *yReference = alignmentReferenceY();
  World *newZ;
  World *newY;
  int32 yTarget;
  int32 zTarget;
  Node *child;
  Node *copyChild;

  if ((zReference != NULL && zReference != (Node * ) - 1) || (yReference != NULL && yReference != (Node * ) - 1)) {
    newZ = static_cast<World *>((copy->alignmentReferenceZ()));
    newY = static_cast<World *>((copy->alignmentReferenceY()));
    if (zReference != NULL && zReference != (Node * ) - 1 && zReference->hasAncestor(original) != 0)
      newZ = zReference->findCopy(original, copyRoot);
    if (yReference != NULL && yReference != (Node * ) - 1 && yReference->hasAncestor(original) != 0)
      newY = yReference->findCopy(original, copyRoot);
    yTarget = alignmentTargetY();
    zTarget = alignmentTargetZ();
    copy->setAlignment(newZ, zTarget, newY, yTarget);
  }
  child = firstChild;
  copyChild = copy->firstChild;
  while (child != NULL) {
    child->remapAlignment(copyChild, original, copyRoot);
    copyChild = copyChild->nextSibling;
    child = child->nextSibling;
  }
}

/* ==== 0x0100F350  (file offset 0x0F350)  swvNode_AlignmentVector ===================================== */
/* GUESS: name. The vector a node is aligned to, out of the reference's matrix (4 x 4 floats, each axis
   4 consecutive words: GUESS column-major), by the target constant (JSR-184 1.1, Node.setAlignment):
   ORIGIN (0x91) the translation (words 12 - 14), X_AXIS (0x92) words 0 - 2, Y_AXIS (0x93) words 4 - 6,
   Z_AXIS (0x94) words 8 - 10; NONE (0x90) or any other value 0, 0, 0. node, the node being aligned
   (what every caller passes in r1), is not read: the body starts with `mov r1, #0`. Evidence:
   0x0100f350 - 0x0100f3c8 (`sub r3, r3, #0x90` / `cmp r3, #4` / `addls pc, pc, r3, lsl #2`). Only
   swvNode_AlignOne (the Node alignment, Node.align) calls it, for the z and the y target. */
void Node::alignmentVector(float *out, Node *node, const Matrix4 *matrix, int32 target)
{
  const Matrix4 *source;

  switch (target) {
  case 0x91:
    source = (Matrix4 *)(&matrix->m[12]);
    break;
  case 0x92:
    source = matrix;
    break;
  case 0x93:
    source = (Matrix4 *)(&matrix->m[4]);
    break;
  case 0x94:
    source = (Matrix4 *)(&matrix->m[8]);
    break;
  default:
    source = NULL;
    break;
  }
  if (source != NULL) {
    out[0] = source->m[0];
    out[1] = source->m[1];
    out[2] = source->m[2];
  }
  else {
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
  }
}

/* ==== 0x0100F950  (file offset 0x0F950)  swvNode_WorldMatrix ========================================= */
/* GUESS: name. A Node's cached node-to-world matrix (+0x40, a float transform matrix: its classification
   word at +0x80) and scale bound (+0x84): for a node with flag 0x10 (+0x3d; GUESS: a root of its own, the
   World) or no parent (+0x30) the identity (swv_Matrix4SetIdentity unless the classification word already
   says 0x3f) and 1.0; otherwise, while the transform-changed flag (+0x3d bit 3) is set, its composite
   matrix (swvTransformable_UpdateComposite, then the component block's +0x2c, swv_Matrix4Assign)
   multiplied (swv_Matrix4PreMultiply) by its parent's world matrix (itself, recursively), the bound made
   again (swv_Matrix4ScaleBound) and the flag cleared. So a root's own transform is not in its world
   matrix. Returns +0x40. Callers: swvNode_TransformTo, swvNode_WorldScale, the renderer
   (swvRenderer_CollectNode), the camera and light setters (swvGraphics3D_SetCameraValue,
   swvGraphics3D_AddLightValue) and the pick. Evidence: 0x0100f950 - 0x0100f9dc (`add r5, r4, #0x40`, `ldrb
   r0, [r0, #0x3d]` / `tst r0, #0x10` / `bne`, `ldr r1, [r4, #0x30]` / `cmp r1, #0`, `ldr r0, [r4, #0x80]`
   / `cmp r0, #0x3f` / `blne 0x01012568`, `mov r0, #0x3f800000` / `str r0, [r4, #0x84]`, `tst r0, #8` /
   `beq`, `bl 0x010183b0`, `add r1, r0, #0x2c` / `bl 0x01027acc`, `ldr r0, [r4, #0x30]` / `bl 0x0100f950`,
   `bl 0x0101749c`, `bl 0x0100fac0` / `str r0, [r4, #0x84]`, `bic r0, r0, #8`, `mov r0, r5`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases with the others of its round,
   the same. */
Matrix4 *Node::worldMatrix()
{
  Matrix4 *world = &cachedNodeToWorldMatrix;

  if ((nodeFlags & 0x10) != 0 || parent == NULL) {
    if (cachedNodeToWorldMatrix.flags != 0x3f)
      swv::matrix4SetIdentity(world);
    scaleBound = 1.0f;
  }
  else if ((nodeFlags & 8) != 0) {
    updateComposite();
    swv::matrix4Assign(world, &components->composite);
    swv::matrix4PreMultiply(world, parent->worldMatrix());
    scaleBound = swv::matrix4ScaleBound(world);
    nodeFlags &= 0xf7;
  }
  return world;
}

/* ==== 0x010108D4  (file offset 0x108D4)  swvNode_GetTransformToValue ================================= */
/* JSR-184 1.1, Node.getTransformTo(target, transform) on the node node: a matrix on the stack (0x44 bytes:
   16 floats and the flags word) made identity (swv_Matrix4ConstructIdentity), swvNode_TransformTo(node,
   target, matrix) (the node-to-target matrix; 0 when there is no path), and when there is one the matrix
   copied (swv_Matrix4Assign) into the Transform transform (its matrix at +0xc); 1 then, else 0. The binary
   also sets r1 = 0x3f for swv_Matrix4ConstructIdentity, which neither it nor swv_Matrix4SetIdentity reads
   (not an argument). Only the BREW wrapper swvNode_GetTransformTo (slot 40, the -1302 NullPointerException
   checks) calls it. Evidence: 0x010108d4 - 0x01010920 (`add r0, sp, #0x4` / `bl 0x01029620`, `bl
   0x010048e4` with r0 - r2, `beq` with r0 0, `add r0, r4, #0xc` / `bl 0x01027acc`, `mov r0, #0x1`). */
int32 Node::getTransformTo(Node *target, uint8 *transform)
{
  Matrix4 matrix;
  int32 found = 0;

  swv::matrix4ConstructIdentity(&matrix);
  if (transformTo(target, &matrix) != NULL) {
    swv::matrix4Assign((Matrix4 *)(transform + 0xc), &matrix);
    found = 1;
  }
  return found;
}

/* ==== 0x01010CC8  (file offset 0x10CC8)  swvNode_Depth =============================================== */
/* GUESS: name. A node's depth in the scene tree (0 for a root): the byte cached at +0x3c, or, when it is
   0xff (not cached, or deeper than 254), the number of its ancestors, counted up the parent links
   (+0x30). Evidence: 0x01010cc8 - 0x01010cf0 (`ldrb r0, [r0, #0x3c]`, `cmp r0, #0xff` / `bxne lr`, then
   `ldr r1, [r1, #0x30]` / `cmp r1, #0` / `addne`). swvNode_SetDepth keeps the cache. Used by
   swvNode_TransformTo (GUESS: the transform between two nodes) and the child inserts swvNode_InsertAfter /
   swvNode_InsertFirstChild. */
int32 Node::getDepth() const
{
  int32 theDepth = depth;
  const Node *ancestor;

  if (theDepth == 0xff) {
    theDepth = 0;
    for (ancestor = parent; ancestor != NULL;
         ancestor = ancestor->parent) theDepth++;
  }
  return theDepth;
}

/* ==== 0x01011994  (file offset 0x11994)  swvNode_WorldScale ========================================== */
/* GUESS: name. A Node's scale bound (+0x84; swv_Matrix4ScaleBound of its world matrix), its world matrix
   brought up to date first (swvNode_WorldMatrix; Ghidra had dropped its argument). Called by the renderer
   (swvRenderer_CollectNode), which hands it to swvRenderer_PrepareVertices. Evidence: 0x01011994 -
   0x010119a4 (`mov r4, r0` / `bl 0x0100f950`, `ldr r0, [r4, #0x84]`). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
float Node::worldScale()
{
  worldMatrix();
  return scaleBound;
}

/* ==== 0x010119D8  (file offset 0x119D8)  swvNode_AlignmentReferenceY ================================= */
/* The reference node of a node's y alignment (JSR-184 1.1, Node.getAlignmentReference(Y_AXIS)): its
   alignment block's (+0x24) +0xc, or NULL when it has no block (the 1.1 default (NONE, null)); a NULL
   reference stands for the one given to Node.align (see swvNode_AlignmentReferenceZ). Evidence:
   0x010119d8 - 0x010119e4 (`ldr r0, [r0, #0x24]`, `cmp r0, #0`, `ldrne r0, [r0, #0xc]`). The y target
   is swvNode_AlignmentTargetY (the block's +4). */
Node *Node::alignmentReferenceY() const
{
  const NodeAlignment *theAlignment = alignment;
  Node *reference;

  if (theAlignment != NULL)
    reference = theAlignment->yReference;
  else
    reference = NULL;
  return reference;
}

/* ==== 0x010119E8  (file offset 0x119E8)  swvNode_AlignmentTargetY ==================================== */
/* The target of a node's y alignment (JSR-184 1.1, Node.getAlignmentTarget(Y_AXIS)): its alignment
   block's (+0x24) +4, or NONE (0x90) when it has no block (the 1.1 default). Evidence: 0x010119e8 -
   0x010119f8 (`ldr r0, [r0, #0x24]`, `cmp r0, #0`, `moveq r0, #0x90`, `ldrne r0, [r0, #4]`). The y
   reference is swvNode_AlignmentReferenceY (+0xc). */
int32 Node::alignmentTargetY() const
{
  const NodeAlignment *theAlignment = alignment;
  int32 target;

  if (theAlignment == NULL)
    target = 0x90;
  else
    target = theAlignment->yTarget;
  return target;
}

/* ==== 0x010119FC  (file offset 0x119FC)  swvNode_AlignmentReferenceZ ================================= */
/* The reference node of a node's z alignment (JSR-184 1.1, Node.getAlignmentReference(Z_AXIS)): its
   alignment block's (+0x24) +8, or NULL when it has no block (the 1.1 default (NONE, null)). NULL
   stands for the reference given to Node.align (JSR-184 1.1, Node.setAlignment; before: read as the
   node's parent); -1 is a destroyed reference node (swvNode_ForgetAlignmentReference), which
   swvNode_AlignOne treats as an error. Evidence: 0x010119fc - 0x01011a08 (`ldr r0, [r0, #0x24]`, `cmp r0,
   #0`, `ldrne r0, [r0, #8]`). The z target is swvNode_AlignmentTargetZ (the block's +0). */
Node *Node::alignmentReferenceZ() const
{
  const NodeAlignment *theAlignment = alignment;
  Node *reference;

  if (theAlignment != NULL)
    reference = theAlignment->zReference;
  else
    reference = NULL;
  return reference;
}

/* ==== 0x01011A0C  (file offset 0x11A0C)  swvNode_AlignmentTargetZ ==================================== */
/* The target of a node's z alignment (JSR-184 1.1, Node.getAlignmentTarget(Z_AXIS)): its alignment block's
   (+0x24) first word, or NONE (0x90) when it has no block (the 1.1 default). Evidence: 0x01011a0c -
   0x01011a1c (`ldr r0, [r0, #0x24]`, `cmp r0, #0`, `moveq r0, #0x90`, `ldrne r0, [r0]`). The z reference
   is swvNode_AlignmentReferenceZ (+8); swvNode_RemapAlignment passes both to swvNode_SetAlignmentValue
   (Node.setAlignment(zRef, zTarget, yRef, yTarget)). */
int32 Node::alignmentTargetZ() const
{
  const NodeAlignment *theAlignment = alignment;
  int32 target;

  if (theAlignment == NULL)
    target = 0x90;
  else
    target = theAlignment->zTarget;
  return target;
}

/* ==== 0x01012444  (file offset 0x12444)  swvNode_IsAnimatable ======================================== */
/* GUESS: name. A Node's IsAnimatable(property), its engine vtable +0x20
   (swvObject3D_AddAnimationTrackValue, JSR-184 1.1, Object3D.addAnimationTrack, asks it): 1 for the
   properties it adds, SWV_ANIMATED_NODE (ALPHA, PICKABILITY, VISIBILITY), else its base class's answer,
   swvTransformable_IsAnimatable (1 when that is not 0). The bit is 1 << (property - 0xff), a register
   shift: 0 from 32 up. The mask is the properties JSR-184 1.1, AnimationTrack's fields give Node.
   Evidence: 0x01012444 - 0x01012470 (`sub r2, r1, #0xff` / `mov r2, r3, lsl r2`, `ldr r3, [0x01012454]` /
   `tst r2, r3`, `bl` the base at 0x01012460 with r0 and r1 as they came; Ghidra had dropped them). */
int32 Node::isAnimatable(int32 property) const
{
  uint32 shift = ((uint32)property - 0xff) & 0xff;
  int32 animatable;

  if (shift < 32 && ((uint32)1 << shift & SWV_ANIMATED_NODE) != 0)
    animatable = 1;
  else
    animatable = Transformable::isAnimatable(property) != 0;
  return animatable;
}

/* ==== 0x01012508  (file offset 0x12508)  swvNode_SameSceneGraph ====================================== */
/* GUESS: name. Whether two Nodes are in the same scene graph: 1 when both are set and share a root
   (each walked up its parents, +0x30, to the node with none), else 0. The binary tests three things,
   the other's root being the node, the other being the node's root, or the two roots equal; the first
   two are cases of the third (a root has no parent, so it is its own root), so only the third is
   written here. Callers: swvNode_AlignValue (JSR-184 1.1, Node.align: -1301 IllegalArgumentException for a
   reference in another graph) and swvGroup_PickCameraValue (JSR-184 1.1, Group.pick: -1300
   IllegalStateException for a camera with no path to the group). Evidence: 0x01012508 - 0x01012558 (`cmp
   r0, #0` / `cmpne r1, #0` / `beq`, two `ldr r2, [r2, #0x30]` loops, `cmp r3, r0` / `cmpne r1, r12` /
   `cmpne r12, r3` / `moveq r0, #1`, `mov r0, #0`). */
int32 Node::sameSceneGraph(const Node *node, const Node *other)
{
  const uint8 *nodeRoot = (const uint8 *)node;
  const uint8 *otherRoot = (const uint8 *)other;
  int32 same = 0;

  if (node != NULL && other != NULL) {
    while (*(const uint8 **)(nodeRoot + 0x30) != NULL)
      nodeRoot = (const uint8 *)(*(const uint8 **)(nodeRoot + 0x30));
    while (*(const uint8 **)(otherRoot + 0x30) != NULL)
      otherRoot = (const uint8 *)(*(const uint8 **)(otherRoot + 0x30));
    same = nodeRoot == otherRoot;
  }
  return same;
}

/* ==== 0x01013AB0  (file offset 0x13AB0)  swvNode_IsAncestorOf ======================================== */
/* GUESS: name. Whether ancestor is a proper ancestor of the Node node (its parent, its parent's parent,
   ...): 0 for a NULL node, else swvNode_HasAncestor(node, ancestor). The binary has no loop of its own: it
   tests node, swaps the two arguments and jumps into the next routine (a conditional tail jump, here a
   call; Ghidra had repeated that routine's loop here). Callers: swvGroup_AddChildValue (JSR-184 1.1,
   Group.addChild: the child must not be an ancestor of the group), swvSkinnedMesh_SetSkeleton (GUESS the
   SkinnedMesh skeleton: not an ancestor of the mesh), swvNode_TransformTo (Node.getTransformTo),
   swvNode_AlignOne (Node.align: a node aligned to its descendant). Evidence: 0x01013ab0 - 0x01013ac4 (`mov
   r2, r0`, `movs r0, r1`, `movne r1, r2` / `bne 0x01013ac8`, `moveq r0, #0` / `bx lr`). */
int32 Node::isAncestorOf(const Node *ancestor) const
{
  int32 found = 0;

  if (this != NULL)
    found = hasAncestor(ancestor);
  return found;
}

/* ==== 0x01013AC8  (file offset 0x13AC8)  swvNode_HasAncestor ========================================= */
/* GUESS: name. Whether the Node node has ancestor among its ancestors: its parents (+0x30) walked from its
   own parent to the root, 1 on meeting ancestor, else 0 (the node itself does not count).
   swvNode_IsAncestorOf jumps into it with the arguments swapped. Callers: swvSkinnedMesh_AddTransformValue
   (JSR-184 1.1, SkinnedMesh.addTransform: the bone must be the skeleton or under it),
   swvNode_RemapAlignment (the alignment references in a copied subtree), swvGraphics3D_RenderWorldValue,
   swvRenderer_RenderWorld. Evidence: 0x01013ac8 - 0x01013af4 (`ldr r0, [r0, #0x30]` / `cmp r0, #0` / `beq`
   0, `cmp r0, r1` / `ldrne r0, [r0, #0x30]`, `mov r0, #1`). */
int32 Node::hasAncestor(const Node *ancestor) const
{
  const Node *theParent = parent;
  int32 found;

  while (theParent != NULL && theParent != ancestor)
    theParent = theParent->parent;
  found = theParent != NULL;
  return found;
}

/* ==== 0x01014510  (file offset 0x14510)  swvNode_InsertAfter ========================================= */
/* GUESS: name. Links the Node node into its sibling's parent's child list right after sibling (+0x34 the
   next sibling; JSR-184 1.1, Group.addChild after the last child): its count of references (+8) up,
   swvNode_Detach, then linked in; its parent (+0x30) set, its subtree's depths (swvNode_SetDepth from the
   parent's swvNode_Depth), swvNode_MarkTransformChanged, and swvNode_InvalidateWorld (a tail jump: Ghidra
   had pasted that code in; CreateHandWrittenFunctions.java marks the jump a tail call). The old next
   sibling is kept only when not NULL (`strne`): a node's own +0x34 is left as it was otherwise (callers
   pass a node without siblings). Called by swvGroup_AddChildValue (after the last child) and
   swvNode_CopyFrom (for each child of a list, its engine +0x10 result). Evidence: 0x01014510 - 0x01014568
   (`ldr r0, [r0, #8]` / `add r0, r0, #1` / `str`, `bl 0x010261f0`, `ldr r0, [r5, #0x34]` / `strne r0, [r4,
   #0x34]` / `str r4, [r5, #0x34]`, `ldr r0, [r5, #0x30]` / `str r0, [r4, #0x30]` / `bl 0x01010cc8` / `bl
   0x01026614`, `bl 0x01023d00`, `b 0x01021d10`). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases, the same. */
void Node::insertAfter(Node *sibling)
{
  refCount = refCount + 1;
  detach();
  if (sibling->nextSibling != NULL)
    nextSibling = sibling->nextSibling;
  sibling->nextSibling = this;
  parent = sibling->parent;
  setDepth(sibling->parent->getDepth());
  markTransformChanged();
  Node::invalidateWorld(this);
}

/* ==== 0x0101456C  (file offset 0x1456C)  swvNode_InsertFirstChild ==================================== */
/* GUESS: name. Links the Node node in as parent's first child (+0x38 the first child, the old one its next
   sibling +0x34; JSR-184 1.1, Group.addChild into an empty Group, and a SkinnedMesh's skeleton): its count
   of references (+8) up, swvNode_Detach, then linked in; its parent (+0x30) set, its subtree's depths
   (swvNode_SetDepth from the parent's swvNode_Depth), swvNode_MarkTransformChanged, and
   swvNode_InvalidateWorld (a tail jump: Ghidra had pasted that code in; CreateHandWrittenFunctions.java
   marks the jump a tail call). The old next sibling is kept only when not NULL (`strne`): a node's own
   +0x34 is left as it was otherwise (callers pass a node without siblings). Called by
   swvGroup_AddChildValue (a group without children) and swvSkinnedMesh_SetSkeleton. Evidence: 0x0101456c -
   0x010145c4 (`ldr r0, [r0, #8]` / `add` / `str`, `bl 0x010261f0`, `ldr r0, [r5, #0x38]` / `strne r0, [r4,
   #0x34]` / `str r4, [r5, #0x38]` / `str r5, [r4, #0x30]`, `bl 0x01010cc8` / `bl 0x01026614`, `bl
   0x01023d00`, `b 0x01021d10`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
void Node::insertFirstChild(Node *parent)
{
  refCount = refCount + 1;
  detach();
  if (parent->firstChild != NULL)
    nextSibling = parent->firstChild;
  parent->firstChild = this;
  this->parent = parent;
  setDepth(parent->getDepth());
  markTransformChanged();
  Node::invalidateWorld(this);
}

/* ==== 0x010151F0  (file offset 0x151F0)  swvNode_ForgetAlignmentReference ============================ */
/* GUESS: name. Makes the node node forget the alignment reference reference, a node being destroyed or the
   node leaving its tracker: in node's alignment block (+0x24; nothing without one) the z reference (+8)
   and the y reference (+0xc) equal to reference are set to -1, which Node.align (swvNode_AlignOne) then
   refuses with -1300 (SWVE_ILLEGAL_STATE). -1 is not NULL, which would stand for the reference given to
   Node.align (JSR-184 1.1, Node.setAlignment): a destroyed reference does not fall back to it. JSR-184 1.1
   has no such case (a Java node cannot be freed while another refers to it): engine behaviour (GUESS).
   Called by swvAlignmentTracker_RemoveNode and swvAlignmentTracker_Clear (swv_types.h, the alignment
   reference trackers). The block is read again before the y test. No result (r0 is left the block; no
   caller reads it). Evidence: 0x010151f0 - 0x0101521c (`ldr r2, [r0, #0x24]` / `cmp r2, #0` / `bxeq lr`,
   `mvn r12, #0`, `cmp r3, r1` / `streq r12, [r2, #8]`, `ldr r0, [r0, #0x24]`, `cmp r2, r1` / `streq r12,
   [r0, #0xc]`). */
void Node::forgetAlignmentReference(const Node *reference)
{
  NodeAlignment *theAlignment = alignment;

  if (theAlignment != NULL) {
    if (theAlignment->zReference == reference)
      theAlignment->zReference = (Node *)0xffffffff;
    theAlignment = alignment;
    if (theAlignment->yReference == reference)
      theAlignment->yReference = (Node *)0xffffffff;
  }
}

/* ==== 0x01019EBC  (file offset 0x19EBC)  swvAlignment_Register ======================================= */
/* GUESS: name. Registers the aligned node node with the trackers of its two alignment references
   (swv_types.h, the alignment reference trackers): swvAlignment_RegisterReference on the tracker list
   (swvAlignment_Trackers) with the z reference (swvNode_AlignmentReferenceZ), then with the y reference
   (swvNode_AlignmentReferenceY; a tail jump, which Ghidra took in, reading r1 - r3 as more parameters).
   Only swvNode_SetAlignmentValue calls it, after storing the new alignment block. Evidence: 0x01019ebc -
   0x01019efc (`bl 0x0100f810`, `bl 0x010119fc` / `bl 0x0101ffbc`, `bl 0x010119d8`, `pop` / `b
   0x0101ffbc`, r0 the list, r1 the node, r2 the reference each time). */
void Node::register_()
{
  AlignmentTrackerList *trackers = AlignmentTrackerList::trackers();

  trackers->registerReference(this, alignmentReferenceZ());
  trackers->registerReference(this, alignmentReferenceY());
}

/* ==== 0x01019F54  (file offset 0x19F54)  swvAlignment_Unregister ===================================== */
/* GUESS: name. Takes the aligned node node out of the trackers of its alignment references (swv_types.h,
   the alignment reference trackers), when the list (the engine globals, swv_EngineState, +0x28) exists:
   for each tracker whose reference (+4) is node's y or z reference (swvNode_AlignmentReferenceY, then Z;
   both always called), swvAlignmentTracker_RemoveNode; a tracker left with no node (+0x10) is removed from
   the list (swvAlignment_RemoveTracker, the last one moved into its place, which the loop then visits) and
   destroyed (its engine vtable +0, deleting). Called by swvNode_SetAlignmentValue before it drops the old
   alignment block, and by the Node destructor (swvNode_Destroy) for a node with one. Ghidra had read a
   64-bit result of swv_EngineState and lost the destructor's arguments. Evidence: 0x01019f54 - 0x0101a00c
   (`ldr r0, [r0, #0x28]` / `popeq`, `add r6, r0, #4`, `bl 0x010119d8` / `moveq r8, #1`, `bl 0x010119fc` /
   `orrs r0, r8, r0` / `beq`, `bl 0x0101a154`, `ldr r0, [r5, #0x10]` / `bne`, `bl 0x0101a2a4` with r0 the
   list + 4 and r1 the index, `movne r1, #1` / `blxne r2`, `sub r4, r4, #1`, the count reloaded at the loop
   test). */
void Node::unregister()
{
  AlignmentTrackerList *trackers = swv::engineState()->alignmentReferenceTracker;
  AlignmentTrackerArray *list;
  AlignmentTracker *tracker;
  int32 yMatch;
  int32 zMatch;
  int32 i;

  if (trackers != NULL) {
    list = &trackers->field_04;
    for (i = 0; i < list->count; i++) {
      tracker = (((AlignmentTracker * *)list->items))[i];
      yMatch = alignmentReferenceY() == tracker->reference;
      zMatch = alignmentReferenceZ() == tracker->reference;
      if ((yMatch | zMatch) != 0) {
        tracker->removeNode(this);
        if (tracker->field_08.count == 0) {
          list->removeTracker(i);
          if (tracker != NULL) {
            /* engine virtual call, slot +0x0: the tracker's destructor (swvAlignmentTracker_Destroy),
               deleting (1) */
            delete tracker;
          }
          i--;
        }
      }
    }
  }
}

/* ==== 0x0101A1B0  (file offset 0x1A1B0)  swvAlignment_ReferenceDestroyed ============================= */
/* GUESS: name. The node node is being destroyed (the Node destructor, swvNode_Destroy): when the tracker
   list (the engine globals, swv_EngineState, +0x28) exists and has a tracker whose reference (+4) is node
   (the first; the count read once), that tracker is removed from the list (swvAlignment_RemoveTracker)
   and destroyed (its engine vtable +0, deleting; a tail jump): swvAlignmentTracker_Destroy, whose
   swvAlignmentTracker_Clear gives every node aligned to node -1 for that reference. Evidence: 0x0101a1b0
   - 0x0101a22c (`ldr r0, [r0, #0x28]` / `popeq`, `add r0, r0, #4` / `ldr r3, [r0, #8]`, `ldr r2, [r2,
   #4]` / `cmp r2, r4`, `bl 0x0101a2a4` with r1 the index, `movne r1, #1` / `bxne r2`). */
void Node::referenceDestroyed(Node *node)
{
  AlignmentTrackerList *trackers = swv::engineState()->alignmentReferenceTracker;
  AlignmentTrackerArray *list;
  AlignmentTracker *tracker;
  int32 count;
  int32 i;

  if (trackers != NULL) {
    list = &trackers->field_04;
    count = list->count;
    for (i = 0; i < count && (((AlignmentTracker * *)list->items))[i]->reference != node; i++)
      ;
    if (i < count) {
      tracker = (((AlignmentTracker * *)list->items))[i];
      list->removeTracker(i);
      if (tracker != NULL) {
        /* engine virtual call, slot +0x0: the tracker's destructor (swvAlignmentTracker_Destroy),
           deleting (1) */
        delete tracker;
      }
    }
  }
}

/* ==== 0x0101F8AC  (file offset 0x1F8AC)  swvM3G_ReadNode ============================================= */
/* M3G file format section 11.18, Node (no ObjectType of its own): reads the Node part of a record into the
   native node: the Transformable part (swvM3G_ReadTransformable); error -1202 (the file is bad) unless bit
   1 of the word at +0x40 of the object the node's +0x20 +0x28 points to is set (GUESS: the record's class
   must be a Node class); then, in the file's order, enableRendering (swvNode_SetRenderingEnableValue) and
   enablePicking (swvNode_SetPickingEnableValue) (Booleans, swvM3G_ReadBoolean), alphaFactor (a Byte,
   swvM3G_ReadByte: byte / 255, a float at +0x28), scope (+0x2c, swvM3G_ReadUInt32) and hasAlignment; with
   an alignment, zTarget and yTarget (NONE 0x90 .. Z_AXIS 0x94, swvM3G_ReadByteInRange) and zReference and
   yReference (Nodes or null, swvM3G_ReadNodeReference with 1), set by swvNode_SetAlignmentValue
   (Node.setAlignment(zRef, zTarget, yRef, yTarget)). Called for their Node part by swvM3G_ReadGroup,
   swvM3G_ReadLight, swvM3G_ReadMesh, swvM3G_ReadCamera and swvM3G_ReadSprite3D. Evidence: 0x0101f8ac -
   0x0101f98c (r0 and r1 kept for swvM3G_ReadTransformable: Ghidra had dropped them; `tst r0, #2` / `bleq`
   the error; r6, r7 the targets, r8 the first reference, `str r7, [sp]` the fifth argument). */
void Node::read(M3GRecord *stream)
{
  int32 zTarget;
  int32 yTarget;
  Node *zReference;

  Transformable::read(stream);
  if ((components->generic->flags & 2) == 0)
    swv::throwError(SWVE_BAD_FILE);
  setRenderingEnable((int32)stream->readBoolean());
  setPickingEnable((int32)stream->readBoolean());
  alphaFactor = ((float)(int32)(stream->readByte()) / 255.0f);
  scope = stream->readUInt32();
  if (stream->readBoolean() != 0) {
    zTarget = stream->readByteInRange(0x8f, 0x95);
    yTarget = stream->readByteInRange(0x8f, 0x95);
    zReference = stream->readNodeReference(1);
    setAlignment(zReference, zTarget, stream->readNodeReference(1), yTarget);
  }
}

/* ==== 0x01020104  (file offset 0x20104)  swvNode_SetAlignmentValue =================================== */
/* GUESS: name. JSR-184 1.1, Node.setAlignment(zRef, zTarget, yRef, yTarget) on the node node: error
   -1301 (IllegalArgumentException) when a reference is the node itself, or when both references are the
   same node with the same target other than NONE (0x90); the old alignment record (+0x24) dropped
   (swvAlignment_Unregister on the node, then helper_free); unless all is NONE and NULL, a new 16-byte
   record (swv_New, zeroed): +0 the z target, +4 the y target, +8 the z reference, +0xc the y reference
   (as swvNode_AlignmentTargetZ / Y and swvNode_AlignmentReferenceZ / Y read them), then
   swvAlignment_Register on the node (swv_types.h, the alignment reference trackers). The targets' range
   is checked by the callers (swv_types.h, the Node notes). Evidence: 0x01020104 - 0x010201d4 (`cmp r1,
   r0` / `cmpne r8, r4` / `bleq`, `cmp r6, r8` / `bne`, `cmp r7, #0x90` / `cmpne r5, #0x90` / `beq`,
   `cmp r7, r5` / `bleq`, `bl 0x01019f54` / `bl 0x01029910`, the `cmpeq` chain, `mov r0, #0x10` / `bl
   0x0102cc00`, `stmiane r0!, {r1, r2}` / `stmiane r0, {r1, r2}`, the four `str` through +0x24, `bl
   0x01019ebc` with r0 the node). */
void Node::setAlignment(Node *zReference, int32 zTarget, Node *yReference, int32 yTarget)
{
  NodeAlignment *theAlignment;

  if (zReference == this || yReference == this)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (zReference == yReference && zTarget != 0x90 && yTarget != 0x90 && zTarget == yTarget)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  if (alignment != NULL) {
    unregister();
    operator delete(alignment);
    alignment = NULL;
  }
  if (zReference != NULL || zTarget != 0x90 || yReference != NULL || yTarget != 0x90) {
    theAlignment = (NodeAlignment *)(operator new(0x10));
    if (theAlignment != NULL) {
      theAlignment->zTarget = 0;
      theAlignment->yTarget = 0;
      theAlignment->zReference = 0;
      theAlignment->yReference = 0;
    }
    alignment = theAlignment;
    theAlignment->zReference = zReference;
    alignment->zTarget = (uint32)zTarget;
    alignment->yReference = yReference;
    alignment->yTarget = (uint32)yTarget;
    register_();
  }
}

/* ==== 0x01021D10  (file offset 0x21D10)  swvNode_InvalidateWorld ===================================== */
/* GUESS: name. After a Node's rendering or picking flag is set: walks up the parents (+0x30) to the
   root and, when the root is a World (its +4 part's engine vtable +4, the object type, gives 22,
   SWVT_WORLD), empties the World's array at +0x90 (GUESS: its cached render list; swvArray_SetCount to 0
   items, a tail jump: Ghidra had pasted that code here). Reached by tail jumps from
   swvNode_SetPickingEnableValue and swvNode_SetRenderingEnableValue, called by swvNode_Detach. Evidence:
   0x01021d10 - 0x01021d4c (`ldr r0, [r0, #0x30]` / `bne` the loop, `ldr r1, [r4, #4]` / `add r0, r4,
   #4` / `ldr r2, [r1, #4]` / `blx r1`, `cmp r0, #0x16`, `addeq r0, r4, #0x90` / `moveq r1, #0` / `beq
   0x01023184`). */
void Node::invalidateWorld(Node *node)
{
  Node *root;
  int32 type;

  do {
    root = node;
    node = root->parent;
  } while (node != NULL);
  /* engine virtual call, slot +0x4 of the +4 part: the object type */
  type = (int32)root->getType();
  if (type == SWVT_WORLD)
    ((Array *)((uint8 *)root + 0x90))->setCount(0);
}

/* ==== 0x01021EA8  (file offset 0x21EA8)  swvNode_TransformChanged ==================================== */
/* Reached only through the engine vtables (slot +0x24 of the Node classes' tables: Group, World, Mesh,
   SkinnedMesh, MorphingMesh, Light, Camera, Sprite3D); written from its disassembly. GUESS: name. The Node
   classes' transform-changed notice: as swvTransformable_TransformChanged sets the flags byte's (+0x1c)
   bit 0 unless bit 1 is set, then, unless the node's +0x3d has bit 3 (GUESS: already marked), goes on to
   swvNode_MarkTransformChanged as a tail jump. Ghidra had no function here (before swvLight_SetModeValue;
   ghidra_scripts/CreateHandWrittenFunctions.java creates it). Evidence: 0x01021ea8 - 0x01021ec4 (`ldrb
   r1, [r0, #0x1c]` / `tst r1, #2` / `orreq r1, r1, #1` / `strbeq r1, [r0, #0x1c]`, `ldrb r1, [r0,
   #0x3d]` / `tst r1, #8` / `beq 0x01023d00`, `bx lr`). */
void Node::transformChanged()
{
  if ((flags & 2) == 0)
    flags |= 1;
  if ((nodeFlags & 8) == 0)
    markTransformChanged();
}

/* ==== 0x01022234  (file offset 0x22234)  swvNode_SetPickingEnableValue =============================== */
/* GUESS: name. The native side of Node.setPickingEnable (JSR-184 1.1): bit 1 (mask 2) of the flags byte
   +0x3d cleared for false; for true set, then the engine virtual call +0x24 on the node (for the Node
   classes 0x01021ea8) and swvNode_InvalidateWorld (a tail jump: Ghidra had pasted its code here).
   Reached by a tail jump from swvNode_SetPickingEnable (slot), called by swvM3G_ReadNode and the
   animation target code. Evidence: 0x01022234 - 0x01022274 (`ldrb r0, [r0, #0x3d]`, `biceq r0, r0, #2`
   / `strbeq` / `popeq`, `orr r0, r0, #2` / `strb`, `ldr r2, [r1, #0x24]` / `blx r1`, `b 0x01021d10`). */
void Node::setPickingEnable(int32 enable)
{
  if (enable == 0)
    nodeFlags = (uint8)(nodeFlags & ~2);
  else {
    nodeFlags = (uint8)(nodeFlags | 2);
    /* engine virtual call, slot +0x24: for the Node classes 0x01021ea8 */
    this->transformChanged();
    Node::invalidateWorld(this);
  }
}

/* ==== 0x0102277C  (file offset 0x2277C)  swvNode_SetAnimatedValue ==================================== */
/* GUESS: name. The Node's SetAnimatedValue (as swvObject3D_SetAnimatedValue; Group's, Mesh's and
   SkinnedMesh's, and the Light's, Camera's, Sprite3D's, World's and MorphingMesh's for the rest): ALPHA
   0x100 into the alpha factor +0x28 clamped to [0, 1]; PICKABILITY 0x10d and VISIBILITY 0x114 enabled when
   the value is at least 0.5 (swvNode_SetPickingEnableValue / swvNode_SetRenderingEnableValue; JSR-184 1.1,
   AnimationTrack.PICKABILITY / VISIBILITY: true at 0.5 or more); any other property to
   swvTransformable_SetAnimatedValue (a tail jump). Evidence: 0x0102277c - 0x01022828 (`cmp r1, #0x100` /
   `bl 0x0103f59c` / `blo`, `bl 0x0103f534` with 1.0 / `ldrls r6, [r4]` / `movhi r6, r7` / `str r6, [r5,
   #0x28]`, `subs ip, ip, #0xd` with 0x3f000000 / `movlo r1, #0` / `movhs r1, #1` / `bl 0x01022234`, `cmp
   r1, #0x114` / `bne 0x01022694` / `bl 0x01022bb8`). Verified against the binary under emulation (unicorn,
   callees stubbed): 6,000 cases, the same. */
void Node::setAnimated(int32 property, int32 components, const float *valuesFloats)
{
  Vec3 *values = (Vec3 *)valuesFloats;
  float alpha = 0;

  if (property == 0x100) {
    if (!(values->x < 0))
      alpha = (values->x > 1.0f) ? 1.0f : values->x;
    alphaFactor = alpha;
  }
  else if (property == 0x10d)
    setPickingEnable((values->x >= 0.5f));
  else if (property == 0x114)
    setRenderingEnable((values->x >= 0.5f));
  else
    Transformable::setAnimated(property, components, (const float *)valuesFloats);
}

/* ==== 0x01022BB8  (file offset 0x22BB8)  swvNode_SetRenderingEnableValue ============================= */
/* GUESS: name. The native side of Node.setRenderingEnable (JSR-184 1.1): bit 0 (mask 1) of the flags
   byte +0x3d cleared for false; for true set, then the engine virtual call +0x24 on the node (for the
   Node classes 0x01021ea8) and swvNode_InvalidateWorld (a tail jump: Ghidra had pasted its code here).
   Reached by a tail jump from swvNode_SetRenderingEnable (slot), called by swvM3G_ReadNode and the
   animation target code. Evidence: 0x01022bb8 - 0x01022bf8 (`ldrb r0, [r0, #0x3d]`, `biceq r0, r0, #1`
   / `strbeq` / `popeq`, `orr r0, r0, #1` / `strb`, `ldr r2, [r1, #0x24]` / `blx r1`, `b 0x01021d10`). */
void Node::setRenderingEnable(int32 enable)
{
  if (enable == 0)
    nodeFlags = (uint8)(nodeFlags & ~1);
  else {
    nodeFlags = (uint8)(nodeFlags | 1);
    /* engine virtual call, slot +0x24: for the Node classes 0x01021ea8 */
    this->transformChanged();
    Node::invalidateWorld(this);
  }
}

/* ==== 0x010230F0  (file offset 0x230F0)  swvNode_SetScopeValue ======================================= */
/* A routine Ghidra has no function for (ghidra_scripts/CreateHandWrittenFunctions.java creates it; it
   follows swvFixedMatrix_FromFloat's literal word 0x010230ec); written from its disassembly (0x010230f0 -
   0x010230f4). GUESS: name. The engine vtable +0x28 SetScope (object, scope) of the Node classes (the
   first tables of Group, World, Mesh, SkinnedMesh, MorphingMesh, Camera and Sprite3D; the Light has
   swvLight_SetScopeValue): stores the scope at the node's +0x2c (JSR-184 1.1, Node.setScope: the scope
   "is used to limit the set of nodes that are taken into account in rendering, lighting and picking";
   the Node constructor swvNode_Construct sets -1, as the spec's default). swvNode_SetScope (BREW slot 39)
   calls it. Evidence: `str r1, [r0, #0x2c]` / `bx lr`; the word at +0x28 of those tables (each an
   offset from its table's start) leads here. */
void Node::setScope(int32 scope)
{
  this->scope = scope;
}

/* ==== 0x01023D00  (file offset 0x23D00)  swvNode_MarkTransformChanged ================================ */
/* GUESS: name. Sets bit 3 of the flags byte +0x3d (the transform changed; swv_types.h, Node) on a Node
   and, recursively, on every descendant (+0x38 the first child, +0x34 the next sibling): the world
   transforms below are stale after a node is linked in or out, or its own transform changes. Callers:
   swvNode_InsertAfter, swvNode_InsertFirstChild, swvNode_Detach and swvRenderer_RenderNode (before and
   after drawing a node on its own). Evidence: 0x01023d00 - 0x01023d2c (`ldrb r1, [r0, #0x3d]` / `orr r1,
   r1, #8` / `strb`, `ldr r4, [r0, #0x38]`, `bl 0x01023d00` / `ldr r4, [r4, #0x34]` / `cmp r4, #0` /
   `bne`). Verified against the binary under emulation (unicorn, callees stubbed): 2,000 cases, the
   same. */
void Node::markTransformChanged()
{
  Node *child;

  nodeFlags = (uint8)(nodeFlags | 8);
  for (child = firstChild; child != NULL; child = child->nextSibling)
    child->markTransformChanged();
}

/* ==== 0x010261F0  (file offset 0x261F0)  swvNode_Detach ============================================== */
/* GUESS: name. Unlinks a Node from its parent (JSR-184 1.1, Group.removeChild; nothing for a node without
   one, +0x30): the root World's cache cleared first (swvNode_InvalidateWorld, while the node is still in
   the tree), the node taken out of the parent's child list (+0x38 the first child, +0x34 the next sibling;
   the search stops at the list's end), its sibling and parent cleared, its subtree marked changed
   (swvNode_MarkTransformChanged) and its depths reset (swvNode_SetDepth -1); then its count of references
   (+8) down, and at 0 the object destroyed through the +4 part's engine vtable slot 0 (deleting 1; a tail
   jump, `bxne r2`). The parent's link it held is the one swvNode_InsertAfter and swvNode_InsertFirstChild
   took (they call this first, for a node that may have a parent). Evidence: 0x010261f0 - 0x01026294 (`ldr
   r0, [r0, #0x30]` / `popeq`, `bl 0x01021d10`, `ldr r1, [r4, #0x30]` / `ldr r0, [r1, #0x38]` / `cmp r0,
   r4` / `streq r0, [r1, #0x38]`, the `ldr r1, [r0, #0x34]` / `cmp r1, r4` / `cmpne r1, #0` loop, `str r0,
   [r4, #0x34]` / `str r0, [r4, #0x30]` with 0, `bl 0x01023d00`, `mvn r1, #0` / `bl 0x01026614`, `subs r1,
   r1, #1` / `str r1, [r4, #8]` / `popne`, `add r0, r4, #4` / `cmp r0, #0` / `movne r1, #1` / `bxne r2`).
   Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void Node::detach()
{
  Node *theParent = parent;
  Node *previous;
  Node *object;

  if (theParent == NULL)
    return;
  Node::invalidateWorld(this);
  theParent = parent;
  previous = theParent->firstChild;
  if (previous == this)
    theParent->firstChild = nextSibling;
  else {
    while (previous->nextSibling != this && previous->nextSibling != NULL)
      previous = previous->nextSibling;
    previous->nextSibling = nextSibling;
  }
  nextSibling = NULL;
  parent = NULL;
  markTransformChanged();
  setDepth(-1);
  object = this;
  refCount = refCount - 1;
  if (refCount == 0 && object != NULL) {
    /* engine virtual call, slot +0x0 of the +4 part: its destructor, deleting (1); a tail jump */
    delete (RootObject *)object;
  }
}

/* ==== 0x01026614  (file offset 0x26614)  swvNode_SetDepth ============================================ */
/* GUESS: name. Caches the depths of a node and its subtree: the node's byte at +0x3c becomes
   parentDepth + 1 (0 for a root, parentDepth -1; 0xff, "not cached", once parentDepth reaches 0xff:
   swvNode_Depth then counts), then the same for each child (+0x38 the first, +0x34 the next) with the
   node's depth. Evidence: 0x01026614 - 0x0102664c (`cmp r1, #0xff` / `addlt r0, r1, #1` / `movge r0,
   #0xff` / `strb r0, [r5, #0x3c]`, the children's loop and the recursive `bl`). */
void Node::setDepth(int32 parentDepth)
{
  Node *child;

  if (parentDepth < 0xff)
    *&depth = (uint8)(parentDepth + 1);
  else
    *&depth = 0xff;
  for (child = firstChild; child != NULL; child = child->nextSibling)
    child->setDepth(*&depth);
}

/* ==== 0x01029370  (file offset 0x29370)  swvNode_Construct =========================================== */
/* GUESS: name. The Node constructor (swv_types.h, Node), the base of the Mesh, Group, Camera, Light and
   Sprite3D constructors: the Transformable part (swvTransformable_Construct), the tables 0x010026F8 at +0
   and 8 bytes on at +4; no alignment (+0x24 NULL), +0x28 1.0 (GUESS: the alpha factor, JSR-184 1.1, Node's
   default 1.0), the scope (+0x2c) -1 (the spec's default), no parent, sibling or first child (+0x30,
   +0x34, +0x38), the depth byte (+0x3c) 0, the flags byte (+0x3d) 0xb (bit 3: the transform changed;
   GUESS: bits 0 and 1 rendering and picking enabled, the spec's defaults), +0x80 0x20. Ghidra had dropped
   the argument at its five call sites. Evidence: 0x01029370 - 0x010293cc (`mov r4, r0` / `bl 0x01028a7c`,
   the literal 0x010293d0, the stores at #0x24, #0x28 (`mov r1, #0x3f800000`), #0x30, #0x2c (`mvn r1, #0`),
   #0x34, #0x38, `strb` at #0x3c and #0x3d (`mov r0, #0xb`), `mov r1, #0x20` / `str r1, [r4, #0x80]`, `mov
   r0, r4`). Returns the object (r0; the callers do not read it). Verified against the binary under
   emulation (unicorn, callees stubbed): 3,000 cases with the others of its round, the same. */
Node::Node()
{
  alignment = 0;
  alphaFactor = 1.0f;
  parent = 0;
  scope = 0xffffffff;
  nextSibling = 0;
  firstChild = 0;
  depth = 0;
  nodeFlags = 0xb;
  cachedNodeToWorldMatrix.flags = 0x20;
}

/* ==== 0x0102C1DC  (file offset 0x2C1DC)  swvNode_Destroy ============================================= */
/* GUESS: name. The Node's destructor (slot +0x0 of its engine vtable 0x010026F8; swv_types.h, Node), the
   base part of the Group, Light, Camera, Mesh and Sprite3D destructors. Its two tables stored again
   (0x010026F8 at +0, 8 bytes on at +4); a node with an alignment block (+0x24) unregistered
   (swvAlignment_Unregister); the trackers of which it is the reference told
   (swvAlignment_ReferenceDestroyed); the alignment block freed (helper_free's third entry, 0x01029910,
   NULL or not); each child (+0x38, a Group's first child) taken off it with swvNode_Detach until none is
   left (it unlinks the child and so moves +0x38 on); then the Transformable part
   (swvTransformable_Destroy, deleting 0) and, when deleting is set, the node freed (helper_free's second
   entry, 0x0102990c; a tail jump at 0x0102c248). Ghidra had dropped swvNode_Detach's argument. Evidence:
   0x0102c1dc - 0x0102c24c (`str r0, [r4]` / `add r0, r0, #8` / `str r0, [r4, #4]`, `ldr r0, [r4, #0x24]` /
   `blne 0x01019f54`, `bl 0x0101a1b0`, `ldr r0, [r4, #0x24]` / `bl 0x01029910`, `bl 0x010261f0` with r0 the
   `ldr r0, [r4, #0x38]` of the test, `bl 0x0102a898`, `cmp r5, #0` / `bne 0x0102990c`; the literal
   0x0102c250). Verified against the binary under emulation (unicorn, callees stubbed): 4,000 cases
   with the other eleven, the same. */
Node::~Node()
{
  if (alignment != NULL)
    unregister();
  Node::referenceDestroyed(this);
  operator delete(alignment);
  while (firstChild != 0)
    firstChild->detach();
}

/* ==== 0x010348B0  (file offset 0x348B0)  swvNode_Align =============================================== */
/* GUESS: name. ISwerveObject slot 42 (+0xa8) of every Node class (JSR-184 1.1, Node.align; kh_types.h
   SwerveNodeVtbl.Align): in an error frame, swvNode_AlignValue on the native node and the reference's
   native object (pNative less 4, NULL kept: the spec's null means the node itself). Returns 0, or on an
   error its result code (swv_ErrorToResult). Evidence: 0x010348b0 - 0x01034918 (`ldr r0, [r6, #4]` /
   `subne`, `movs r1, r5` / `ldrne r1, [r5, #4]` / `subne`, `bl 0x010034cc`). */
int32 api::Node_Align(ISwerveObject *po, ISwerveObject *reference)
{
  int32 result = 0;
  int32 error;
  Node *node;
  Node *other;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    node = static_cast<Node *>((RootInterface *)po->pNative);
    other = NULL;
    if (reference != NULL)
      other = static_cast<Node *>((RootInterface *)reference->pNative);
    node->align(other);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x0103491C  (file offset 0x3491C)  swvNode_GetAlphaFactor ====================================== */
/* GUESS: name. ISwerveObject slot 32 (+0x80) of every Node class (JSR-184 1.1, Node.getAlphaFactor;
   kh_types.h SwerveNodeVtbl.GetAlphaFactor): *pAlpha = the native node's (po->pNative, less 4 when not
   NULL) own alpha factor (+0x28, float bits; swvM3G_ReadNode stores byte / 255 there). Evidence:
   0x0103491c - 0x01034930 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x28]` / `str r0,
   [r1]`). */
void api::Node_GetAlphaFactor(ISwerveObject *po, uint32 *pAlpha)
{
  const Node *node = static_cast<Node *>((RootInterface *)po->pNative);
  *pAlpha = Math::floatBits(node->alphaFactor);
}

/* ==== 0x01034934  (file offset 0x34934)  swvNode_GetParent =========================================== */
/* GUESS: name. ISwerveObject slot 31 (+0x7c) of every Node class (JSR-184 1.1, Node.getParent;
   kh_types.h SwerveNodeVtbl.GetParent): in an error frame, the native node's (po->pNative, less 4 when
   not NULL) parent (+0x30; its +4 part, NULL kept) wrapped as a BREW object in *ppo (swv_WrapObject).
   Returns its result, or on an error the error's result code (swv_ErrorToResult). Evidence: 0x01034934
   - 0x0103499c (`ldr r0, [r0, #0x30]` / `addne r0, r0, #4`, `bl swv_WrapObject` with r1 ppo). */
int32 api::Node_GetParent(ISwerveObject *po, ISwerveObject **ppo)
{
  int32 result = 0;
  int32 error;
  Node *node;
  Node *theParent;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    node = static_cast<Node *>((RootInterface *)po->pNative);
    theParent = node->parent;
    result = swv_WrapObject(theParent, ppo);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x010349A0  (file offset 0x349A0)  swvNode_GetScope ============================================ */
/* JSR-184 1.1, Node.getScope: ISwerveObject slot 38 (+0x98) of every Node class (kh_types.h
   SwerveNodeVtbl): *pScope = the native node (po->pNative, +4, less 4)'s scope (+0x2c). Evidence:
   0x010349a0 - 0x010349b4 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x2c]` / `str r0,
   [r1]`). */
void api::Node_GetScope(ISwerveObject *po, int32 *pScope)
{
  const Node *node = static_cast<Node *>((RootInterface *)po->pNative);
  *pScope = node->scope;
}

/* ==== 0x010349B8  (file offset 0x349B8)  swvNode_GetTransformTo ====================================== */
/* GUESS: name. ISwerveObject slot 40 (+0xa0) of every Node class (JSR-184 1.1, Node.getTransformTo;
   kh_types.h SwerveNodeVtbl.GetTransformTo): in an error frame, the native objects (pNative less 4,
   NULL kept) of the node, of the target Node and of the Transform (error -1302, NullPointerException,
   for either NULL, as the spec), then *pResult = swvNode_GetTransformToValue(node, target, transform)
   (a byte: false when there is no path). Returns 0, or on an error its result code (swv_ErrorToResult).
   Evidence: 0x010349b8 - 0x01034a64 (the three `ldrne` / `subne`, `moveq r0, r8` / `bleq swv_Throw`
   twice, `bl 0x010108d4` / `strb r0, [sb]`). */
int32 api::Node_GetTransformTo(ISwerveObject *po, ISwerveObject *target, ISwerveObject *transform, uint8 *pResult)
{
  int32 result = 0;
  int32 error;
  Node *node;
  Node *other;
  Object3D *matrix;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    node = static_cast<Node *>((RootInterface *)po->pNative);
    other = NULL;
    if (target != NULL)
      other = static_cast<Node *>((RootInterface *)target->pNative);
    if (other == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    matrix = NULL;
    if (transform != NULL)
      matrix = static_cast<Object3D *>((RootInterface *)transform->pNative);
    if (matrix == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    *pResult = (uint8)node->getTransformTo(other, (uint8 *)matrix);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034B3C  (file offset 0x34B3C)  swvNode_IsPickingEnabled ==================================== */
/* GUESS: name. ISwerveObject slot 36 (+0x90) of every Node class (JSR-184 1.1, Node.isPickingEnabled;
   kh_types.h SwerveNodeVtbl.IsPickingEnabled): *pEnabled = the native node's (po->pNative, less 4 when
   not NULL) flag, bit 1 of the flags byte +0x3d. Evidence: 0x01034b3c - 0x01034b58 (`ldrb r0, [r0,
   #0x3d]`, `and r0, r2, r0, lsr #1` with r2 1 / `strb r0, [r1]`). */
void api::Node_IsPickingEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  const Node *node = static_cast<Node *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)((node->nodeFlags >> 1) & 1);
}

/* ==== 0x01034B5C  (file offset 0x34B5C)  swvNode_IsRenderingEnabled ================================== */
/* GUESS: name. ISwerveObject slot 34 (+0x88) of every Node class (JSR-184 1.1, Node.isRenderingEnabled;
   kh_types.h SwerveNodeVtbl.IsRenderingEnabled): *pEnabled = the native node's (po->pNative, less 4
   when not NULL) flag, bit 0 of the flags byte +0x3d. Evidence: 0x01034b5c - 0x01034b78 (`ldrb r0, [r0,
   #0x3d]`, `and r0, r0, #1` / `strb r0, [r1]`). */
void api::Node_IsRenderingEnabled(ISwerveObject *po, uint8 *pEnabled)
{
  const Node *node = static_cast<Node *>((RootInterface *)po->pNative);
  *pEnabled = (uint8)(node->nodeFlags & 1);
}

/* ==== 0x01034B78  (file offset 0x34B78)  swvNode_SetAlignment ======================================== */
/* GUESS: name. ISwerveObject slot 41 (+0xa4) of every Node class (JSR-184 1.1, Node.setAlignment(Node,
   int, Node, int); kh_types.h SwerveNodeVtbl.SetAlignment): in an error frame, the native node (pNative
   less 4), the z reference's native object (NULL kept), error -1301 (IllegalArgumentException) unless
   zTarget is NONE .. Z_AXIS (144 - 148), the y reference's native object, the same check of yTarget,
   then swvNode_SetAlignmentValue (which does the spec's other checks). Returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x01034b78 - 0x01034c34 (`sub r0, r4, #0x90` / `cmp r0,
   #4` / `blhi swv_Throw`, the same with r5, `str r5, [sp]` / `bl 0x01020104`). */
int32 api::Node_SetAlignment(ISwerveObject *po, ISwerveObject *zReference, int32 zTarget, ISwerveObject *yReference, int32 yTarget)
{
  int32 result = 0;
  int32 error;
  Node *node;
  Node *zNode;
  Node *yNode;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    node = static_cast<Node *>((RootInterface *)po->pNative);
    zNode = NULL;
    if (zReference != NULL)
      zNode = static_cast<Node *>((RootInterface *)zReference->pNative);
    if ((uint32)(zTarget - 0x90) > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    yNode = NULL;
    if (yReference != NULL)
      yNode = static_cast<Node *>((RootInterface *)yReference->pNative);
    if ((uint32)(yTarget - 0x90) > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    node->setAlignment(zNode, zTarget, yNode, yTarget);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034C3C  (file offset 0x34C3C)  swvNode_SetAlphaFactor ====================================== */
/* GUESS: name. ISwerveObject slot 33 (+0x84) of every Node class (JSR-184 1.1, Node.setAlphaFactor;
   kh_types.h SwerveNodeVtbl.SetAlphaFactor): in an error frame, the alpha checked by swv_CheckFloat
   (error -1001 for a denormal, an infinity or a NaN) and refused with error -1301
   (IllegalArgumentException, as the spec) unless 0 <= alpha <= 1: swv_fcmp_c(swv_CheckFloat(0), alpha)
   and `bhi` (!FLOAT_LE(0, alpha)), else swv_fcmp_b(swv_CheckFloat(1.0), alpha) and `bhs` (FLOAT_GE);
   then stored in the native node (+0x28). Returns 0, or on an error its result code
   (swv_ErrorToResult). Evidence: 0x01034c3c - 0x01034cd0 (`bl swv_CheckFloat` three times, `bl
   swv_fcmp_c` / `bhi`, `mov r0, #0x3f800000`, `bl swv_fcmp_b` / `bhs`, `bl swv_Throw`, `str r4, [r6,
   #0x28]`). */
int32 api::Node_SetAlphaFactor(ISwerveObject *po, float alpha)
{
  int32 result = 0;
  int32 error;
  Node *node;
  ErrorFrame frame;

  error = (int32)swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    node = static_cast<Node *>((RootInterface *)po->pNative);
    alpha = swv::checkFloat(alpha);
    if (!(0 <= alpha) ||
        !(1.0f >= alpha))
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    node->alphaFactor = alpha;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01034CD8  (file offset 0x34CD8)  swvNode_SetPickingEnable ==================================== */
/* GUESS: name. ISwerveObject slot 37 (+0x94) of every Node class (JSR-184 1.1, Node.setPickingEnable;
   kh_types.h SwerveNodeVtbl.SetPickingEnable): swvNode_SetPickingEnableValue on the native node
   (po->pNative, less 4 when not NULL) with enable != 0 (a tail jump: Ghidra had pasted its code here).
   Evidence: 0x01034cd8 - 0x01034cec (`subne r0, r0, #4`, `cmp r1, #0` / `movne r1, #1`, `b
   0x01022234`). */
void api::Node_SetPickingEnable(ISwerveObject *po, int32 enable)
{
  Node *node = static_cast<Node *>((RootInterface *)po->pNative);
  node->setPickingEnable(enable != 0);
}

/* ==== 0x01034CF0  (file offset 0x34CF0)  swvNode_SetRenderingEnable ================================== */
/* GUESS: name. ISwerveObject slot 35 (+0x8c) of every Node class (JSR-184 1.1, Node.setRenderingEnable;
   kh_types.h SwerveNodeVtbl.SetRenderingEnable): swvNode_SetRenderingEnableValue on the native node
   (po->pNative, less 4 when not NULL) with enable != 0 (a tail jump: Ghidra had pasted its code here).
   Evidence: 0x01034cf0 - 0x01034d04 (`subne r0, r0, #4`, `cmp r1, #0` / `movne r1, #1`, `b
   0x01022bb8`). */
void api::Node_SetRenderingEnable(ISwerveObject *po, int32 enable)
{
  Node *node = static_cast<Node *>((RootInterface *)po->pNative);
  node->setRenderingEnable(enable != 0);
}

/* ==== 0x01034D08  (file offset 0x34D08)  swvNode_SetScope ============================================ */
/* JSR-184 1.1, Node.setScope: ISwerveObject slot 39 (+0x9c) of every Node class (kh_types.h
   SwerveNodeVtbl): the native node (po->pNative, +4, less 4)'s engine vtable +0x28 SetScope with the
   scope (swvNode_SetScopeValue, or the Light's swvLight_SetScopeValue), a tail jump; any value is taken
   (as the spec: no exception). Ghidra had dropped the scope (r1, passed on untouched). No result (r0 is
   left as the method leaves it). Evidence: 0x01034d08 - 0x01034d20 (`ldr r0, [r0, #4]` / `subne r0, r0,
   #4`, `ldr r2, [r0]` / `ldr r3, [r2, #0x28]` / `add r2, r3, r2` / `bx r2`). */
void api::Node_SetScope(ISwerveObject *po, int32 scope)
{
  Node *node = static_cast<Node *>((RootInterface *)po->pNative);
  /* engine virtual call, slot +0x28 (a tail call): SetScope, swvNode_SetScopeValue or
     swvLight_SetScopeValue */
  node->setScope(scope);
}

}   /* namespace swv */
