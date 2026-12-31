/* keyframe_sequence.cpp - KeyframeSequence */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01004C0C  (file offset 0x04C0C)  swvKeyframeSequence_ValidCount ============================== */
/* GUESS: name. How many keyframes a KeyframeSequence's valid range holds, as JSR-184 1.1,
   KeyframeSequence.setValidRange(first, last) defines it: last - first + 1, or, when first > last (the
   range wraps past the last keyframe), keyframeCount - first + last + 1. Evidence (0x01004c0c -
   0x01004c2c): `cmp r1, r2` of +0x2c and +0x30, then `ldrgt` +0x38 / `subgt` / `addgt` or `suble`, and
   `add r0, r0, #1`. Callers: swvKeyframeSequence_BuildTangents, swvKeyframeSequence_Sample,
   swvKeyframeSequence_Prepare. */
int32 KeyframeSequence::validCount(const KeyframeSequence *sequence)
{
  if (sequence->validFirst > sequence->validLast)
    return sequence->keyframeCount - sequence->validFirst + sequence->validLast + 1;
  return sequence->validLast - sequence->validFirst + 1;
}

/* ==== 0x01004C30  (file offset 0x04C30)  swvKeyframeSequence_KeyframeWords =========================== */
/* GUESS: name. How many words a keyframe takes in a KeyframeSequence's data (+0x40): its time, then
   its components (+0x34), three times over for SPLINE (0xb2) and SQUAD (0xb3), which keep a value and
   two tangents per component. Evidence (0x01004c30 - 0x01004c48): `cmp r1, #0xb2` / `cmpne r1, #0xb3`
   / `addeq r0, r0, r0, lsl #1` / `add r0, r0, #1`. */
int32 KeyframeSequence::keyframeWords(const KeyframeSequence *sequence)
{
  int32 words = sequence->componentCount;

  if (sequence->interpolation == 0xb2 || sequence->interpolation == 0xb3)
    words *= 3;
  return words + 1;
}

/* ==== 0x01004C4C  (file offset 0x04C4C)  swvKeyframeSequence_BuildTangents =========================== */
/* GUESS: name. Builds the two tangents of each valid keyframe of the KeyframeSequence sequence for SPLINE
   (quaternions 0) or SQUAD (quaternions 1), as JSR-184 1.1, KeyframeSequence (SPLINE, SQUAD) defines them.
   The keyframes: k = validFirst .. validFirst + the valid count - 1, keyframe k % keyframeCount (the
   remainder of swv_rt_sdiv); a keyframe is its time, its componentCount components, then the two tangents
   of componentCount words each. Its neighbours are swvKeyframeSequence_PreviousValid / NextValid; at the
   first valid keyframe the previous time is moved back by the duration rounded to an int (ffix of duration
   + 0.5), at the last the next time forward by it (the wrap). factorOut = (tNext - t) / (tNext -
   tPrevious) and factorIn = (t - tPrevious) / (tNext - tPrevious) (swv_frdiv, the reverse divide): the
   spec's F-i / 2 and F+i / 2; in CONSTANT mode (0xc0) both 0 at the first and last valid keyframes (F-0 =
   F+0 = F-N-1 = F+N-1 = 0), which for SPLINE are just zeroed. SPLINE: with d = the next keyframe's
   component - the previous one's (the spec's Ti = (vi+1 - vi-1) / 2 times 2), T0i = factorOut * d, T1i =
   factorIn * d. SQUAD: stepIn = swv_QuaternionLogDifference(previous, this) and stepOut =
   swv_QuaternionLogDifference(this, next) (GUESS: log(conj(a) * b), the spec's log(qi-1^-1 qi) and
   log(qi^-1 qi+1)); per word, with sum = stepIn + stepOut (Tn times 2), ai's exponent (factorOut * sum -
   stepOut) / 2 and bi's (stepIn - factorIn * sum) / 2, the halving as two multiplies (0x4e000000 = 2^29,
   then 0x30800000 = 2^-30, as the binary does), each through swvQuaternion_Exp (GUESS: the quaternion
   exp), the two tangents set to the keyframe's quaternion and multiplied by them (swv_QuaternionMultiply,
   GUESS: q = q * r): ai = qi exp((T0i - log(qi^-1 qi+1)) / 2), bi = qi exp((log(qi-1^-1 qi) - T1i) / 2).
   Only swvKeyframeSequence_Prepare calls it. No result. Evidence: 0x01004c4c - 0x01004fb4 (`bl
   0x01004c30`, `bl 0x01004c0c`, `mov r1, #0x3f000000` / `bl 0x0103eee8` / `bl 0x0103f490`, `add r0, r7,
   r5` / `sub r0, r0, #1`; `bl 0x010001f4` / `mul r0, sb, r1` the remainder (Ghidra's extraout_r1, the
   arguments dropped); `cmp r0, #0xc0` / `cmpne r7, r0` / `moveq r5, #1`; `strgt r1, [r8], #4` / `strgt r1,
   [r6], #4`; `bl 0x01011ae0`, `bl 0x01011b4c`, `subeq sl, sl, r0` / `addeq r5, r5, r0`, `bl 0x0103f500`
   three times and `bl 0x0103f240` twice into sp + 0x54 / sp + 0x50; `bl 0x010246a0` with sp + 0x38 and sp
   + 0x28, the 4-word loop of 0x0103eee8 / 0x0103f604 / 0x0103f064 / 0x0103f030, `bl 0x0100e4e8` twice, the
   copy `str r1, [r8, r0, lsl #2]` / `str r1, [r6, r0, lsl #2]`, `bl 0x010272f4` twice; the SPLINE loop
   `ldr r1, [r5], #4` / `ldr r0, [sl], #4` / `bl 0x0103f064`). */
