/* procedural_image.cpp - ProceduralImage */
#include "swv21brew.hpp"

namespace swv {

/* ==== 0x01006750  (file offset 0x06750)  swvProceduralImage_CopyFrom ================================= */
/* GUESS: name. Makes a procedural image a copy of source (the duplicate's copy, JSR-184 1.1
   Object3D.duplicate; the class is Swerve's own): the Image2D part (swvImage2D_CopyFrom), the words +0x54
   .. +0x6c (the log2 width and height, then the other parameters; the random generator at +0x48 is not
   copied), the four array holders (swvProceduralImageArray_CopyFrom), the blocks at +0xe0 (0x40 bytes),
   +0x120 (0x40) and +0x160 (0x30) by thunk_swv_memcpy; then +0x190 cleared and the fill due (+0x194 = 1),
   so the copy fills itself again. Returns image. Called by the procedural image's duplicate
   (swvProceduralImage_Clone). Ghidra had dropped the arguments of the first call (restored). Evidence:
   0x01006750 - 0x0100680c (`bl 0x01006438`, the seven word copies, four `bl 0x010064c4`, three `bl
   0x01039dec` with 0x40, 0x40, 0x30, `str r0, [r4, #0x190]` with 0, `str r0, [r4, #0x194]` with 1, `mov
   r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same.
   */
ProceduralImage *ProceduralImage::copyFrom(ProceduralImage *source)
{
  Image2D::copyFrom(source);
  field_54 = source->field_54;
  field_58 = source->field_58;
  field_5c = source->field_5c;
  field_60 = source->field_60;
  field_64 = source->field_64;
  field_68 = source->field_68;
  field_6c = source->field_6c;
  ((ProceduralImageArray *)(&field_70[0]))->copyFrom(&source->field_70[0]);
  ((ProceduralImageArray *)(&field_70[1]))->copyFrom(&source->field_70[1]);
  ((ProceduralImageArray *)(&field_70[2]))->copyFrom(&source->field_70[2]);
  ((ProceduralImageArray *)(&field_70[3]))->copyFrom(&source->field_70[3]);
  memcpy((uint8 *)this + 0xe0, (uint8 *)source + 0xe0, 0x40);
  memcpy((uint8 *)this + 0x120, (uint8 *)source + 0x120, 0x40);
  memcpy(&field_160, &source->field_160, 0x30);
  field_190 = 0;
  field_194 = 1;
  return this;
}

/* ==== 0x0100732C  (file offset 0x0732C)  swvProceduralImage_Clone ==================================== */
/* GUESS: name. The procedural image's duplicate (JSR-184 1.1, Object3D.duplicate; the class is Swerve's
   own), slot +0x10 of its engine vtable 0x0100206C. Made as swvProceduralImage_New makes one
   (swv_New_2(0x198), swvProceduralImage_Construct, swvProceduralImage_SetDefaultCurves, held by a cleanup
   holder and handed out by it: swvCleanupHolder_Release_4 / swvCleanupHolder_Destroy_4), then held again
   while swvProceduralImage_CopyFrom fills it, and released from that holder as the result. Ghidra had it
   return r0:r1 and take two phantom parameters (the holders' stack words). Evidence: 0x0100732c -
   0x010073c4 (`push {r1, r2, r3, ...}`, `mov r0, #0x198` / `bl 0x0102cbe0` / `blne 0x01028464`, `str r4,
   [sp, #4]`, `bl 0x0100f8e8` / `bl 0x0101807c`, `bl 0x01008074`, `add r0, sp, #4` / `bl 0x010386fc` / `bl
   0x0102ba94`, `str r4, [sp, #8]`, the push again, `bl 0x01006750`, `add r0, sp, #8` / `bl 0x010386fc` /
   `bl 0x0102ba94`, `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed):
   3,000 cases, the same. */
Object3D *ProceduralImage::clone()
{
  CleanupHolder<ProceduralImage> made((ProceduralImage *)(operator new(0x198)));
  CleanupHolder<ProceduralImage> copy;
  ProceduralImage *result;

  if (made != NULL)
    new (made) ProceduralImage();
  if (made != NULL)
    swv::cleanupStack()->push(made);
  made->setDefaultCurves();
  copy = (ProceduralImage *)(made.release());
  made.destroy();
  if (copy != NULL)
    swv::cleanupStack()->push(copy);
  copy->copyFrom(this);
  result = (ProceduralImage *)(copy.release());
  copy.destroy();
  return result;
}

/* ==== 0x01008074  (file offset 0x08074)  swvProceduralImage_SetDefaultCurves ========================= */
/* GUESS: name. Gives the procedural image's entry arrays 2 and 3 (+0xd8 / +0xdc: the arrays at +0xa0 and
   +0xb8) their default two points through swvProceduralImage_SetPoint (image, array, index, two floats,
   which it turns into 16.16 and stores, marking the image changed at +0x194): index 0 (0.0, 0.0) and index
   1 (1.0, 1.0) each (GUESS: identity ramps). Ghidra had given it three parameters it does not read, and
   its first call a sixth argument. Evidence: 0x01008074 - 0x010080e0 (four `mov r1, #2` / `#3`, `mov r2,
   #0` / `#1`, `mov r3` and `str [sp]` 0 or 0x3f800000, `mov r0, r4` / `bl 0x01013214`). Verified against
   the binary under emulation (unicorn, callees stubbed): 1,500 cases with the others of its round, the
   same. */
void ProceduralImage::setDefaultCurves()
{
  setPoint(2, 0, 0.0f, 0.0f);
  setPoint(2, 1, 1.0f, 1.0f);
  setPoint(3, 0, 0.0f, 0.0f);
  setPoint(3, 1, 1.0f, 1.0f);
}

/* ==== 0x0100E798  (file offset 0x0E798)  swvProceduralImage_New ====================================== */
/* GUESS: name. The type factory's routine for type 23, the procedural image
   (swvFactoryTable_RegisterExtraTypes registers it; swvFactory_New(23) jumps to it): swv_New_2(0x198) (r1
   set to 0, which swv_New_2 does not read); when that gives one, its constructor
   (swvProceduralImage_Construct) and a push on the engine's cleanup stack (swvCleanupStack_Push on
   swv_CleanupStack) while it is set up; then its default curves (swvProceduralImage_SetDefaultCurves, NULL
   too) and, with an image, the cleanup stack popped again (swv_CleanupPop); returns it (NULL without
   memory). Ghidra had typed it int. Evidence: 0x0100e798 - 0x0100e7e8 (`mov r0, #0x198` / `bl 0x0102cbe0`,
   `movs r4, r0` / `blne 0x01028464`, `cmp r4, #0` / `beq`, `bl 0x0100f8e8` / `mov r1, r4` / `bl
   0x0101807c`, `mov r0, r4` / `bl 0x01008074`, `mov r0, #0` / `cmp r4, #0` / `popeq`, `bl 0x010171a0`,
   `mov r0, r4`). Verified against the binary under emulation (unicorn, callees stubbed): 1,500 cases
   with the others of its round, the same. */
ProceduralImage *ProceduralImage::create()
{
  ProceduralImage *image = new ProceduralImage;

  swv::cleanupStack()->push(image);
  image->setDefaultCurves();
  if (image == NULL)
    return NULL;
  swv::cleanupPop(image);
  return image;
}

/* ==== 0x0100F71C  (file offset 0x0F71C)  swvProceduralImage_Height =================================== */
/* GUESS: name. The ProceduralImage's engine vtable +0x28 (its first table 0x0100206C; Image2D's and
   DepthImage's is swvImage2D_Height; nothing calls it directly): swvProceduralImage_Generate (the image
   filled when due) on the image first (Ghidra had dropped the argument: r0 is the image, kept in r4), then
   the height (swvImage2D_Height, a tail jump in the binary: 0x0100f730). Evidence: 0x0100f71c -
   0x0100f730. */
int32 ProceduralImage::getHeight() const
{
  const_cast<ProceduralImage *>(this)->generate();
  return Image2D::getHeight();
}

/* ==== 0x01011968  (file offset 0x11968)  swvProceduralImage_Width ==================================== */
/* GUESS: name. The ProceduralImage's engine vtable +0x24 (its first table 0x0100206C; Image2D's and
   DepthImage's is swvImage2D_Width): swvProceduralImage_Generate (the image filled when due) on the image
   first (Ghidra had dropped the argument), then the width (swvImage2D_Width, a tail jump in the binary:
   0x0101197c). Evidence: 0x01011968 - 0x0101197c. */
int32 ProceduralImage::getWidth() const
{
  const_cast<ProceduralImage *>(this)->generate();
  return Image2D::getWidth();
}

/* ==== 0x01011BE4  (file offset 0x11BE4)  swvProceduralImage_Indices ================================== */
/* GUESS: name. The ProceduralImage's engine vtable +0x30 (its first table 0x0100206C; Image2D's and
   DepthImage's is swvImage2D_Indices; nothing calls it directly): swvProceduralImage_Generate (the image
   filled when due) on the image first (Ghidra had dropped the argument: r0 is the image, kept in r4), then
   swvImage2D_Indices (a tail jump in the binary: 0x01011bf8). Evidence: 0x01011be4 - 0x01011bf8. */
uint8 *ProceduralImage::indices() const
{
  const_cast<ProceduralImage *>(this)->generate();
  return Image2D::indices();
}

/* ==== 0x01013214  (file offset 0x13214)  swvProceduralImage_SetPoint ================================= */
/* GUESS: name. Inserts the point (x, y), floats made 16.16 (times 65536.0, + 0.5, swv_ffix), at index into
   curve curve of the procedural image (its table of the four holders at +0xd0, the holder's +8 point
   array; swvDoublewordArray_Insert, through a stack pair), then marks the fill due (+0x194 1). Its caller
   is swvProceduralImage_Construct (each curve's default ends (0, 0) and (1.0, 1.0)). Returns nothing.
   Evidence: 0x01013214 - 0x01013288 (`ldr r6, [pc, #0x5c]` 65536.0, `ldr r5, [sp, #0x28]` y, two `bl
   0x0103f604` / `bl 0x0103eee8` / `bl 0x0103f490` into sp + 4 / sp + 8, `add r0, r4, sb, lsl #2` / `ldr
   r0, [r0, #0xd0]` / `add r0, r0, #8` / `bl 0x01013290`, `str r0, [r4, #0x194]` 1). Verified against the
   binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void ProceduralImage::setPoint(int32 curve, int32 index, float x, float y)
{
  float scale = 65536.0f;
  int32 point[2];

  point[0] = static_cast<int32>(((x * scale) + 0.5f));
  point[1] = static_cast<int32>(((y * scale) + 0.5f));
  ((DoublewordArray *)(((uint8 **)(&field_d0))[curve] + 8))->insert(index, (const uint32 *)point);
  field_194 = 1;
}

/* ==== 0x01018460  (file offset 0x18460)  swvProceduralImage_Generate ================================= */
/* GUESS: name. Fills the procedural image (swv_types.h, Image2D) when its fill is due (+0x194) and it is
   not frozen (+0x190 clear); its callers: the ProceduralImage's width, height and pixels
   (swvProceduralImage_Width / _Height / _Indices) and its reader swvM3G_ReadProceduralImage. With a size
   (log2 +0x54 / +0x58) above 0 it: makes a work grid of 1 << (+0x54 + +0x58) 16.16 words (a fixed array,
   swv_New_2 and its constructors inline, vtable 0x01001EFC, on the cleanup stack: swv_CleanupStack /
   swvCleanupStack_Push); resets the generator (+0x50 from the seed +0x4c); sizes the image 1 << +0x54 by 1
   << +0x58 (swvImage2D_Resize) when it differs; and fills the grid with a midpoint-displacement fractal
   (GUESS: the square step of Fournier, Fussell and Carpenter, 1982): the edges of the longer side zeroed
   first, then each square level's two edge midpoints and centre the mean of their corners (wrapping) plus
   three noise values (swvRandom_Next, less their mean: times 0x5555, a third), the noise's amplitude (1.0)
   halved each level finer than the larger size >> +0x5c and the coarser levels plain noise; the largest
   |value| makes the scale 0.49 / it (0x7d710000, swv_SafeDivide64). Then, for each pixel, 16 features into
   values[] (16.16; those its weight mask uses): 0 / 1 the position over the size, 2 / 3 the position
   warped by the curves +0x70 / +0x88 (swvProceduralImageArray_Evaluate), 4 / 5 the sample point the noise
   moves by the turbulence (+0x60), 6 / 7 the place in its cell (1 << +0x68 by 1 << +0x6c; the pattern
   +0x64: 2 bricks, 3 a checkerboard turned in odd cells, 4 offset cells split in three, times 0xd79 for
   the y, 5 rings, else plain cells), 8 the distance from the cell's centre (swv_FixedSqrt, times 0xb505: 1
   / sqrt 2), 9 the cell distance (the larger of |dx| and |dy|, swv_abs; the ring's fraction; for 4, times
   0x1746 past a slope), 10 the angle (swv_FixedAtan2, times 0x28be: a fraction of a turn), 11 / 12 / 13
   the scaled noise at the cell, the sample point and its mirror, 14 / 15 a hash (swvRandom_Hash) of the
   cell's and the pixel's noise. Features 0 - 13 weighted by +0xe0[] and +0x120[] (over the sums of their
   |weight|, swv_FixedReciprocal) and shaped by the curves +0xa0 / +0xb8
   (swvProceduralImageArray_EvaluateClamped) give two factors, 14 and 15 added after, clamped to 0 .. 1.0;
   the first blends each colour pair (swv_ColourScale, swv_ColourAdd: +0x16c to +0x160, +0x184 to +0x178),
   the second the two results (swv_ColourSubtract), stored as RGB565 (swv_ColourToRGB565) bottom row first
   into the pixels (+0x20 + +0x30). Last the grid off the cleanup stack (swvCleanupStack_Pop) and destroyed
   (its engine vtable +0, swvFixedArray_Destroy, deleting). Clears the fill due either way. Returns
   nothing. Evidence: 0x01018460 - 0x01019568 (`ldr r0, [r0, #0x194]` / `beq`, `ldr r0, [r4, #0x190]` /
   `bne`, `lsl r0, r6, r0` / `bl 0x0102cbe0`, the three vtable stores, `bl 0x0100f8e8` / `bl 0x0101807c`,
   `bl 0x01023174`, `bl 0x01023184`, the loops 0x010185c8 and 0x0101860c, the levels 0x01018678 -
   0x01018900 with three `bl 0x010181b4` and `bl 0x01000028` with 0x5555, `bl 0x0102ed54` with 0x7d710000,
   `bl 0x010272c0` twice, the weight sums `bl 0x0102edb4` / `bl 0x0102f080`, `ldr r0, [0x0101928c]`
   (0x4fc0), `addls pc, pc, r0, lsl #2` on +0x64, the mask tests 0x4000, 0x800, 0x100, 0x400, 0x8000,
   0x1000, 0x2000, the two weighted loops, `bl 0x010268b4` twice, the clamps, `bl 0x0100efe4` / `bl
   0x0102793c` / `bl 0x01010008` / `strh r0, [r1]`, `bl 0x0101715c` / `blxne r2`, `str r7, [r4, #0x194]`).
   Verified against the binary under emulation (unicorn, callees stubbed): 4,500 cases, the same. */
void ProceduralImage::generate()
{
  FixedArray *grid;
  int32 *items;
  uint16 *pixels;
  int32 values[16];
  int32 rangeA[3];
  int32 rangeB[3];
  int32 colourA[3];
  int32 colourB[3];
  int64 product;
  int32 count;
  int32 theWidth;
  int32 theHeight;
  int32 limit;
  int32 amplitude;
  int32 peak;
  int32 scale;
  int32 step;
  int32 rows;
  int32 half;
  int32 x;
  int32 y;
  int32 nextX;
  int32 row;
  int32 middleRow;
  int32 nextRow;
  int32 a;
  int32 b;
  int32 c;
  int32 mean;
  int32 cellWidth;
  int32 cellHeight;
  int32 sum0;
  int32 sum1;
  int32 inverse0;
  int32 inverse1;
  int32 total0;
  int32 total1;
  uint32 mask;
  int32 inverseCellWidth;
  int32 inverseCellHeight;
  int32 inverseWidth;
  int32 inverseHeight;
  int32 index;
  int32 noiseX;
  int32 noiseY;
  int32 px;
  int32 py;
  int32 sample;
  int32 mode;
  int32 odd;
  int32 cellRow;
  int32 cellX;
  int32 cellY;
  int32 offsetX;
  int32 offsetY;
  int32 centreX;
  int32 centreY;
  int32 dx;
  int32 dy;
  int32 distance;
  int32 ring;
  int32 reciprocal;
  int32 factor;
  int32 blend0;
  int32 blend1;
  int32 i;

  if (field_194 == 0 || field_190 != 0)
    return;
  if (field_54 > 0 && field_58 > 0) {
    count = 1 << (field_54 + field_58);
    grid = new FixedArray;
    swv::cleanupStack()->push(grid);
    field_48.field_08 = field_48.field_04;
    if (Image2D::getWidth() != 1 << field_54 ||
        Image2D::getHeight() != 1 << field_58)
      resize(1 << field_54, 1 << field_58);
    pixels = indexOffset == -1 ? NULL :
             (uint16 *)(data.items + indexOffset);
    grid->setCount(count);
    items = ((int32 *)grid->items);
    items[0] = 0;
    peak = 0;
    theWidth = Image2D::getWidth();
    theHeight = Image2D::getHeight();
    limit = (theWidth > theHeight ? theWidth : theHeight) >> field_5c;
    amplitude = 0x10000;
    /* the longer side's extra levels: their edge points zeroed */
    for (step = theWidth; step > theHeight; step = half) {
      half = step >> 1;
      if (step < limit)
        amplitude >>= 1;
      for (x = 0; x < theWidth; x += step)
        items[x + half] = 0;
    }
    for (rows = theHeight; rows > step; rows = half) {
      half = rows >> 1;
      if (rows < limit)
        amplitude >>= 1;
      for (y = 0; y < theHeight; y += rows)
        items[(y + half) * theWidth] = 0;
    }
    /* the square levels: two edge midpoints and the centre of each square */
    for (; step > 1; step = half) {
      half = step >> 1;
      if (step < limit)
        amplitude >>= 1;
      for (y = 0; y < theHeight; y += step) {
        middleRow = (y + half) * theWidth;
        nextRow = ((y + step) & (theHeight - 1)) * theWidth;
        row = y * theWidth;
        for (x = 0; x < theWidth; x += step) {
          nextX = (x + step) & (theWidth - 1);
          a = (int32)field_48.next();
          b = (int32)field_48.next();
          c = (int32)field_48.next();
          product = ((long long)Math::fromHalves(0, 21845) * (long long)(a + b + c));
          mean = (int32)(product >> 16);
          a -= mean;
          b -= mean;
          c -= mean;
          if (half < limit) {
            product = (int64)(int32)(amplitude) * (int32)(a);
            a = (int32)(product >> 16) + ((items[x + row] + items[nextX + row]) >> 1);
            product = (int64)(int32)(amplitude) * (int32)(b);
            b = (int32)(product >> 16) + ((items[x + row] + items[x + nextRow]) >> 1);
            product = (int64)(int32)(amplitude) * (int32)(c);
            c = (int32)(product >> 16) + ((items[x + row] + items[nextX + row] + items[x + nextRow] + items[nextX + nextRow]) >> 2);
          }
          items[x + half + row] = a;
          items[x + middleRow] = b;
          items[x + half + middleRow] = c;
          if (a > peak)
            peak = a;
          else if (-a > peak)
            peak = -a;
          if (b > peak)
            peak = b;
          else if (-b > peak)
            peak = -b;
          if (c > peak)
            peak = c;
          else if (-c > peak)
            peak = -c;
        }
      }
    }
    scale = (int32)(uint32)swv::safeDivide64(0x7d710000, 0, (uint32)peak, peak >> 31);
    for (i = 0; i < 3; i++)
      rangeA[i] = ((int32 *)&field_160)[i];
    swv::colourSubtract(rangeA, (int32 * ) & field_16c);
    for (i = 0; i < 3; i++)
      rangeB[i] = ((int32 *)&field_178)[i];
    swv::colourSubtract(rangeB, (int32 * ) & field_184);
    cellWidth = 1 << field_68;
    cellHeight = 1 << field_6c;
    theWidth = Image2D::getWidth();
    theHeight = Image2D::getHeight();
    sum0 = 0;
    sum1 = 0;
    for (i = 0; i < 14; i++) {
      sum0 += swv_abs(((int32 *)((uint8 *)this + 0xe0))[i]);
      sum1 += swv_abs(((int32 *)((uint8 *)this + 0x120))[i]);
    }
    inverse0 = sum0 == 0 ? 0x10000 : swv::fixedReciprocal(sum0);
    inverse1 = sum1 == 0 ? 0x10000 : swv::fixedReciprocal(sum1);
    total0 = sum0;
    total1 = sum1;
    for (i = 14; i < 16; i++) {
      total0 += swv_abs(((int32 *)((uint8 *)this + 0xe0))[i]);
      total1 += swv_abs(((int32 *)((uint8 *)this + 0x120))[i]);
    }
    if (total0 != 0)
      total0 = swv::fixedReciprocal(total0);
    if (total1 != 0)
      total1 = swv::fixedReciprocal(total1);
    mask = 0;
    for (i = 0; i < 16; i++)
      if (((int32 *)((uint8 *)this + 0xe0))[i] != 0 || ((int32 *)((uint8 *)this + 0x120))[i] != 0)
        mask |= 1u << i;
    inverseCellWidth = swv::fixedReciprocal(cellWidth << 16);
    inverseCellHeight = swv::fixedReciprocal(cellHeight << 16);
    inverseWidth = swv::fixedReciprocal(theWidth << 16);
    inverseHeight = swv::fixedReciprocal(theHeight << 16);
    for (y = 0; y < theHeight; y++) {
      values[1] = y * inverseHeight;
      for (x = 0; x < theWidth; x++) {
        values[0] = x * inverseWidth;
        values[2] = values[0] - ((ProceduralImageArray *)(&field_70[0]))->evaluate(values[1]) + 0x8000;
        values[3] = values[1] - ((ProceduralImageArray *)(&field_70[1]))->evaluate(values[0]) + 0x8000;
        index = y * theWidth + x;
        product = (int64)(int32)(items[(index + (count >> 2)) & (count - 1)]) * (int32)(scale);
        noiseX = (int32)(product >> 16);
        product = (int64)(int32)(items[(index + (count >> 1)) & (count - 1)]) * (int32)(scale);
        noiseY = (int32)(product >> 16);
        product = (int64)(int32)(field_60) * (int32)(noiseX);
        px = (theWidth * (values[2] + ((int32)(product >> 16) >> 1)) + (theWidth << 16) + 0x8000) >> 16 & (theWidth - 1);
        product = (int64)(int32)(field_60) * (int32)(noiseY);
        py = (theHeight * (values[3] + ((int32)(product >> 16) >> 1)) + (theHeight << 16) + 0x8000) >> 16 & (theHeight - 1);
        values[4] = px * inverseWidth;
        values[5] = py * inverseHeight;
        sample = py * theWidth + px;
        if ((mask & 20416) != 0) {
          mode = field_64;
          if (mode == 4) {
            /* offset cells, the lower part split in three */
            cellRow = py >> field_6c;
            cellX = ((cellRow & 1) << field_68) >> 1;
            cellX += ((px + cellWidth - cellX) >> field_68) - 1 << field_68;
            cellY = cellRow << field_6c;
            offsetX = px - cellX;
            offsetY = py - cellY;
            if (offsetY >= cellHeight * 5 >> 3) {
              offsetY -= cellHeight * 5 >> 3;
              if (offsetX < cellWidth >> 1) {
                if (offsetY * (cellWidth << 2) > offsetX * cellHeight * 3) {
                  cellY += cellHeight;
                  cellX -= cellWidth >> 1;
                }
              }
              else {
                offsetX -= cellWidth;
                if (offsetY * (cellWidth << 2) > -3 * (offsetX * cellHeight)) {
                  cellY += cellHeight;
                  cellX += cellWidth >> 1;
                }
              }
            }
            values[6] = (px - cellX) * inverseCellWidth;
            product = ((long long)Math::fromHalves(0, 3449) * (long long)(0x30000 + ((py - cellY) * inverseCellHeight << 4)));
            values[7] = (int32)(product >> 16);
            centreX = cellX + (cellWidth >> 1);
            dx = (px - centreX) * inverseCellWidth;
            centreY = cellY + (cellHeight * 5 >> 4);
            dy = (py - centreY) * inverseCellHeight;
            centreX &= theWidth - 1;
            centreY &= theHeight - 1;
            a = dx < 0 ? -dx : dx;
            b = dy < 0 ? -dy : dy;
            dx <<= 1;
            dy <<= 1;
            if (a * 5 > b << 3)
              values[9] = a << 1;
            else {
              product = ((long long)Math::fromHalves(0, 5958) * (long long)(b * 16 + a * 8 + a * 4));
              values[9] = (int32)(product >> 16);
            }
          }
          else if (mode == 5) {
            /* rings round the this's centre */
            a = (px - (theWidth >> 1)) * inverseCellWidth;
            b = (py - (theHeight >> 1)) * inverseCellHeight;
            product = (int64)(int32)(a) * (int32)(a);
            distance = (int32)(product >> 16);
            product = (int64)(int32)(b) * (int32)(b);
            distance = (int32)(uint32)swv::fixedSqrt(distance + (int32)(product >> 16));
            ring = distance >> 16;
            values[9] = distance - (ring << 16);
            ring++;
            centreX = (theWidth >> 1) - (ring << field_68);
            centreY = (theHeight >> 1) - (ring << field_6c);
            reciprocal = swv::fixedReciprocal(ring << 16) >> 1;
            product = (int64)(int32)(inverseCellWidth) * (int32)(reciprocal);
            values[6] = (int32)(product >> 16) * (px - centreX);
            product = (int64)(int32)(inverseCellHeight) * (int32)(reciprocal);
            values[7] = (int32)(product >> 16) * (py - centreY);
            product = ((long long)Math::fromHalves(0, 0x0002d3f8) * (long long)reciprocal);
            factor = (int32)(product >> 16);
            product = (int64)(int32)(factor) * (int32)(a);
            dx = (int32)(product >> 16);
            product = (int64)(int32)(factor) * (int32)(b);
            dy = (int32)(product >> 16);
          }
          else {
            /* plain cells, bricks (2) or a checkerboard turned in its odd cells (3) */
            odd = 0;
            if (mode == 2) {
              cellRow = py >> field_6c;
              cellX = ((cellRow & 1) << field_68) >> 1;
              cellX += ((px + cellWidth - cellX) >> field_68) - 1 << field_68;
              cellY = cellRow << field_6c;
            }
            else {
              cellX = px >> field_68;
              cellY = py >> field_6c;
              odd = (cellX ^ cellY) & 1;
              cellY <<= field_6c;
              cellX <<= field_68;
            }
            if (mode == 3 && odd == 1) {
              values[7] = (px - cellX) * inverseCellWidth;
              values[6] = (py - cellY) * inverseCellHeight;
            }
            else {
              values[6] = (px - cellX) * inverseCellWidth;
              values[7] = (py - cellY) * inverseCellHeight;
            }
            centreX = cellX + (cellWidth >> 1);
            centreY = cellY + (cellHeight >> 1);
            dx = (px - centreX) * inverseCellWidth << 1;
            dy = (py - centreY) * inverseCellHeight << 1;
            a = swv_abs(dx);
            b = swv_abs(dy);
            values[9] = a > b ? a : b;
          }
          centreX &= theWidth - 1;
          centreY &= theHeight - 1;
          if ((mask & 0x4000) != 0)
            values[14] = (int32)ProceduralImage::hash(this, (uint32)items[centreY * theWidth + centreX]);
          if ((mask & 0x800) != 0) {
            product = (int64)(int32)(items[centreY * theWidth + centreX]) * (int32)(scale);
            values[11] = (int32)(product >> 16) + 0x8000;
          }
          if ((mask & 0x100) != 0) {
            product = (int64)(int32)(dx) * (int32)(dx);
            distance = (int32)(product >> 16);
            product = (int64)(int32)(dy) * (int32)(dy);
            distance = (int32)(uint32)swv::fixedSqrt(distance + (int32)(product >> 16));
            product = ((long long)Math::fromHalves(0, 46341) * (long long)distance);
            values[8] = (int32)(product >> 16);
          }
          if ((mask & 0x400) != 0) {
            product = ((long long)Math::fromHalves(0, 10430) * (long long)swv::fixedAtan2(dx, dy));
            values[10] = (int32)(product >> 16) + 0x8000;
          }
        }
        if ((mask & 0x8000) != 0)
          values[15] = (int32)ProceduralImage::hash(this, (uint32)items[y * theWidth + x]);
        if ((mask & 0x1000) != 0) {
          product = (int64)(int32)(items[sample]) * (int32)(scale);
          values[12] = (int32)(product >> 16) + 0x8000;
        }
        if ((mask & 0x2000) != 0) {
          product = (int64)(int32)(items[(count + (count >> 1) - sample) & (count - 1)]) * (int32)(scale);
          values[13] = (int32)(product >> 16) + 0x8000;
        }
        blend0 = 0;
        blend1 = 0;
        for (i = 0; i < 14; i++)
          if ((mask & 1u << i) != 0) {
            product = (int64)(int32)(values[i] - 0x8000) * (int32)(((int32 *)((uint8 *)this + 0xe0))[i]);
            blend0 += (int32)(product >> 16);
            product = (int64)(int32)(values[i] - 0x8000) * (int32)(((int32 *)((uint8 *)this + 0x120))[i]);
            blend1 += (int32)(product >> 16);
          }
        product = (int64)(int32)(inverse0) * (int32)(blend0);
        blend0 = (int32)(product >> 16) + 0x8000;
        product = (int64)(int32)(inverse1) * (int32)(blend1);
        blend1 = (int32)(product >> 16) + 0x8000;
        blend0 = ((ProceduralImageArray *)(&field_70[2]))->evaluateClamped(blend0);
        blend1 = ((ProceduralImageArray *)(&field_70[3]))->evaluateClamped(blend1);
        product = (int64)(int32)(sum0) * (int32)(blend0 - 0x8000);
        blend0 = (int32)(product >> 16);
        product = (int64)(int32)(sum1) * (int32)(blend1 - 0x8000);
        blend1 = (int32)(product >> 16);
        for (i = 14; i < 16; i++)
          if ((mask & 1u << i) != 0) {
            product = (int64)(int32)(values[i] - 0x8000) * (int32)(((int32 *)((uint8 *)this + 0xe0))[i]);
            blend0 += (int32)(product >> 16);
            product = (int64)(int32)(values[i] - 0x8000) * (int32)(((int32 *)((uint8 *)this + 0x120))[i]);
            blend1 += (int32)(product >> 16);
          }
        product = (int64)(int32)(total0) * (int32)(blend0);
        blend0 = (int32)(product >> 16) + 0x8000;
        if (blend0 < 0)
          blend0 = 0;
        else if (blend0 > 0x10000)
          blend0 = 0x10000;
        product = (int64)(int32)(total1) * (int32)(blend1);
        blend1 = (int32)(product >> 16) + 0x8000;
        if (blend1 < 0)
          blend1 = 0;
        else if (blend1 > 0x10000)
          blend1 = 0x10000;
        for (i = 0; i < 3; i++)
          colourA[i] = rangeA[i];
        swv::colourScale(colourA, blend0);
        swv::colourAdd(colourA, (int32 * ) & field_16c);
        for (i = 0; i < 3; i++)
          colourB[i] = rangeB[i];
        swv::colourScale(colourB, blend0);
        swv::colourAdd(colourB, (int32 * ) & field_184);
        swv::colourSubtract(colourB, colourA);
        swv::colourScale(colourB, blend1);
        swv::colourAdd(colourB, colourA);
        pixels[(theHeight - y - 1) * theWidth + x] = (uint16)swv::colourToRGB565(colourB);
      }
    }
    if (grid != NULL) {
      swv::cleanupStack()->pop(grid);
      /* engine virtual call, slot +0x0: the destructor (swvFixedArray_Destroy), deleting (1) */
      delete grid;
    }
  }
  field_194 = 0;
}

/* ==== 0x0101DBCC  (file offset 0x1DBCC)  swvRandom_Hash ============================================== */
/* GUESS: name. A 16-bit hash of seed: three steps of the generator of swvRandom_Next (x = x * 1664525 +
   1013904223, Numerical Recipes in C, 2nd ed., ch. 7.1) from seed, the low 16 bits of the last
   returned. image (the procedural Image2D its caller, swvProceduralImage_Generate, works on) is not
   read: r0 is loaded with the multiplier first. The caller hashes a value of its work grid (a
   word a point, made by swv_New_2) with it. Evidence: 0x0101dbcc - 0x0101dbec (`ldr r0, [0x0101dbf0]`,
   `mul r2, r0, r1` / `add r2, r2, r1` with r1 then the increment, `mla r2, r0, r2, r1`, `mla r0, r2, r0,
   r1`, `lsl` / `lsr` by 16). */
uint32 ProceduralImage::hash(ProceduralImage *image, uint32 seed)
{
  uint32 state = 0x0019660d * seed + 0x3c6ef35f;

  state = 0x0019660d * state + 0x3c6ef35f;
  state = state * 0x0019660d + 0x3c6ef35f;
  return state & 0xffff;
}

/* ==== 0x0101E534  (file offset 0x1E534)  swvM3G_ReadProceduralImage ================================== */
/* GUESS: name. Slot +0x4 of the ProceduralImage's engine vtable 0x0100206C: its reader (swv_types.h,
   Image2D: the procedural image, class 23, a Swerve type; no M3G file format section). The Object3D part
   (swvM3G_ReadObject3D), the seed (+0x4c, UInt32), the log2 of the width and height (+0x54 / +0x58,
   Bytes), the roughness (+0x5c, Int32), each 0 .. 15 or error -1202 (the file is bad, swv_Throw), the
   turbulence (+0x60, Float32 made 16.16: times 65536.0, + 0.5, swv_ffix), the pattern (+0x64,
   swvM3G_ReadByteInRange with 0 and 6), the log2 of a cell's width and height (+0x68 / +0x6c, Bytes, 0 ..
   15), four colours (+0x160, +0x16c, +0x178, +0x184, swv_ColourFromRGB of a UInt32 each), a UInt32 mask
   whose bits 0 - 15 and 16 - 31 say which of the weights +0xe0[16] and +0x120[16] follow (Float32s made
   16.16; the others 0), and the four curves (+0x70, +0x88, +0xa0, +0xb8, swvM3G_ReadProceduralImageArray).
   Sets the fill due (+0x194) and fills the image (swvProceduralImage_Generate, a tail jump in the binary:
   0x0101e76c). Returns nothing. Evidence: 0x0101e534 - 0x0101e76c (`bl 0x0101df64` with r0 and r1, `bl
   0x01019abc` / `str r0, [r4, #0x4c]`, the `cmp r0, #0` / `blt` / `cmp r0, #0x10` / `blt` checks, `ldr sl,
   [0x0101e774]` (65536.0) / `mov sb, #0x3f000000`, `mov r2, #6` / `mov r1, #0` / `bl 0x010196cc`, `add r0,
   r4, #0x160` / `bl 0x010221a0` and the next three, the loops `tst r8, r6` / `str r0, [r1, #0xe0]` and
   `str r0, [r1, #0x120]`, `bl 0x0101de2c` four times, `str r0, [r4, #0x194]`, `b 0x01018460`). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
void ProceduralImage::read(M3GRecord *stream)
{
  int32 value;
  uint32 mask;
  uint32 bit;
  int32 i;

  Object3D::read(stream);
  field_48.field_04 = stream->readUInt32();
  value = stream->readByte();
  field_54 = value;
  if (value < 0 || value >= 0x10)
    swv::throwError(SWVE_BAD_FILE);
  value = stream->readByte();
  field_58 = value;
  if (value < 0 || value >= 0x10)
    swv::throwError(SWVE_BAD_FILE);
  value = stream->readInt32();
  field_5c = value;
  if (value < 0 || value >= 0x10)
    swv::throwError(SWVE_BAD_FILE);
  field_60 = static_cast<int32>(((stream->readFloat32() * 65536.0f) + 0.5f));
  field_64 = stream->readByteInRange(0, 6);
  value = stream->readByte();
  field_68 = value;
  if (value < 0 || value >= 0x10)
    swv::throwError(SWVE_BAD_FILE);
  value = stream->readByte();
  field_6c = value;
  if (value < 0 || value >= 0x10)
    swv::throwError(SWVE_BAD_FILE);
  for (i = 0; i < 4; i++)
    swv::colourFromRGB((int32 *)((uint8 *  ) & field_160 + i * 0xc), stream->readUInt32());
  mask = stream->readUInt32();
  bit = 1;
  for (i = 0; i < 0x10; i++) {
    ((int32 *)((uint8 *)this + 0xe0))[i] = (mask & bit) == 0 ? 0 :
        static_cast<int32>(((stream->readFloat32() * 65536.0f) + 0.5f));
    bit <<= 1;
  }
  for (i = 0; i < 0x10; i++) {
    ((int32 *)((uint8 *)this + 0x120))[i] = (mask & bit) == 0 ? 0 :
        static_cast<int32>(((stream->readFloat32() * 65536.0f) + 0.5f));
    bit <<= 1;
  }
  for (i = 0; i < 4; i++)
    ((ProceduralImageArray *)(&field_70[i]))->read(stream);
  field_194 = 1;
  generate();
}

/* ==== 0x01026148  (file offset 0x26148)  swvProceduralImage_GetType ================================== */
/* A routine Ghidra has no function for, reached only through the this-adjusting thunk at 0x010020AC (`sub
   r0, r0, #4` / `b`), slot +0x4 of the ProceduralImage's second engine vtable 0x01002074 (the object's +4;
   its first, 0x0100206C: the destructor swvProceduralImage_Destroy, slot +0x4 swvM3G_ReadProceduralImage;
   the tables stored by swvProceduralImage_Construct); written from its disassembly (0x01026148 -
   0x0102614c). GUESS: name. The ProceduralImage's getType: returns 23 (SWVT_UNUSED23, SwerveObjectType;
   one of Swerve's own types). The procedural image (swv_types.h, Image2D; its constructor
   swvProceduralImage_Construct) has this type, not SWVT_DEPTHIMAGE (24 is the type of the tables
   swvDepthImage_New stores). object is not read. Evidence: `mov r0, #0x17` / `bx lr`. */
int32 ProceduralImage::imageType() const
{
  return SWVT_UNUSED23;
}

/* ==== 0x01028464  (file offset 0x28464)  swvProceduralImage_Construct ================================ */
/* GUESS: name. The procedural image's constructor (swv_types.h, the procedural image; 0x198 bytes;
   swvProceduralImage_New and swvProceduralImage_Clone call it): the Image2D part (swvImage2D_Construct;
   Ghidra had dropped its argument), its random generator at +0x48 (swvRandom_Construct, which stores its
   vtable 0x0100220C), then the image's three engine vtables from one PC-relative literal: 0x0100206C at
   +0, 8 past it at +4, 0x34 past it at +0x48. +0x54 / +0x58 7 (the log2 of the width and height: 128 x
   128), +0x5c / +0x60 0, +0x64 1, +0x68 / +0x6c 4; the four entry arrays at +0x70, +0x88, +0xa0 and +0xb8
   (swvProceduralImage_ConstructArray) and their pointers at +0xd0 .. +0xdc; four colours of three words at
   +0x160 .. +0x18f (swv_vec_ctor with swv_Vec3ConstructZero, which zeroes one), set from floats by
   swvColour_FromFloat (each component * 256, rounded) through a stack temporary: +0x160 black, +0x16c
   white, +0x178 0.8 grey, +0x184 (0.3, 0.698, 1.0); +0x190 0, +0x194 1 (swvProceduralImage_SetPoint sets
   it), +0x4c the generator's seed 0x31417926; the two 16-word tables at +0xe0 and +0x120 zeroed and then
   +0x110 and +0x134 0x10000 (1.0 in 16.16). Returns image (Ghidra had read r1 too, undefined8, and three
   parameters it does not read). Evidence: 0x01028464 - 0x010285e0 (`mov r4, r0` / `bl 0x01027b6c`, `add
   r0, r4, #0x48` / `bl 0x0102885c`, the literal 0x010285e4 / `add r1, r0, #8` / `add r0, r0, #0x34`, the
   stores, four `bl 0x01027bf4`, `add r0, r4, #0x160` / `add r1, r4, #0x190` / `mov r2, #0xc` / `bl
   0x01000388`, the loop with `cmp r0, #0x10`, `mov r0, #0x10000`, four `mov r0, sp` / `bl 0x01029450` /
   `ldm r1, {..}` / `stm`, `stm r0, {r6, r7, r8, sb}` at +0xd0, `mov r0, r4`). Verified against the binary
   under emulation (unicorn, callees stubbed): 1,500 cases with the others of its round, the same. */
ProceduralImage::ProceduralImage()
{
  uint32 *words = (uint32 *)this;
  uint32 colour[3];
  int32 i;

  field_54 = 7;
  field_58 = 7;
  field_5c = 0;
  field_68 = 4;
  field_60 = 0;
  field_64 = 1;
  field_6c = 4;
  field_190 = 0;
  field_194 = 1;
  field_48.field_04 = 0x31417926;
  for (i = 0; i < 0x10; i++) {
    words[i + 0x38] = 0;
    words[i + 0x48] = 0;
  }
  field_110 = 0x10000;
  field_134 = 0x10000;
  swv::colourFromFloat((int32 *)colour, 0.3f, 0.698f, 1.0f);
  field_184 = colour[0];
  field_188 = colour[1];
  field_18c = colour[2];
  swv::colourFromFloat((int32 *)colour, 0.8f, 0.8f, 0.8f);
  field_178 = colour[0];
  field_17c = colour[1];
  field_180 = colour[2];
  swv::colourFromFloat((int32 *)colour, 1.0f, 1.0f, 1.0f);
  field_16c = colour[0];
  field_170 = colour[1];
  field_174 = colour[2];
  swv::colourFromFloat((int32 *)colour, 0.0f, 0.0f, 0.0f);
  field_160 = colour[0];
  field_164 = colour[1];
  field_168 = colour[2];
  field_d0 = (uint32)(&field_70[0]);
  field_d4 = (uint32)(&field_70[1]);
  field_d8 = (uint32)(&field_70[2]);
  field_dc = (uint32)(&field_70[3]);
}

/* ==== 0x0102A198  (file offset 0x2A198)  swvProceduralImage_Destroy ================================== */
/* GUESS: name. A routine Ghidra has no function for, and which swv21brew.c lacked until now
   (CreateHandWrittenFunctions.java makes it), slot +0x0 of the engine vtable 0x0100206C: the procedural
   image's destructor (swv_types.h, the procedural image; constructor swvProceduralImage_Construct). Its
   tables stored again (0x0100206C at +0, 8 bytes on at +4, 0x34 bytes on, 0x010020A0, at the random
   generator +0x48); its four 12-byte entries at +0x160 .. +0x184 destroyed from the last (swv_vec_dtor
   from +0x184 down to +0x154, step -12, with swvProceduralImageEntry_Destroy; swv_vec_ctor constructs
   them, swv_Vec3ConstructZero each); the four array holders destroyed, the last first
   (swvProceduralImage_DestroyArray on +0xb8, +0xa0, +0x88, +0x70, deleting 0); the random generator
   (swvRandom_Destroy, 0); the Image2D part (swvImage2D_Destroy, the Image2D destructor, 0) and,
   when deleting is set, the image freed (helper_free's second entry, 0x0102990c; a tail jump at
   0x0102a22c). Evidence: 0x0102a198 - 0x0102a230 (`str r0, [r4]`, `add r1, r0, #8`, `add r0, r0, #0x34` /
   `str r0, [r4, #0x48]`, `str r1, [r4, #4]`, `add r1, r4, #0x154` / `add r0, r4, #0x184` / `mvn r2, #0xb`
   / `bl 0x010003cc` with r3 the entry destructor, four `bl 0x010299a0`, `bl 0x0102a6d8` on +0x48, `bl
   0x01029914`, `cmp r5, #0` / `bne 0x0102990c`; the literals 0x0102a234 / 0x0102a238). Verified against
   the binary under emulation (unicorn, callees stubbed): 3,000 cases with the other nine, the same. */
ProceduralImage::~ProceduralImage()
{
}

}   /* namespace swv */