void KeyframeSequence::buildTangents(int32 quaternions)
{
  float stepIn[4];
  float stepOut[4];
  float exponentA[4];
  float exponentB[4];
  int32 words = KeyframeSequence::keyframeWords(this);
  int32 valid = KeyframeSequence::validCount(this);
  int32 period = static_cast<int32>((this->duration + 0.5f));
  int32 last;
  int32 k;
  int32 i;
  int32 count;
  int32 previous;
  int32 next;
  int32 endpoint;
  uint32 timePrevious;
  uint32 time;
  uint32 timeNext;
  float factorIn;
  float factorOut;
  float span;
  float difference;
  float sum;
  float *tangentA;
  float *tangentB;
  const float *componentsPrevious;
  const float *componentsNext;
  const float *components;

  last = this->validFirst + valid - 1;
  for (k = this->validFirst; k <= last; k++) {
    tangentA = (float *)((uint32 *)(((int32 *)keyframeArray.items) + words * (((uint32)k) % ((uint32)this->keyframeCount))));
    endpoint = this->repeatMode == 0xc0 && (this->validFirst == k || k == last);
    count = this->componentCount;
    tangentA += count + 1;
    tangentB = tangentA + count;
    if (quaternions == 0 && endpoint) {
      for (; count > 0; count--) {
        *tangentB++ = 0;
        *tangentA++ = 0;
      }
    }
    else {
      previous = KeyframeSequence::previousValid(this, k);
      next = KeyframeSequence::nextValid(this, k);
      if (endpoint) {
        factorIn = 0;
        factorOut = 0;
      }
      else {
        timePrevious = (uint32)((int32 *)keyframeArray.items)[words * previous];
        time = (uint32)((int32 *)keyframeArray.items)[words * (((uint32)k) % ((uint32)this->keyframeCount))];
        timeNext = (uint32)((int32 *)keyframeArray.items)[words * next];
        if (this->validFirst == k)
          timePrevious -= (uint32)period;
        else if (k == last)
          timeNext += (uint32)period;
        difference = (float)((int32)(time - timePrevious));
        span = (float)((int32)(timeNext - timePrevious));
        factorIn = (difference / span);
        factorOut = ((float)((int32)(timeNext - time)) / span);
      }
      count = this->componentCount;
      componentsPrevious = (const float *)((const uint32 *)(((int32 *)keyframeArray.items) + words * previous + 1));
      componentsNext = (const float *)((const uint32 *)(((int32 *)keyframeArray.items) + words * next + 1));
      if (quaternions == 0) {
        while (count-- > 0) {
          difference = (*componentsNext++ - *componentsPrevious++);
          *tangentA++ = (factorOut * difference);
          *tangentB++ = (factorIn * difference);
        }
      }
      else {
        components = (const float *)((const uint32 *)(((int32 *)keyframeArray.items) + words * (((uint32)k) % ((uint32)this->keyframeCount)) + 1));
        swv::quaternionLogDifference(stepIn, componentsPrevious, components);
        swv::quaternionLogDifference(stepOut, components, componentsNext);
        for (i = 0; i < 4; i++) {
          sum = (stepIn[i] + stepOut[i]);
          exponentA[i] = ((((factorOut * sum) - stepOut[i]) * 536870912.0f) * 9.313226e-10f);
          exponentB[i] = (((stepIn[i] - (factorIn * sum)) * 536870912.0f) * 9.313226e-10f);
        }
        swv::quaternionExp(exponentA);
        swv::quaternionExp(exponentB);
        for (i = 0; i < 4; i++) {
          tangentB[i] = components[i];
          tangentA[i] = components[i];
        }
        swv::quaternionMultiply(tangentA, exponentA);
        swv::quaternionMultiply(tangentB, exponentB);
      }
    }
  }
}

/* ==== 0x01007780  (file offset 0x07780)  swvKeyframeSequence_Clone =================================== */
/* GUESS: name. The KeyframeSequence's duplicate (JSR-184 1.1, Object3D.duplicate), slot +0x10 of its
   engine vtable 0x01002360: a new KeyframeSequence (swv_New_2(0x50), swvKeyframeSequence_ConstructEmpty)
   held on the cleanup stack while the Object3D part (swvObject3D_CopyFrom), the fields of swv_types.h
   SwvKeyframeSequence from interpolation (+0x1c) to keyframeCount (+0x38), the keyframes (the word array
   at +0x3c: items +0x40, count +0x44; resized and filled by its Move, engine vtable slot +8) and prepared
   (+0x4c) are copied; then taken off and returned. Ghidra had given it three phantom parameters and
   dropped the Move's count. Evidence: 0x01007780 - 0x01007860 (`mov r0, #0x50` / `bl 0x0102cbe0`, `blne
   0x01028cc8`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01006518`, the eight word copies +0x1c .. +0x38,
   `ldr r1, [r5, #0x44]` / `bl 0x01023184`, `ldr r3, [r7, #8]` / `blx ip`, the +0x4c copy, `bl 0x0100f8e8`
   / `bl 0x0101715c`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
Object3D *KeyframeSequence::clone()
{
  KeyframeSequence *copy = (KeyframeSequence *)(operator new(0x50));
  WordArray *keyframes;
  const WordArray *sourceKeyframes;

  if (copy != NULL)
    new (copy) KeyframeSequence();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  keyframes = &copy->keyframeArray;
  sourceKeyframes = &keyframeArray;
  copy->interpolation = interpolation;
  copy->repeatMode = repeatMode;
  copy->duration = duration;
  copy->durationInt = durationInt;
  copy->validFirst = validFirst;
  copy->validLast = validLast;
  copy->componentCount = componentCount;
  copy->keyframeCount = keyframeCount;
  keyframes->setCount(keyframeArray.count);
  if (sourceKeyframes->count > 0) {
    /* engine virtual call, slot +0x8: the array's Move (source items, destination items, count) */
    keyframes->move(sourceKeyframes->items, keyframes->items, sourceKeyframes->count);
  }
  copy->prepared = prepared;
  if (copy != NULL)
    swv::cleanupStack()->pop(copy);
  return copy;
}

/* ==== 0x01008398  (file offset 0x08398)  swvKeyframeSequence_Construct =============================== */
/* GUESS: name. JSR-184 1.1, the KeyframeSequence constructor, native (keyframeCount, componentCount,
   interpolation): error -1301 (IllegalArgumentException; swv_Throw, which does not return) for SLERP
   (0xb1) or SQUAD (0xb3) unless componentCount is 4 (quaternions, as the spec); the counts and the
   interpolation stored (+0x38, +0x34, +0x1c), the valid range's last keyframe (+0x30) = keyframeCount - 1;
   error -4 (GUESS: out of memory) when keyframeCount * swvKeyframeSequence_KeyframeWords, a signed 64-bit
   product (`smull`), is above 0x7fffffff (the test: 0 - (product - 0x7fffffff) < 0, with the double 0.0's
   words, ZERO_DOUBLE_*, as the 0); the keyframe array (+0x3c, its items at +0x40) sized to that many words
   (swvArray_SetCount) and, when not empty, zeroed (thunk_swv_memset, 4 bytes a word); not prepared yet
   (+0x4c = 0, swvKeyframeSequence_Prepare). The range checks of the counts and the interpolation are the
   caller's (swvKeyframeSequence_Init's, the BREW slot). Evidence: 0x01008398 - 0x0100843c (`cmp r3, #0xb1`
   / `cmpne r6, #0xb3`, `cmp r7, #4` / `blne` the error, the four `str`, `bl` 0x01004c30, `smull r12, r1,
   r0, r5`, `mvn r2, #0x80000000` / `subs` / `sbc`, `adr r2, 0x1008444` / `ldmia`, `subs` / `sbcs` / `mvnlt
   r0, #3` / `bllt`, `mul r5, r6, r5`, `movgt r2, r5, lsl #2` for the `blgt` 0x01039df0: Ghidra had dropped
   that size). */
KeyframeSequence::KeyframeSequence(int32 keyframeCount, int32 componentCount, int32 interpolation)
{
  int32 words;
  int32 total;
  uint64 product;
  uint64 zero;

  if ((interpolation == 0xb1 || interpolation == 0xb3) && componentCount != 4)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  this->keyframeCount = keyframeCount;
  this->validLast = keyframeCount - 1;
  this->componentCount = componentCount;
  this->interpolation = interpolation;
  words = KeyframeSequence::keyframeWords(this);
  product = (uint64)((uint32)words) * ((uint32)keyframeCount);
  if (words < 0)
    product -= (uint64)((uint32)keyframeCount) << 32;
  if (keyframeCount < 0)
    product -= (uint64)((uint32)words) << 32;
  product -= 0x7fffffff;
  zero = 0x0;
  product = zero - product;
  if ((int64)product < 0)
    swv::throwError(0xfffffffc);
  total = words * keyframeCount;
  keyframeArray.setCount(total);
  if (total > 0)
    memset(((int32 *)keyframeArray.items), 0, (uint32)(total << 2));
  this->prepared = 0;
}

/* ==== 0x0100EA80  (file offset 0x0EA80)  swvKeyframeSequence_New ===================================== */
/* GUESS: name. The type factory's routine for type 19, the KeyframeSequence (swvFactoryTable_RegisterTypes
   registers it; swvFactory_New(19) jumps to it): a native KeyframeSequence, swv_New_2(0x50) (r1 set to 0,
   which swv_New_2 does not read) and, when that is not NULL, its constructor
   swvKeyframeSequence_ConstructEmpty; returns it. Ghidra had typed it int. Evidence: 0x0100ea80 -
   0x0100eaa0 (`mov r1, #0` / `mov r0, #0x50` / `bl 0x0102cbe0`, `movs r4, r0` / `movne r0, r4` / `blne
   0x01028cc8`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,600 cases with the others of its round, the same. */
KeyframeSequence *KeyframeSequence::create()
{
  KeyframeSequence *object = (KeyframeSequence *)(operator new(0x50));

  if (object != NULL)
    new (object) KeyframeSequence();
  return object;
}

/* ==== 0x01010F98  (file offset 0x10F98)  swvKeyframeSequence_Sample ================================== */
/* GUESS: name. Samples the KeyframeSequence sequence at the sequence time time (float bits) into value,
   adding weight * the sampled value to each of the first count words (or the component count, if fewer;
   always 4 for SLERP / SQUAD), the weighted sum JSR-184 1.1, Object3D.animate defines; returns the time
   (float bits) the sample stays valid for, or 0 (the caller, swvAnimationTrack_Sample, turns it into the
   validity interval). Error -1300 (SWVE_ILLEGAL_STATE; swv_Throw, which does not return) for a duration
   (+0x24) not above 0; prepared first while +0x4c is 0 (swvKeyframeSequence_Prepare). The keyframe range:
   the valid keyframes validFirst .. validFirst + the valid count - 1, keyframe k at k % keyframeCount (the
   remainder of swv_rt_sdiv), firstTime and lastTime their times. In LOOP mode (0xc1) the time wraps by the
   duration (time - (float)(int)(time / duration) * duration, plus the duration when below 0); otherwise
   before firstTime it is clamped there (valid for firstTime - time), at or after the duration it becomes
   +0x28 - 1 (+0x28 the int duration), and after lastTime it is clamped there (valid for ever, 0x7f7fffff,
   the largest float). With a single valid keyframe its value is taken (valid for ever). Inside [firstTime,
   lastTime) the keyframe before the time is searched for and s = (time - its time) / (the next one's -
   its); outside it, in LOOP mode, the segment from the last to the first keyframe across the wrap (s =
   (time - lastTime, or duration - lastTime + time before firstTime) / (duration - lastTime + firstTime)),
   else the first or last keyframe. A time on a keyframe (or STEP, 0xb4) takes that keyframe's value; else
   between it and swvKeyframeSequence_NextValid: LINEAR (0xb0) v + (vNext - v) * s; SLERP (0xb1)
   swv_QuaternionSlerp(the result, q, qNext, s, 1) (GUESS: slerp); SPLINE (0xb2) the spec's Hermite form,
   (2s^3 - 3s^2 + 1) v + (3s^2 - 2s^3) vNext + (s^3 - 2s^2 + s) T0 + (s^3 - s^2) T1Next (the keyframe's
   first tangent, the next one's second: swvKeyframeSequence_BuildTangents); SQUAD (0xb3)
   swv_QuaternionSquad(the result, q, its first tangent, the next one's second tangent, qNext, s) (GUESS:
   squad); a weight other than 1.0 multiplies each word (swv_Vec4ScaleFloat, GUESS: a quaternion's scale,
   for SLERP / SQUAD). The validity, when no clamp set it (it starts at -1.0): 0, except for LINEAR, SLERP
   and STEP when value (the sum so far) equals the next keyframe's components: then that keyframe's time -
   time (plus the duration when below 0). The flag results of swv_fcmp_a / _b / _c written with common.h's
   FLOAT_LT / FLOAT_GE / FLOAT_GT / FLOAT_EQ. Callers: swvAnimationTrack_Sample (an AnimationTrack's
   sample). Evidence: 0x01010f98 - 0x010118ec (`ldr sl, [sp, #0xa8]` the weight, the fifth argument; `bl
   0x0103f534` / `blls`; `bleq 0x010266c0`; `bl 0x010001f4` / `mul r0, r8, r1` each remainder (Ghidra's
   extraout_r1, the arguments dropped); `cmp r0, #0xc1`; `bl 0x0103f250` / `bl 0x0103f490` / `bl
   0x0103f500` / `bl 0x0103f604` / `bl 0x0103f030`, `bl 0x0103f59c` / `bhs`; `bl 0x0103f534` / `blo` and
   `ldrhi` / `movhi`; `cmp r0, #0x1` / `ldreq` 0x7f7fffff; the search loop `cmp r0, r1` / `bge`, `bl
   0x0103f534` / `bhs`; `bl 0x0103f428` / `moveq r0, #0x1` the exact flag; `bl 0x0103f240`; `cmp r0, r1` /
   `ldrgt` the count; `addls pc, pc, r1, lsl #2` the interpolation switch, its four loops `mov r0, r6` /
   `cmp r0, #0x0` / `sub r6, r6, #1` / `bgt`; `bl 0x01024338` with `mov r3, #1` / `str r3, [sp]`, `bl
   0x010246f4` with `stm sp, {r2, fp}`, `bl 0x0102748c`; `bl 0x0103f59c` / `bhs` on the validity, the
   second switch, `bl 0x0103f428` / `bne` per word, `bl 0x0103f500` / `bl 0x0103f064` / `bl 0x0103eee8`).
   The binary's constant flag (`mov fp, #1` / `cmp fp, #0x0` / `beq`, always taken) is left out. */
float KeyframeSequence::sample(float time, int32 count, float *value, float weight)
{
  float rotation[4];
  float *start = value;
  uint32 theKeyframeCount;
  int32 valid;
  int32 words;
  int32 keyframe;
  int32 end;
  int32 last;
  int32 current;
  int32 next;
  int32 n;
  int32 i;
  int32 clamped = 0;
  int32 exact = 1;
  float firstTime;
  float lastTime;
  float previousTime;
  float nextTime;
  float validity;
  float s = 0;
  float numerator;
  float denominator;
  float square;
  float cube;
  float twiceCube;
  float threeSquare;
  float h1;
  float h2;
  float h3;
  float h4;
  float sum;
  const float *components;
  const float *componentsNext;
  const float *tangent;
  const float *tangentNext;

  if (!(this->duration > 0))
    swv::throwError(SWVE_ILLEGAL_STATE);
  if (this->prepared == 0)
    prepare();
  valid = KeyframeSequence::validCount(this);
  words = KeyframeSequence::keyframeWords(this);
  keyframe = this->validFirst;
  firstTime = (float)(((int32 *)keyframeArray.items)[words * keyframe]);
  end = keyframe + valid;
  theKeyframeCount = (uint32)this->keyframeCount;
  last = end - 1;
  lastTime = (float)(((int32 *)keyframeArray.items)[words * (((uint32)last) % theKeyframeCount)]);
  validity = -1.0f;
  if (this->repeatMode == 0xc1) {
    time = (time - ((float)(static_cast<int32>((time / this->duration))) * this->duration));
    if ((time < 0))
      time = (time + this->duration);
  }
  else if ((time < firstTime)) {
    validity = (firstTime - time);
    clamped = 1;
    time = firstTime;
  }
  else {
    if ((time >= this->duration))
      time = (float)(this->durationInt - 1);
    if ((time > lastTime)) {
      validity = 3.4028235e+38f;
      time = lastTime;
    }
  }
  if (valid == 1)
    validity = 3.4028235e+38f;
  else if (!clamped && !(time < firstTime) &&
           !(time >= lastTime)) {
    previousTime = (float)(((int32 *)keyframeArray.items)[words * keyframe]);
    nextTime = (float)(((int32 *)keyframeArray.items)[words * (((uint32)(keyframe + 1)) % theKeyframeCount)]);
    while (keyframe + 1 < end && (time >= nextTime)) {
      keyframe++;
      previousTime = nextTime;
      nextTime = (float)(((int32 *)keyframeArray.items)[words * (((uint32)(keyframe + 1)) % theKeyframeCount)]);
    }
    exact = (time == previousTime);
    if (!exact) {
      numerator = (time - previousTime);
      s = (numerator / (nextTime - previousTime));
    }
  }
  else if (this->repeatMode == 0xc1) {
    keyframe = last;
    if (this->interpolation != 0xb4) {
      exact = (time == lastTime);
      if (!exact) {
        denominator = ((this->duration - lastTime) + firstTime);
        if (!(time < firstTime))
          numerator = (time - lastTime);
        else
          numerator = ((this->duration - lastTime) + time);
        s = (numerator / denominator);
      }
    }
  }
  else if (!clamped)
    keyframe = last;
  n = this->componentCount > count ? count : this->componentCount;
  if (exact || this->interpolation == 0xb4) {
    current = (((uint32)keyframe) % theKeyframeCount);
    components = (const float *)((const uint32 *)(((int32 *)keyframeArray.items) + words * current + 1));
    if ((weight == 1.0f))
      for (; n > 0; n--, value++)
        *value = (*value + *components++);
    else
      for (; n > 0; n--, value++)
        *value = ((weight * *components++) + *value);
  }
  else {
    current = (((uint32)keyframe) % theKeyframeCount);
    next = KeyframeSequence::nextValid(this, keyframe);
    components = (const float *)((const uint32 *)(((int32 *)keyframeArray.items) + words * current + 1));
    componentsNext = (const float *)((const uint32 *)(((int32 *)keyframeArray.items) + words * next + 1));
    if (this->interpolation == 0xb0) {
      if ((weight == 1.0f))
        for (; n > 0; n--, value++, components++)
          *value = ((((*componentsNext++ - *components) * s) + *components) + *value);
      else
        for (; n > 0; n--, value++, components++)
          *value = (((((*componentsNext++ - *components) * s) + *components) * weight) + *value);
    }
    else if (this->interpolation == 0xb2) {
      tangent = components + this->componentCount;
      tangentNext = componentsNext + this->componentCount * 2;
      square = (s * s);
      cube = (square * s);
      twiceCube = (cube * 2.0f);
      threeSquare = (square * 3.0f);
      h1 = ((-threeSquare + 1.0f) + twiceCube);
      h2 = (-twiceCube + threeSquare);
      h3 = (((-square * 2.0f) + s) + cube);
      h4 = (cube - square);
      if ((weight == 1.0f))
        for (; n > 0; n--, value++) {
          sum = (h1 * *components++);
          sum = ((h2 * *componentsNext++) + sum);
          sum = ((h3 * *tangent++) + sum);
          *value = (((h4 * *tangentNext++) + sum) + *value);
        }
      else
        for (; n > 0; n--, value++) {
          sum = (h1 * *components++);
          sum = ((h2 * *componentsNext++) + sum);
          sum = ((h3 * *tangent++) + sum);
          *value = ((((h4 * *tangentNext++) + sum) * weight) + *value);
        }
    }
    else if (this->interpolation == 0xb1 || this->interpolation == 0xb3) {
      if (this->interpolation == 0xb1)
        swv::quaternionSlerp(rotation, components, componentsNext, s, 1);
      else
        swv::quaternionSquad(rotation, components, components + this->componentCount, componentsNext + this->componentCount * 2, componentsNext, s);
      if ((weight == 1.0f))
        for (i = 0; i < 4; i++)
          value[i] = (value[i] + rotation[i]);
      else {
        swv::vec4ScaleFloat(rotation, weight);
        for (i = 0; i < 4; i++)
          value[i] = (rotation[i] + value[i]);
      }
    }
  }
  if ((validity < 0)) {
    validity = 0;
    if (this->interpolation == 0xb0 || this->interpolation == 0xb1 ||
        this->interpolation == 0xb4) {
      n = this->componentCount > count ? count : this->componentCount;
      next = KeyframeSequence::nextValid(this, keyframe);
      componentsNext = (const float *)((const uint32 *)(((int32 *)keyframeArray.items) + words * next + 1));
      for (i = 0; i < n; i++)
        if (!(start[i] == componentsNext[i]))
          break;
      if (i >= n) {
        validity = ((float)(((int32 *)keyframeArray.items)[words * next]) - time);
        if ((validity < 0))
          validity = (validity + this->duration);
      }
    }
  }
  return validity;
}

/* ==== 0x01011AE0  (file offset 0x11AE0)  swvKeyframeSequence_PreviousValid =========================== */
/* GUESS: name. The valid keyframe before the keyframe keyframe of a KeyframeSequence: the range's
   last (validLast) before its first (validFirst), else keyframe - 1. When the range wraps (validFirst >
   validLast: validFirst .. keyframeCount - 1, then 0 .. validLast) the wrapped keyframes come numbered
   keyframeCount + i (swvKeyframeSequence_BuildTangents walks validFirst .. validFirst +
   swvKeyframeSequence_ValidCount - 1, the keyframe the remainder, swv_rt_sdiv): keyframeCount + i gives
   i - 1, keyframeCount (keyframe 0) keyframeCount - 1; the result is a keyframe's own index. Evidence:
   0x01011ae0 - 0x01011b48 (`cmp r2, r3` / `bgt`, `ldr lr, [r0, #0x38]` / `sub lr, lr, #1`, `sub r1, r1,
   r0` / `suble r0, r0, #1` / `subgt r0, r1, #1`). Only swvKeyframeSequence_BuildTangents calls it. */
int32 KeyframeSequence::previousValid(const KeyframeSequence *sequence, int32 keyframe)
{
  int32 first = sequence->validFirst;
  int32 previous;

  if (first > sequence->validLast &&
      (keyframe < first || keyframe > sequence->keyframeCount - 1)) {
    /* a wrapped range: keyframeCount + i is the keyframe i */
    if (keyframe - sequence->keyframeCount > 0)
      previous = keyframe - sequence->keyframeCount - 1;
    else
      previous = sequence->keyframeCount - 1;
  }
  else if (keyframe <= first)
    previous = sequence->validLast;
  else
    previous = keyframe - 1;
  return previous;
}

/* ==== 0x01011B4C  (file offset 0x11B4C)  swvKeyframeSequence_NextValid =============================== */
/* GUESS: name. The valid keyframe after the keyframe keyframe of a KeyframeSequence: the range's
   first (validFirst) after its last (validLast), else keyframe + 1. A wrapped range numbers its wrapped
   keyframes keyframeCount + i, as swvKeyframeSequence_PreviousValid: keyframeCount + i gives i + 1 (the
   first after the last), keyframeCount - 1 gives 0; the result is a keyframe's own index. Evidence:
   0x01011b4c - 0x01011bb0 (`cmp r2, r12` / `bgt`, `movle r0, #0` / `ldrle pc`, `sub r0, r1, r0` / `cmp
   r12, r0` / `addgt r0, r0, #1`). Called by swvKeyframeSequence_BuildTangents and
   swvKeyframeSequence_Sample. */
int32 KeyframeSequence::nextValid(const KeyframeSequence *sequence, int32 keyframe)
{
  int32 first = sequence->validFirst;
  int32 last = sequence->validLast;
  int32 next;

  if (first > last) {
    if (keyframe < first || keyframe > sequence->keyframeCount - 1) {
      /* keyframeCount + i is the keyframe i */
      if (keyframe - sequence->keyframeCount < last)
        next = keyframe - sequence->keyframeCount + 1;
      else
        next = first;
    }
    else if (keyframe >= sequence->keyframeCount - 1)
      next = 0;
    else
      next = keyframe + 1;
  }
  else if (keyframe >= last)
    next = first;
  else
    next = keyframe + 1;
  return next;
}

/* ==== 0x0101F0B4  (file offset 0x1F0B4)  swvM3G_ReadKeyframeSequence ================================= */
/* M3G file format section 11.12, KeyframeSequence (ObjectType 19): reads the record into the native
   KeyframeSequence sequence: the Object3D part (swvM3G_ReadObject3D), the interpolation (+0x1c: LINEAR
   0xb0 .. STEP 0xb4) and repeat mode (+0x20: CONSTANT 0xc0, LOOP 0xc1) (swvM3G_ReadByteInRange), the
   encoding (a Byte, above 2 -1202, the file is bad), the duration (+0x28, UInt32, below 1 -1202; +0x24 the
   same as a float, swv_fflt), validRangeFirst and validRangeLast (kept for the end), componentCount
   (+0x34: below 1 -1202, and SLERP 0xb1 / SQUAD 0xb3 need 4) and keyframeCount (+0x38, below 1 -1202);
   error -4 when the keyframes' words (swvKeyframeSequence_KeyframeWords each) pass 0x7fffffff, then the
   keyframe array (+0x3c, its data +0x40) sized (swvArray_SetCount). Each keyframe: its time (UInt32,
   swvM3G_ReadInt32; -1202 when negative) and componentCount values: encoding 0 Float32s
   (swvM3G_ReadFloat32); encodings 1 and 2 the vectorBias and vectorScale first (two engine float arrays,
   swv_New_2(0x10) / swvWordArray_Construct, kept on the engine's cleanup stack, swvCleanupStack_Push, and
   read by swvM3G_ReadFloat32Array), then Bytes (swvM3G_ReadByte) or UInt16s (swvM3G_ReadUInt16), each bias
   + scale * (value / 255 or 65535); the two arrays released at the end (swvCleanupHolder_Destroy_6). Last
   the valid range set (swvKeyframeSequence_SetValidRangeValue: KeyframeSequence.setValidRange, error -1101
   out of range; a tail jump, whose code Ghidra had pasted here). Evidence: 0x0101f0b4 - 0x0101f3d0 (r0 and
   r1 kept for swvM3G_ReadObject3D: Ghidra had dropped them; `cmp r0, #1` / `blt` and `cmp r1, #0xb1` /
   `cmpne r1, #0xb3` / `bne` / `cmp r0, #4` / `beq` past the error (Ghidra had 0xb1 alone as an error);
   `smull` / `subs` / `sbc` / `subs` / `sbcs` from the double 0.0 (0x0101f3d8) / `mvnlt r0, #3`; the bias
   at sp + 4 read first, the scale at sp; `bl 0x0103f240` (swv_frdiv: the value / the range), `bl
   0x0103f604` (swv_fmul, the scale first), `bl 0x0103eee8` (swv_fadd, the bias second); `b 0x01023af0`
   with the range from sp + 0xc / sp + 8). */
void KeyframeSequence::read(M3GRecord *stream)
{
  int32 theValidFirst;
  int32 theValidLast;
  uint32 encoding;
  int32 words;
  uint32 wordsMagnitude;
  uint32 countMagnitude;
  uint64 size;
  int32 frame;
  int32 component;
  int32 *keyframe;
  CleanupHolder<WordArray> bias;
  CleanupHolder<WordArray> scale;
  float range;
  uint32 quantised;

  Object3D::read(stream);
  this->interpolation = stream->readByteInRange(0xaf, 0xb5);
  this->repeatMode = stream->readByteInRange(0xbf, 0xc2);
  encoding = stream->readByte();
  if (encoding > 2)
    swv::throwError(SWVE_BAD_FILE);
  this->durationInt = stream->readUInt32();
  if (this->durationInt <= 0)
    swv::throwError(SWVE_BAD_FILE);
  this->duration = (float)this->durationInt;
  theValidFirst = stream->readUInt32();
  theValidLast = stream->readUInt32();
  this->componentCount = stream->readUInt32();
  if (this->componentCount < 1 ||
      ((this->interpolation == 0xb1 || this->interpolation == 0xb3) &&
       this->componentCount != 4))
    swv::throwError(SWVE_BAD_FILE);
  this->keyframeCount = stream->readUInt32();
  if (this->keyframeCount < 1)
    swv::throwError(SWVE_BAD_FILE);
  words = KeyframeSequence::keyframeWords(this);
  wordsMagnitude = words < 0 ? 0 - (uint32)words : (uint32)words;
  countMagnitude = this->keyframeCount < 0 ? 0 - (uint32)this->keyframeCount : (uint32)this->keyframeCount;
  size = (uint64)(wordsMagnitude) * (countMagnitude);
  if ((words < 0) == (this->keyframeCount < 0) && ((uint32)(size >> 32) != 0 || (uint32)size > 0x7fffffff))
    swv::throwError(-4);
  keyframeArray.setCount(words * this->keyframeCount);
  if (encoding == 0) {
    for (frame = 0; frame < this->keyframeCount; frame++) {
      keyframe = ((int32 *)keyframeArray.items) + words * frame;
      *keyframe = stream->readInt32();
      if (*keyframe < 0)
        swv::throwError(SWVE_BAD_FILE);
      for (component = 0; component < this->componentCount; component++)
        keyframe[component + 1] = Math::floatBits(stream->readFloat32());
    }
  }
  else if (encoding == 1 || encoding == 2) {
    bias = new WordArray;
    swv::cleanupStack()->push(bias);
    scale = new WordArray;
    swv::cleanupStack()->push(scale);
    stream->readFloat32Array(bias, this->componentCount);
    stream->readFloat32Array(scale, this->componentCount);
    range = (float)(encoding == 1 ? 0xff : 65535);
    for (frame = 0; frame < this->keyframeCount; frame++) {
      keyframe = ((int32 *)keyframeArray.items) + words * frame;
      *keyframe = stream->readInt32();
      if (*keyframe < 0)
        swv::throwError(SWVE_BAD_FILE);
      for (component = 0; component < this->componentCount; component++) {
        if (encoding == 1)
          quantised = stream->readByte();
        else
          quantised = stream->readUInt16();
        keyframe[component + 1] = Math::floatBits(((((float *)scale->items)[component] * ((float)(int32)quantised / range)) + ((float *)bias->items)[component]));
      }
    }
    scale.destroy();
    bias.destroy();
  }
  else
    swv::throwError(SWVE_BAD_FILE);
  KeyframeSequence::setValidRange(this, theValidFirst, theValidLast);
}

/* ==== 0x01020C44  (file offset 0x20C44)  swvKeyframeSequence_SetDurationValue ======================== */
/* JSR-184 1.1, KeyframeSequence.setDuration, native: the duration kept as an int (durationInt, +0x28) and
   as float bits (duration, +0x24, swv_fflt). Called by swvKeyframeSequence_SetDuration (slot 20), which
   refuses a duration not above 0. Evidence: 0x01020c44 - 0x01020c5c (`str r1, [r4, #0x28]`, `bl
   0x0103f500` / `str r0, [r4, #0x24]`). Verified with swvKeyframeSequence_SetValidRangeValue (see there).
   */
void KeyframeSequence::setDuration(KeyframeSequence *sequence, int32 duration)
{
  sequence->durationInt = duration;
  sequence->duration = (float)duration;
}

/* ==== 0x01021BAC  (file offset 0x21BAC)  swvKeyframeSequence_SetKeyframeValue ======================== */
/* JSR-184 1.1, KeyframeSequence.setKeyframe, native: error -1101 (IndexOutOfBoundsException; swv_Throw,
   which does not return) for an index outside 0 .. keyframeCount - 1, -1301 (IllegalArgumentException) for
   fewer than componentCount values, as the spec says; then keyframe index (of
   swvKeyframeSequence_KeyframeWords words) gets the time and each component checked by swv_CheckFloat
   (error -1001 for a denormal, infinite or NaN float); last, when the sequence is prepared (+0x4c) and the
   index is inside the valid range (first .. last, or for first > last, the wrapped range from first on and
   up to last), prepared cleared. Evidence: 0x01021bac - 0x01021c70 (`cmp r1, #0` / `ldrge r0, [r4, #0x38]`
   / `cmpge r0, r6` / `blle 0x0102f7e0`, `ldr r0, [r4, #0x34]` / `cmp r0, r7` / `blgt`, `bl 0x01004c30` /
   `mul r0, r6, r0`, `str r5, [r7]`, the `bl 0x0102ed04` / `str r0, [r1, #4]` loop, `ldr r0, [r4, #0x4c]` /
   `popeq`, `cmp r0, r1` / `bgt`, `popgt` / `poplt`, `ble` / `poplt`, `str r2, [r4, #0x4c]`). Verified with
   swvKeyframeSequence_SetValidRangeValue (see there). */
void KeyframeSequence::setKeyframe(int32 index, int32 time, int32 valueLength, const float *value)
{
  int32 *keyframe;
  int32 i;

  if (index < 0 || this->keyframeCount <= index)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  if (this->componentCount > valueLength)
    swv::throwError(SWVE_ILLEGAL_ARGUMENT);
  keyframe = ((int32 *)keyframeArray.items) + index * KeyframeSequence::keyframeWords(this);
  keyframe[0] = time;
  for (i = 0; i < this->componentCount; i++)
    keyframe[i + 1] = (int32)Math::floatBits(swv::checkFloat(value[i]));
  if (this->prepared != 0) {
    if (this->validFirst <= this->validLast) {
      if (this->validFirst <= index && index <= this->validLast)
        this->prepared = 0;
    }
    else if (this->validFirst <= index || index <= this->validLast)
      this->prepared = 0;
  }
}

/* ==== 0x01023AF0  (file offset 0x23AF0)  swvKeyframeSequence_SetValidRangeValue ====================== */
/* JSR-184 1.1, KeyframeSequence.setValidRange, native: error -1101 (IndexOutOfBoundsException; swv_Throw,
   which does not return) for a first or a last outside 0 .. keyframeCount - 1, as the spec says; then the
   range stored (validFirst +0x2c, validLast +0x30) and prepared (+0x4c) cleared. Called by
   swvKeyframeSequence_SetValidRange (slot 24) and by swvM3G_ReadKeyframeSequence. Evidence: 0x01023af0 -
   0x01023b34 (`cmp r1, #0` / `ldrge r0, [r4, #0x38]` / `cmpge r0, r5` / `ble`, `cmp r6, #0` / `cmpge r0,
   r6` / `bgt`, `bl 0x0102f7e0`, `add r4, r4, #0x28` / `stmib r4!, {r5, r6}`, `str r0, [r4, #0x1c]`).
   Verified with the five KeyframeSequence slots, swvKeyframeSequence_SetDurationValue and
   swvKeyframeSequence_SetKeyframeValue against the binary under emulation (unicorn, every callee stubbed,
   error frames entered and failed): 8,000 cases, every call, its arguments, the stores and the result the
   same, 0 mismatches. */
void KeyframeSequence::setValidRange(KeyframeSequence *sequence, int32 first, int32 last)
{
  if (first < 0 || sequence->keyframeCount <= first || last < 0 || sequence->keyframeCount <= last)
    swv::throwError(SWVE_INDEX_OUT_OF_BOUNDS);
  sequence->validFirst = first;
  sequence->validLast = last;
  sequence->prepared = 0;
}

/* ==== 0x01026190  (file offset 0x26190)  swvKeyframeSequence_GetType ================================= */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x01002390 (`sub
   r0, r0, #4` / `b`), slot +0x4 of the KeyframeSequence's second engine vtable 0x01002368 (the object's
   +4; its first, 0x01002360: the destructor swvKeyframeSequence_Destroy, slot +0x4
   swvM3G_ReadKeyframeSequence; the tables stored by swvKeyframeSequence_ConstructEmpty); written from its
   disassembly (0x01026190 - 0x01026194). GUESS: name. The KeyframeSequence's getType: returns 19
   (SWVT_KEYFRAMESEQUENCE, SwerveObjectType; the M3G ObjectType of the class, M3G file format section 12).
   object is not read. Evidence: `mov r0, #0x13` / `bx lr`. */
int32 KeyframeSequence::getType() const
{
  return SWVT_KEYFRAMESEQUENCE;
}

/* ==== 0x010266C0  (file offset 0x266C0)  swvKeyframeSequence_Prepare ================================= */
/* GUESS: name. Checks and prepares the KeyframeSequence sequence before its first sampling: the valid
   keyframes' times (signed ints) must not decrease, else error -1300 (swv_Throw, which does not return;
   SWVE_ILLEGAL_STATE: the IllegalStateException Object3D.animate throws, JSR-184 1.1,
   KeyframeSequence.setValidRange: the valid keyframes' times must be in non-decreasing order). With
   validFirst <= validLast the pairs validFirst .. validLast are checked; for a wrapped range (validFirst >
   validLast) the pairs validFirst .. keyframeCount - 1, then the last keyframe against the first (the
   wrap), then the pairs 0 .. validLast - 1 only (the binary's bound: the pair validLast - 1, validLast is
   not checked). Then -1300 when the last valid keyframe's time is after the duration (+0x24; swv_fcmp_c
   `hi`: also for a NaN duration). Marks it prepared (+0x4c = 1); for SLERP (0xb1) and SQUAD (0xb3)
   normalises each valid keyframe's quaternion (swv_QuaternionNormalize, GUESS: its normalise; keyframe i %
   keyframeCount, the remainder of swv_rt_sdiv, given the components after the time); for SPLINE (0xb2,
   quaternions 0) and SQUAD (1) builds the tangents (swvKeyframeSequence_BuildTangents). Only
   swvKeyframeSequence_Sample calls it. The flag result of swv_fcmp_c written with common.h's FLOAT_LE.
   Evidence: 0x010266c0 - 0x010268ac (`bl 0x01004c30`; `cmp r7, r0` / `bgt` the wrap; the three loops' `cmp
   r0, r1` / `movgt r0, r6` / `blgt`, their bounds `ldr r0, [r4, #0x30]` / `cmp r0, r7` / `bgt`, `ldr r0,
   [r4, #0x38]` / `sub r0, r0, #1` and `ldr r0, [r4, #0x30]` / `sub r0, r0, #1`; `bl 0x01004c0c`; `bl
   0x0103f500` / `ldr r1, [r4, #0x24]` / `bl 0x0103f59c` / `blhi`; `str r0, [r4, #0x4c]`; `bl 0x010001f4` /
   `mul r0, r5, r1` the remainder, `add r0, r0, #4` / `bl 0x01015128`; `moveq r1, #0` or `mov r1, #1` / `bl
   0x01004c4c`). */
void KeyframeSequence::prepare()
{
  int32 words = KeyframeSequence::keyframeWords(this);
  int32 valid;
  int32 i = this->validFirst;
  float lastTime;

  if (i <= this->validLast) {
    for (; i < this->validLast; i++)
      if (((int32 *)keyframeArray.items)[words * i] > ((int32 *)keyframeArray.items)[words * (i + 1)])
        swv::throwError(SWVE_ILLEGAL_STATE);
  }
  else {
    for (; i < this->keyframeCount - 1; i++)
      if (((int32 *)keyframeArray.items)[words * i] > ((int32 *)keyframeArray.items)[words * (i + 1)])
        swv::throwError(SWVE_ILLEGAL_STATE);
    if (((int32 *)keyframeArray.items)[words * (this->keyframeCount - 1)] > ((int32 *)keyframeArray.items)[0])
      swv::throwError(SWVE_ILLEGAL_STATE);
    for (i = 0; i < this->validLast - 1; i++)
      if (((int32 *)keyframeArray.items)[words * i] > ((int32 *)keyframeArray.items)[words * (i + 1)])
        swv::throwError(SWVE_ILLEGAL_STATE);
  }
  valid = KeyframeSequence::validCount(this);
  lastTime = (float)(((int32 *)keyframeArray.items)[words * this->validLast]);
  if (!(lastTime <= this->duration))
    swv::throwError(SWVE_ILLEGAL_STATE);
  this->prepared = 1;
  if (this->interpolation == 0xb1) {
    for (i = this->validFirst; i < this->validFirst + valid; i++)
      swv::quaternionNormalize((float *)(((int32 *)keyframeArray.items) + words * (((uint32)i) % ((uint32)this->keyframeCount)) + 1));
  }
  else if (this->interpolation == 0xb2)
    buildTangents(0);
  else if (this->interpolation == 0xb3) {
    for (i = this->validFirst; i < this->validFirst + valid; i++)
      swv::quaternionNormalize((float *)(((int32 *)keyframeArray.items) + words * (((uint32)i) % ((uint32)this->keyframeCount)) + 1));
    buildTangents(1);
  }
}

/* ==== 0x01028CC8  (file offset 0x28CC8)  swvKeyframeSequence_ConstructEmpty ========================== */
/* GUESS: name. The KeyframeSequence object constructor (SwvKeyframeSequence, swv_types.h;
   swvKeyframeSequence_Construct is the JSR-184 1.1 KeyframeSequence(int, int, int) native, which sizes it
   later): the Object3D part (swvObject3D_Construct), the tables 0x01002360 at +0 and 8 bytes on at +4; the
   interpolation LINEAR 0xb0, the repeat mode CONSTANT 0xc0 (the spec's default), the duration, valid range
   and counts (+0x24 .. +0x38) 0; the keyframe array (+0x3c, swvWordArray_Construct) empty and not prepared
   (+0x4c 0). Evidence: 0x01028cc8 - 0x01028d24 (`mov r4, r0` / `bl 0x01027c34`, the literal 0x01028d28,
   `mov r0, #0xb0` / `str r0, [r4, #0x1c]`, `mov r0, #0xc0` / `str r0, [r4, #0x20]`, six stores of r5 0,
   `add r0, r4, #0x3c` / `bl 0x01027cd8`, `str r5, [r4, #0x4c]`, `mov r0, r4`). Returns the object (r0; the
   callers do not read it). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases with the others of its round, the same. */
KeyframeSequence::KeyframeSequence()
{
  KeyframeSequence *sequence = (KeyframeSequence *)this;

  sequence->interpolation = 0xb0;
  sequence->repeatMode = 0xc0;
  sequence->duration = 0;
  sequence->durationInt = 0;
  sequence->validFirst = 0;
  sequence->validLast = 0;
  sequence->componentCount = 0;
  sequence->keyframeCount = 0;
  new ((WordArray *)(&sequence->keyframeArray)) WordArray();
  sequence->prepared = 0;
}

/* ==== 0x0102AC8C  (file offset 0x2AC8C)  swvKeyframeSequence_Destroy ================================= */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x01002360: the
   KeyframeSequence's destructor (swv_types.h, SwvKeyframeSequence; its tables stored by
   swvKeyframeSequence_ConstructEmpty). Its two tables stored again; its keyframes' word array (+0x3c,
   vtable 0x01001ED4: the keyframes +0x40) torn down inline (swvWordArray_Destroy's body: helper_free on
   +0x40 and, when +0x44 is -1, on +0x48; then the root table 0x0100203C); the Object3D part
   (swvObject3D_Destroy, 0) and, when deleting is set, the sequence freed (helper_free's second entry,
   0x0102990c; a tail jump at 0x0102acf8). Evidence: 0x0102ac8c - 0x0102acfc (`str r0, [r5]` / `str r0,
   [r5, #4]`, `str r0, [r5, #0x3c]`, `ldr r0, [r5, #0x40]` / `bl 0x01029908`, `cmn r0, #1` / `bleq
   0x01029908`, `str r0, [r4]`, `bl 0x01029a54`, `cmp r6, #0` / `bne 0x0102990c`; the literals 0x0102ad00 -
   0x0102ad08). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the other nine, the same. */
KeyframeSequence::~KeyframeSequence()
{
}

/* ==== 0x01032AC0  (file offset 0x32AC0)  swvKeyframeSequence_GetDuration ============================= */
/* JSR-184 1.1, KeyframeSequence.getDuration: ISwerveObject slot 19 (+0x4c) of KeyframeSequence
   (kh_types.h SwerveKeyframeSequenceVtbl): *pDuration = the native object (po->pNative, +4, less 4)'s
   duration as an int (durationInt, +0x28; swv_types.h SwvKeyframeSequence). The game calls it
   (kh_mod.c). Evidence: 0x01032ac0 - 0x01032ad4 (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0,
   #0x28]` / `str r0, [r1]`). */
void api::KeyframeSequence_GetDuration(ISwerveObject *po, int32 *pDuration)
{
  const KeyframeSequence *sequence = static_cast<const KeyframeSequence *>((const RootInterface *)po->pNative);
  *pDuration = sequence->durationInt;
}

/* ==== 0x01032AD8  (file offset 0x32AD8)  swvKeyframeSequence_GetRepeatMode =========================== */
/* JSR-184 1.1, KeyframeSequence.getRepeatMode: ISwerveObject slot 21 (+0x54) of KeyframeSequence
   (kh_types.h SwerveKeyframeSequenceVtbl): *pMode = the native object (po->pNative, +4, less 4)'s
   repeat mode (repeatMode, +0x20: CONSTANT 0xc0 or LOOP 0xc1; swv_types.h SwvKeyframeSequence).
   Evidence: 0x01032ad8 - 0x01032aec (`ldr r0, [r0, #4]` / `subne r0, r0, #4`, `ldr r0, [r0, #0x20]` /
   `str r0, [r1]`). */
void api::KeyframeSequence_GetRepeatMode(ISwerveObject *po, int32 *pMode)
{
  const KeyframeSequence *sequence = static_cast<const KeyframeSequence *>((const RootInterface *)po->pNative);
  *pMode = sequence->repeatMode;
}

/* ==== 0x01032B70  (file offset 0x32B70)  swvKeyframeSequence_Init ==================================== */
/* JSR-184 1.1, KeyframeSequence(numKeyframes, numComponents, interpolation), the constructor:
   ISwerveObject slot 18 (+0x48) of KeyframeSequence (kh_types.h SwerveKeyframeSequenceVtbl.Init): in an
   error frame, error -1301 (IllegalArgumentException; swv_Throw, which does not return) for fewer than one
   keyframe, fewer than one component, or an interpolation outside LINEAR (176) .. STEP (180), as the spec
   says (its last case, an interpolation not valid for numComponents, SLERP or SQUAD without 4 components,
   is swvKeyframeSequence_Construct's), then swvKeyframeSequence_Construct(the native sequence, the three).
   Returns 0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01032b70 - 0x01032c08 (`mov
   r7, #0` the result, `cmp r4, #1` / `bllt 0x0102f7e0`, `cmp r5, #1` / `bllt`, `sub r0, r6, #0xb0` / `cmp
   r0, #4` / `blhi`, `ldr r0, [sb, #4]` / `subne r0, r0, #4`, `bl 0x01008398`). Verified against the binary
   under emulation (see swvKeyframeSequence_SetValidRangeValue). */
int32 api::KeyframeSequence_Init(ISwerveObject *po, int32 keyframeCount, int32 componentCount, int32 interpolation)
{
  int32 result = 0;
  int32 error;
  KeyframeSequence *sequence;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    if (keyframeCount < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (componentCount < 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if ((uint32)(interpolation - 0xb0) > 4)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    sequence = static_cast<KeyframeSequence *>((RootInterface *)po->pNative);
    new ((KeyframeSequence *)sequence) KeyframeSequence(keyframeCount, componentCount, interpolation);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01032C10  (file offset 0x32C10)  swvKeyframeSequence_SetDuration ============================= */
/* JSR-184 1.1, KeyframeSequence.setDuration: ISwerveObject slot 20 (+0x50) of KeyframeSequence (kh_types.h
   SwerveKeyframeSequenceVtbl.SetDuration): in an error frame, error -1301 (IllegalArgumentException;
   swv_Throw, which does not return) for a duration not above 0, as the spec says, then
   swvKeyframeSequence_SetDurationValue(the native sequence, duration). Returns 0, or on an error its
   result code (swv_ErrorToResult). Evidence: 0x01032c10 - 0x01032c78 (`mov r5, #0` the result, `ldr r0,
   [r6, #4]` / `subne r6, r0, #4`, `cmp r4, #0` / `ldrle r0` -1301 / `blle 0x0102f7e0`, `bl 0x01020c44`).
   Verified against the binary under emulation (see swvKeyframeSequence_SetValidRangeValue). */
int32 api::KeyframeSequence_SetDuration(ISwerveObject *po, int32 duration)
{
  int32 result = 0;
  int32 error;
  KeyframeSequence *sequence;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sequence = static_cast<KeyframeSequence *>((RootInterface *)po->pNative);
    if (duration <= 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    KeyframeSequence::setDuration(sequence, duration);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01032C84  (file offset 0x32C84)  swvKeyframeSequence_SetKeyframe ============================= */
/* JSR-184 1.1, KeyframeSequence.setKeyframe(index, time, value): ISwerveObject slot 23 (+0x5c) of
   KeyframeSequence (kh_types.h SwerveKeyframeSequenceVtbl.SetKeyframe; value comes as its length and its
   float bits): in an error frame, error -1301 (IllegalArgumentException; swv_Throw, which does not return)
   for a negative time, -1302 (NullPointerException) for a NULL value, then
   swvKeyframeSequence_SetKeyframeValue(the native sequence, index, time, valueLength, value), which checks
   the index and the length. Returns 0, or on an error its result code (swv_ErrorToResult). Evidence:
   0x01032c84 - 0x01032d14 (`mov r6, #0` the result, `ldr r5, [sp, #0xa8]` value, `ldr r0, [r8, #4]` /
   `subne r8, r0, #4`, `cmp r4, #0` / `ldrlt r0` -1301 / `bllt 0x0102f7e0`, `cmp r5, #0` / `ldreq r0` -1302
   / `bleq`, `str r5, [sp]`, `bl 0x01021bac`). Verified against the binary under emulation (see
   swvKeyframeSequence_SetValidRangeValue). */
int32 api::KeyframeSequence_SetKeyframe(ISwerveObject *po, int32 index, int32 time, int32 valueLength, const float *value)
{
  int32 result = 0;
  int32 error;
  KeyframeSequence *sequence;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sequence = static_cast<KeyframeSequence *>((RootInterface *)po->pNative);
    if (time < 0)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    if (value == NULL)
      swv::throwError(SWVE_NULL_POINTER);
    ((KeyframeSequence *)sequence)->setKeyframe(index, time, valueLength, value);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01032D20  (file offset 0x32D20)  swvKeyframeSequence_SetRepeatMode =========================== */
/* JSR-184 1.1, KeyframeSequence.setRepeatMode: ISwerveObject slot 22 (+0x58) of KeyframeSequence
   (kh_types.h SwerveKeyframeSequenceVtbl.SetRepeatMode): in an error frame, error -1301
   (IllegalArgumentException; swv_Throw, which does not return) for a mode other than CONSTANT (192) and
   LOOP (193), as the spec says, then the mode stored in the native sequence (repeatMode, +0x20). Returns
   0, or on an error its result code (swv_ErrorToResult). Evidence: 0x01032d20 - 0x01032d88 (`mov r5, #0`
   the result, `ldr r0, [r6, #4]` / `subne r6, r0, #4`, `sub r0, r4, #0xc0` / `cmp r0, #1` / `ldrhi r0`
   -1301 / `blhi 0x0102f7e0`, `str r4, [r6, #0x20]`). Verified against the binary under emulation (see
   swvKeyframeSequence_SetValidRangeValue). */
int32 api::KeyframeSequence_SetRepeatMode(ISwerveObject *po, int32 mode)
{
  int32 result = 0;
  int32 error;
  KeyframeSequence *sequence;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sequence = static_cast<KeyframeSequence *>((RootInterface *)po->pNative);
    if ((uint32)(mode - 0xc0) > 1)
      swv::throwError(SWVE_ILLEGAL_ARGUMENT);
    sequence->repeatMode = mode;
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

/* ==== 0x01032D90  (file offset 0x32D90)  swvKeyframeSequence_SetValidRange =========================== */
/* JSR-184 1.1, KeyframeSequence.setValidRange: ISwerveObject slot 24 (+0x60) of KeyframeSequence
   (kh_types.h SwerveKeyframeSequenceVtbl.SetValidRange): in an error frame,
   swvKeyframeSequence_SetValidRangeValue(the native sequence, first, last), which checks them. Returns 0,
   or on an error its result code (swv_ErrorToResult). Evidence: 0x01032d90 - 0x01032e00 (`mov r4, #0` the
   result, `ldr r0, [r7, #4]` / `subne r0, r0, #4`, `bl 0x01023af0`, `bl 0x0103976c` / `mov r4, r0`).
   Verified against the binary under emulation (see swvKeyframeSequence_SetValidRangeValue). */
int32 api::KeyframeSequence_SetValidRange(ISwerveObject *po, int32 first, int32 last)
{
  int32 result = 0;
  int32 error;
  KeyframeSequence *sequence;
  ErrorFrame frame;

  error = swv_setjmp(swv::tryPush(&frame)->env);
  if (error == 0) {
    swv::tryArm(&frame);
    sequence = static_cast<KeyframeSequence *>((RootInterface *)po->pNative);
    KeyframeSequence::setValidRange(sequence, first, last);
    swv::tryPop();
  }
  else
    result = (int32)swv::errorToResult(error);
  return result;
}

}   /* namespace swv */
