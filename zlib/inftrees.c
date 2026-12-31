/* zlib 1.1.4 inftrees.c: generate Huffman trees for efficient decoding (Mark Adler), with inffixed.h's
   tables.    From swv21brew.mod, reconstructed from its machine code: the banner of each function gives
   its address    (see ../README.md). zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib
   licence (see zlib/README.md). */
#include "zutil.h"
#include "inftrees.h"


/* 0x010424DC: was STRING_OVERSUBSCRIBED_DYNAMIC_BIT_LENGTHS_TREE_OFFSET + pc */
static const char STRING_OVERSUBSCRIBED_DYNAMIC_BIT_LENGTHS_TREE[] =
  "oversubscribed dynamic bit lengths tree";
/* 0x01042504: was STRING_INCOMPLETE_DYNAMIC_BIT_LENGTHS_TREE_OFFSET + pc */
static const char STRING_INCOMPLETE_DYNAMIC_BIT_LENGTHS_TREE[] = "incomplete dynamic bit lengths tree";
/* 0x01041270: zlib 1.1.4 cplext (inftrees.c): the length extra bits, 112 invalid; was
   DATA_AT_01041270_OFFSET + pc */
static const uint32 INFLATE_CPLEXT[31] = {
  0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0,112,112
};
/* 0x010411F4: zlib 1.1.4 cplens (inftrees.c): the length bases; was DATA_AT_010411F4_OFFSET + pc */
static const uint32 INFLATE_CPLENS[31] = {
  3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258,0,0
};
/* 0x01042528: was STRING_OVERSUBSCRIBED_LITERAL_SLASH_LENGTH_TREE_OFFSET + pc */
static const char STRING_OVERSUBSCRIBED_LITERAL_SLASH_LENGTH_TREE[] = "oversubscribed literal/length tree";
/* 0x0104254C: was STRING_INCOMPLETE_LITERAL_SLASH_LENGTH_TREE_OFFSET + pc */
static const char STRING_INCOMPLETE_LITERAL_SLASH_LENGTH_TREE[] = "incomplete literal/length tree";
/* 0x01041364: zlib 1.1.4 cpdext (inftrees.c): the distance extra bits; was DATA_AT_01041364_OFFSET + pc */
static const uint32 INFLATE_CPDEXT[30] = {
  0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13
};
/* 0x010412EC: zlib 1.1.4 cpdist (inftrees.c): the distance bases; was DATA_AT_010412EC_OFFSET + pc */
static const uint32 INFLATE_CPDIST[30] = {
  1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,
  16385,24577
};
/* 0x0104256C: was STRING_OVERSUBSCRIBED_DISTANCE_TREE_OFFSET + pc */
static const char STRING_OVERSUBSCRIBED_DISTANCE_TREE[] = "oversubscribed distance tree";
/* 0x0104258C: was STRING_INCOMPLETE_DISTANCE_TREE_OFFSET + pc */
static const char STRING_INCOMPLETE_DISTANCE_TREE[] = "incomplete distance tree";
/* 0x010425A8: was STRING_EMPTY_DISTANCE_TREE_WITH_LENGTHS_OFFSET + pc */
static const char STRING_EMPTY_DISTANCE_TREE_WITH_LENGTHS[] = "empty distance tree with lengths";
/* 0x010413DC: zlib 1.1.4 fixed_tl (inffixed.h): the fixed literal / length tree; was
   DATA_AT_010413DC_OFFSET + pc */
static const inflate_huft INFLATE_FIXED_TL[512] = {
  { 96, 7, 0, 256 },{ 0, 8, 0, 80 },{ 0, 8, 0, 16 },{ 84, 8, 0, 115 },{ 82, 7, 0, 31 },{ 0, 8, 0, 112 },
  { 0, 8, 0, 48 },{ 0, 9, 0, 192 },{ 80, 7, 0, 10 },{ 0, 8, 0, 96 },{ 0, 8, 0, 32 },{ 0, 9, 0, 160 },
  { 0, 8, 0, 0 },{ 0, 8, 0, 128 },{ 0, 8, 0, 64 },{ 0, 9, 0, 224 },{ 80, 7, 0, 6 },{ 0, 8, 0, 88 },
  { 0, 8, 0, 24 },{ 0, 9, 0, 144 },{ 83, 7, 0, 59 },{ 0, 8, 0, 120 },{ 0, 8, 0, 56 },{ 0, 9, 0, 208 },
  { 81, 7, 0, 17 },{ 0, 8, 0, 104 },{ 0, 8, 0, 40 },{ 0, 9, 0, 176 },{ 0, 8, 0, 8 },{ 0, 8, 0, 136 },
  { 0, 8, 0, 72 },{ 0, 9, 0, 240 },{ 80, 7, 0, 4 },{ 0, 8, 0, 84 },{ 0, 8, 0, 20 },{ 85, 8, 0, 227 },
  { 83, 7, 0, 43 },{ 0, 8, 0, 116 },{ 0, 8, 0, 52 },{ 0, 9, 0, 200 },{ 81, 7, 0, 13 },{ 0, 8, 0, 100 },
  { 0, 8, 0, 36 },{ 0, 9, 0, 168 },{ 0, 8, 0, 4 },{ 0, 8, 0, 132 },{ 0, 8, 0, 68 },{ 0, 9, 0, 232 },
  { 80, 7, 0, 8 },{ 0, 8, 0, 92 },{ 0, 8, 0, 28 },{ 0, 9, 0, 152 },{ 84, 7, 0, 83 },{ 0, 8, 0, 124 },
  { 0, 8, 0, 60 },{ 0, 9, 0, 216 },{ 82, 7, 0, 23 },{ 0, 8, 0, 108 },{ 0, 8, 0, 44 },{ 0, 9, 0, 184 },
  { 0, 8, 0, 12 },{ 0, 8, 0, 140 },{ 0, 8, 0, 76 },{ 0, 9, 0, 248 },{ 80, 7, 0, 3 },{ 0, 8, 0, 82 },
  { 0, 8, 0, 18 },{ 85, 8, 0, 163 },{ 83, 7, 0, 35 },{ 0, 8, 0, 114 },{ 0, 8, 0, 50 },{ 0, 9, 0, 196 },
  { 81, 7, 0, 11 },{ 0, 8, 0, 98 },{ 0, 8, 0, 34 },{ 0, 9, 0, 164 },{ 0, 8, 0, 2 },{ 0, 8, 0, 130 },
  { 0, 8, 0, 66 },{ 0, 9, 0, 228 },{ 80, 7, 0, 7 },{ 0, 8, 0, 90 },{ 0, 8, 0, 26 },{ 0, 9, 0, 148 },
  { 84, 7, 0, 67 },{ 0, 8, 0, 122 },{ 0, 8, 0, 58 },{ 0, 9, 0, 212 },{ 82, 7, 0, 19 },{ 0, 8, 0, 106 },
  { 0, 8, 0, 42 },{ 0, 9, 0, 180 },{ 0, 8, 0, 10 },{ 0, 8, 0, 138 },{ 0, 8, 0, 74 },{ 0, 9, 0, 244 },
  { 80, 7, 0, 5 },{ 0, 8, 0, 86 },{ 0, 8, 0, 22 },{ 192, 8, 0, 0 },{ 83, 7, 0, 51 },{ 0, 8, 0, 118 },
  { 0, 8, 0, 54 },{ 0, 9, 0, 204 },{ 81, 7, 0, 15 },{ 0, 8, 0, 102 },{ 0, 8, 0, 38 },{ 0, 9, 0, 172 },
  { 0, 8, 0, 6 },{ 0, 8, 0, 134 },{ 0, 8, 0, 70 },{ 0, 9, 0, 236 },{ 80, 7, 0, 9 },{ 0, 8, 0, 94 },
  { 0, 8, 0, 30 },{ 0, 9, 0, 156 },{ 84, 7, 0, 99 },{ 0, 8, 0, 126 },{ 0, 8, 0, 62 },{ 0, 9, 0, 220 },
  { 82, 7, 0, 27 },{ 0, 8, 0, 110 },{ 0, 8, 0, 46 },{ 0, 9, 0, 188 },{ 0, 8, 0, 14 },{ 0, 8, 0, 142 },
  { 0, 8, 0, 78 },{ 0, 9, 0, 252 },{ 96, 7, 0, 256 },{ 0, 8, 0, 81 },{ 0, 8, 0, 17 },{ 85, 8, 0, 131 },
  { 82, 7, 0, 31 },{ 0, 8, 0, 113 },{ 0, 8, 0, 49 },{ 0, 9, 0, 194 },{ 80, 7, 0, 10 },{ 0, 8, 0, 97 },
  { 0, 8, 0, 33 },{ 0, 9, 0, 162 },{ 0, 8, 0, 1 },{ 0, 8, 0, 129 },{ 0, 8, 0, 65 },{ 0, 9, 0, 226 },
  { 80, 7, 0, 6 },{ 0, 8, 0, 89 },{ 0, 8, 0, 25 },{ 0, 9, 0, 146 },{ 83, 7, 0, 59 },{ 0, 8, 0, 121 },
  { 0, 8, 0, 57 },{ 0, 9, 0, 210 },{ 81, 7, 0, 17 },{ 0, 8, 0, 105 },{ 0, 8, 0, 41 },{ 0, 9, 0, 178 },
  { 0, 8, 0, 9 },{ 0, 8, 0, 137 },{ 0, 8, 0, 73 },{ 0, 9, 0, 242 },{ 80, 7, 0, 4 },{ 0, 8, 0, 85 },
  { 0, 8, 0, 21 },{ 80, 8, 0, 258 },{ 83, 7, 0, 43 },{ 0, 8, 0, 117 },{ 0, 8, 0, 53 },{ 0, 9, 0, 202 },
  { 81, 7, 0, 13 },{ 0, 8, 0, 101 },{ 0, 8, 0, 37 },{ 0, 9, 0, 170 },{ 0, 8, 0, 5 },{ 0, 8, 0, 133 },
  { 0, 8, 0, 69 },{ 0, 9, 0, 234 },{ 80, 7, 0, 8 },{ 0, 8, 0, 93 },{ 0, 8, 0, 29 },{ 0, 9, 0, 154 },
  { 84, 7, 0, 83 },{ 0, 8, 0, 125 },{ 0, 8, 0, 61 },{ 0, 9, 0, 218 },{ 82, 7, 0, 23 },{ 0, 8, 0, 109 },
  { 0, 8, 0, 45 },{ 0, 9, 0, 186 },{ 0, 8, 0, 13 },{ 0, 8, 0, 141 },{ 0, 8, 0, 77 },{ 0, 9, 0, 250 },
  { 80, 7, 0, 3 },{ 0, 8, 0, 83 },{ 0, 8, 0, 19 },{ 85, 8, 0, 195 },{ 83, 7, 0, 35 },{ 0, 8, 0, 115 },
  { 0, 8, 0, 51 },{ 0, 9, 0, 198 },{ 81, 7, 0, 11 },{ 0, 8, 0, 99 },{ 0, 8, 0, 35 },{ 0, 9, 0, 166 },
  { 0, 8, 0, 3 },{ 0, 8, 0, 131 },{ 0, 8, 0, 67 },{ 0, 9, 0, 230 },{ 80, 7, 0, 7 },{ 0, 8, 0, 91 },
  { 0, 8, 0, 27 },{ 0, 9, 0, 150 },{ 84, 7, 0, 67 },{ 0, 8, 0, 123 },{ 0, 8, 0, 59 },{ 0, 9, 0, 214 },
  { 82, 7, 0, 19 },{ 0, 8, 0, 107 },{ 0, 8, 0, 43 },{ 0, 9, 0, 182 },{ 0, 8, 0, 11 },{ 0, 8, 0, 139 },
  { 0, 8, 0, 75 },{ 0, 9, 0, 246 },{ 80, 7, 0, 5 },{ 0, 8, 0, 87 },{ 0, 8, 0, 23 },{ 192, 8, 0, 0 },
  { 83, 7, 0, 51 },{ 0, 8, 0, 119 },{ 0, 8, 0, 55 },{ 0, 9, 0, 206 },{ 81, 7, 0, 15 },{ 0, 8, 0, 103 },
  { 0, 8, 0, 39 },{ 0, 9, 0, 174 },{ 0, 8, 0, 7 },{ 0, 8, 0, 135 },{ 0, 8, 0, 71 },{ 0, 9, 0, 238 },
  { 80, 7, 0, 9 },{ 0, 8, 0, 95 },{ 0, 8, 0, 31 },{ 0, 9, 0, 158 },{ 84, 7, 0, 99 },{ 0, 8, 0, 127 },
  { 0, 8, 0, 63 },{ 0, 9, 0, 222 },{ 82, 7, 0, 27 },{ 0, 8, 0, 111 },{ 0, 8, 0, 47 },{ 0, 9, 0, 190 },
  { 0, 8, 0, 15 },{ 0, 8, 0, 143 },{ 0, 8, 0, 79 },{ 0, 9, 0, 254 },{ 96, 7, 0, 256 },{ 0, 8, 0, 80 },
  { 0, 8, 0, 16 },{ 84, 8, 0, 115 },{ 82, 7, 0, 31 },{ 0, 8, 0, 112 },{ 0, 8, 0, 48 },{ 0, 9, 0, 193 },
  { 80, 7, 0, 10 },{ 0, 8, 0, 96 },{ 0, 8, 0, 32 },{ 0, 9, 0, 161 },{ 0, 8, 0, 0 },{ 0, 8, 0, 128 },
  { 0, 8, 0, 64 },{ 0, 9, 0, 225 },{ 80, 7, 0, 6 },{ 0, 8, 0, 88 },{ 0, 8, 0, 24 },{ 0, 9, 0, 145 },
  { 83, 7, 0, 59 },{ 0, 8, 0, 120 },{ 0, 8, 0, 56 },{ 0, 9, 0, 209 },{ 81, 7, 0, 17 },{ 0, 8, 0, 104 },
  { 0, 8, 0, 40 },{ 0, 9, 0, 177 },{ 0, 8, 0, 8 },{ 0, 8, 0, 136 },{ 0, 8, 0, 72 },{ 0, 9, 0, 241 },
  { 80, 7, 0, 4 },{ 0, 8, 0, 84 },{ 0, 8, 0, 20 },{ 85, 8, 0, 227 },{ 83, 7, 0, 43 },{ 0, 8, 0, 116 },
  { 0, 8, 0, 52 },{ 0, 9, 0, 201 },{ 81, 7, 0, 13 },{ 0, 8, 0, 100 },{ 0, 8, 0, 36 },{ 0, 9, 0, 169 },
  { 0, 8, 0, 4 },{ 0, 8, 0, 132 },{ 0, 8, 0, 68 },{ 0, 9, 0, 233 },{ 80, 7, 0, 8 },{ 0, 8, 0, 92 },
  { 0, 8, 0, 28 },{ 0, 9, 0, 153 },{ 84, 7, 0, 83 },{ 0, 8, 0, 124 },{ 0, 8, 0, 60 },{ 0, 9, 0, 217 },
  { 82, 7, 0, 23 },{ 0, 8, 0, 108 },{ 0, 8, 0, 44 },{ 0, 9, 0, 185 },{ 0, 8, 0, 12 },{ 0, 8, 0, 140 },
  { 0, 8, 0, 76 },{ 0, 9, 0, 249 },{ 80, 7, 0, 3 },{ 0, 8, 0, 82 },{ 0, 8, 0, 18 },{ 85, 8, 0, 163 },
  { 83, 7, 0, 35 },{ 0, 8, 0, 114 },{ 0, 8, 0, 50 },{ 0, 9, 0, 197 },{ 81, 7, 0, 11 },{ 0, 8, 0, 98 },
  { 0, 8, 0, 34 },{ 0, 9, 0, 165 },{ 0, 8, 0, 2 },{ 0, 8, 0, 130 },{ 0, 8, 0, 66 },{ 0, 9, 0, 229 },
  { 80, 7, 0, 7 },{ 0, 8, 0, 90 },{ 0, 8, 0, 26 },{ 0, 9, 0, 149 },{ 84, 7, 0, 67 },{ 0, 8, 0, 122 },
  { 0, 8, 0, 58 },{ 0, 9, 0, 213 },{ 82, 7, 0, 19 },{ 0, 8, 0, 106 },{ 0, 8, 0, 42 },{ 0, 9, 0, 181 },
  { 0, 8, 0, 10 },{ 0, 8, 0, 138 },{ 0, 8, 0, 74 },{ 0, 9, 0, 245 },{ 80, 7, 0, 5 },{ 0, 8, 0, 86 },
  { 0, 8, 0, 22 },{ 192, 8, 0, 0 },{ 83, 7, 0, 51 },{ 0, 8, 0, 118 },{ 0, 8, 0, 54 },{ 0, 9, 0, 205 },
  { 81, 7, 0, 15 },{ 0, 8, 0, 102 },{ 0, 8, 0, 38 },{ 0, 9, 0, 173 },{ 0, 8, 0, 6 },{ 0, 8, 0, 134 },
  { 0, 8, 0, 70 },{ 0, 9, 0, 237 },{ 80, 7, 0, 9 },{ 0, 8, 0, 94 },{ 0, 8, 0, 30 },{ 0, 9, 0, 157 },
  { 84, 7, 0, 99 },{ 0, 8, 0, 126 },{ 0, 8, 0, 62 },{ 0, 9, 0, 221 },{ 82, 7, 0, 27 },{ 0, 8, 0, 110 },
  { 0, 8, 0, 46 },{ 0, 9, 0, 189 },{ 0, 8, 0, 14 },{ 0, 8, 0, 142 },{ 0, 8, 0, 78 },{ 0, 9, 0, 253 },
  { 96, 7, 0, 256 },{ 0, 8, 0, 81 },{ 0, 8, 0, 17 },{ 85, 8, 0, 131 },{ 82, 7, 0, 31 },{ 0, 8, 0, 113 },
  { 0, 8, 0, 49 },{ 0, 9, 0, 195 },{ 80, 7, 0, 10 },{ 0, 8, 0, 97 },{ 0, 8, 0, 33 },{ 0, 9, 0, 163 },
  { 0, 8, 0, 1 },{ 0, 8, 0, 129 },{ 0, 8, 0, 65 },{ 0, 9, 0, 227 },{ 80, 7, 0, 6 },{ 0, 8, 0, 89 },
  { 0, 8, 0, 25 },{ 0, 9, 0, 147 },{ 83, 7, 0, 59 },{ 0, 8, 0, 121 },{ 0, 8, 0, 57 },{ 0, 9, 0, 211 },
  { 81, 7, 0, 17 },{ 0, 8, 0, 105 },{ 0, 8, 0, 41 },{ 0, 9, 0, 179 },{ 0, 8, 0, 9 },{ 0, 8, 0, 137 },
  { 0, 8, 0, 73 },{ 0, 9, 0, 243 },{ 80, 7, 0, 4 },{ 0, 8, 0, 85 },{ 0, 8, 0, 21 },{ 80, 8, 0, 258 },
  { 83, 7, 0, 43 },{ 0, 8, 0, 117 },{ 0, 8, 0, 53 },{ 0, 9, 0, 203 },{ 81, 7, 0, 13 },{ 0, 8, 0, 101 },
  { 0, 8, 0, 37 },{ 0, 9, 0, 171 },{ 0, 8, 0, 5 },{ 0, 8, 0, 133 },{ 0, 8, 0, 69 },{ 0, 9, 0, 235 },
  { 80, 7, 0, 8 },{ 0, 8, 0, 93 },{ 0, 8, 0, 29 },{ 0, 9, 0, 155 },{ 84, 7, 0, 83 },{ 0, 8, 0, 125 },
  { 0, 8, 0, 61 },{ 0, 9, 0, 219 },{ 82, 7, 0, 23 },{ 0, 8, 0, 109 },{ 0, 8, 0, 45 },{ 0, 9, 0, 187 },
  { 0, 8, 0, 13 },{ 0, 8, 0, 141 },{ 0, 8, 0, 77 },{ 0, 9, 0, 251 },{ 80, 7, 0, 3 },{ 0, 8, 0, 83 },
  { 0, 8, 0, 19 },{ 85, 8, 0, 195 },{ 83, 7, 0, 35 },{ 0, 8, 0, 115 },{ 0, 8, 0, 51 },{ 0, 9, 0, 199 },
  { 81, 7, 0, 11 },{ 0, 8, 0, 99 },{ 0, 8, 0, 35 },{ 0, 9, 0, 167 },{ 0, 8, 0, 3 },{ 0, 8, 0, 131 },
  { 0, 8, 0, 67 },{ 0, 9, 0, 231 },{ 80, 7, 0, 7 },{ 0, 8, 0, 91 },{ 0, 8, 0, 27 },{ 0, 9, 0, 151 },
  { 84, 7, 0, 67 },{ 0, 8, 0, 123 },{ 0, 8, 0, 59 },{ 0, 9, 0, 215 },{ 82, 7, 0, 19 },{ 0, 8, 0, 107 },
  { 0, 8, 0, 43 },{ 0, 9, 0, 183 },{ 0, 8, 0, 11 },{ 0, 8, 0, 139 },{ 0, 8, 0, 75 },{ 0, 9, 0, 247 },
  { 80, 7, 0, 5 },{ 0, 8, 0, 87 },{ 0, 8, 0, 23 },{ 192, 8, 0, 0 },{ 83, 7, 0, 51 },{ 0, 8, 0, 119 },
  { 0, 8, 0, 55 },{ 0, 9, 0, 207 },{ 81, 7, 0, 15 },{ 0, 8, 0, 103 },{ 0, 8, 0, 39 },{ 0, 9, 0, 175 },
  { 0, 8, 0, 7 },{ 0, 8, 0, 135 },{ 0, 8, 0, 71 },{ 0, 9, 0, 239 },{ 80, 7, 0, 9 },{ 0, 8, 0, 95 },
  { 0, 8, 0, 31 },{ 0, 9, 0, 159 },{ 84, 7, 0, 99 },{ 0, 8, 0, 127 },{ 0, 8, 0, 63 },{ 0, 9, 0, 223 },
  { 82, 7, 0, 27 },{ 0, 8, 0, 111 },{ 0, 8, 0, 47 },{ 0, 9, 0, 191 },{ 0, 8, 0, 15 },{ 0, 8, 0, 143 },
  { 0, 8, 0, 79 },{ 0, 9, 0, 255 }
};
/* 0x010423DC: zlib 1.1.4 fixed_td (inffixed.h): the fixed distance tree; was DATA_AT_010423DC_OFFSET + pc
   */
static const inflate_huft INFLATE_FIXED_TD[32] = {
  { 80, 5, 0, 1 },{ 87, 5, 0, 257 },{ 83, 5, 0, 17 },{ 91, 5, 0, 4097 },{ 81, 5, 0, 5 },
  { 89, 5, 0, 1025 },{ 85, 5, 0, 65 },{ 93, 5, 0, 16385 },{ 80, 5, 0, 3 },{ 88, 5, 0, 513 },
  { 84, 5, 0, 33 },{ 92, 5, 0, 8193 },{ 82, 5, 0, 9 },{ 90, 5, 0, 2049 },{ 86, 5, 0, 129 },
  { 192, 5, 0, 24577 },{ 80, 5, 0, 2 },{ 87, 5, 0, 385 },{ 83, 5, 0, 25 },{ 91, 5, 0, 6145 },
  { 81, 5, 0, 7 },{ 89, 5, 0, 1537 },{ 85, 5, 0, 97 },{ 93, 5, 0, 24577 },{ 80, 5, 0, 4 },
  { 88, 5, 0, 769 },{ 84, 5, 0, 49 },{ 92, 5, 0, 12289 },{ 82, 5, 0, 13 },{ 90, 5, 0, 3073 },
  { 86, 5, 0, 193 },{ 192, 5, 0, 24577 }
};

/* ==== 0x01030624  (file offset 0x30624)  huft_build ================================================== */
/* zlib 1.1.4's huft_build(b, n, s, d, e, t, m, hp, hn, v) (inftrees.c, Mark Adler): builds inflate's
   multi-level Huffman decoding tables for the n code lengths at b (s simple codes, the rest looked up in
   the base and extra-bit lists d and e) in the space hp (*hn entries used, at most MANY 1440), the first
   table into *t and its lookup bits into *m (bounded by the shortest and longest code), v the values in
   bit-length order. Returns 0 (Z_OK), -3 (Z_DATA_ERROR) for over-subscribed lengths or too many entries,
   -5 (Z_BUF_ERROR) for an incomplete set whose longest code is not 1 (the tables still built); all-zero
   lengths give *t NULL, *m 0 and 0. The entries' exop: 0 a literal, 0x60 (32 + 64) the end of block, e +
   0x50 (16 + 64) a length or distance, 0xc0 (128 + 64) an invalid code; a link to a subtable holds its
   bits. The pad halfword is left as it was (in the binary, the stack's). The version is 1.1.4: 1.1.3
   returned Z_MEM_ERROR (-4) on the MANY overflow, 1.1.4 Z_DATA_ERROR; inflateInit2_ checks its version
   argument against ZLIB_VERSION "1.1.4" (0x0104004C). zlib's C4 clear of c[] (16 stores) is a loop here.
   Called by inflate_trees_bits and inflate_trees_dynamic (with cplens / cplext and cpdist / cpdext).
   Evidence: 0x01030624 - 0x01030a48 (the 16 `str` of 0, `cmp ..., #0x5a0` and the `mvn r0, #2` returns,
   the exop bytes 0xc0 / 0x60 / + 0x50, `mvn r0, #4`). */
int32 huft_build(uint32 *b,uint32 n,uint32 s,const uint32 *d,const uint32 *e,inflate_huft **t,uint32 *m,
                 inflate_huft *hp,uint32 *hn,uint32 *v)

{
  uint32 a;               /* counter for codes of length k */
  uint32 c[16];           /* bit length count table */
  uint32 f;               /* i repeats in table every f entries */
  int32 g;                /* maximum code length */
  int32 h;                /* table level */
  uint32 i;               /* counter, current code */
  uint32 j;               /* counter */
  int32 k;                /* number of bits in current code */
  int32 l;                /* bits per table (returned in m) */
  uint32 mask;            /* (1 << w) - 1 */
  uint32 *p;              /* pointer into c[], b[], or v[] */
  inflate_huft *q;        /* points to current table */
  inflate_huft r;         /* table entry for structure assignment */
  inflate_huft *u[15];    /* table stack */
  int32 w;                /* bits before this table == (l * h) */
  uint32 x[16];           /* bit offsets, then code stack */
  uint32 *xp;             /* pointer into x */
  int32 y;                /* number of dummy codes added */
  uint32 z;               /* number of entries in current table */

  /* generate counts for each bit length */
  for (i = 0; i < 16; i++)
    c[i] = 0;
  p = b;
  i = n;
  do {
    c[*p++]++;
  } while (--i);
  if (c[0] == n) {
    *t = NULL;
    *m = 0;
    return 0;
  }

  /* find minimum and maximum length, bound *m by those */
  l = (int32)*m;
  for (j = 1; j <= 15; j++)
    if (c[j])
      break;
  k = (int32)j;
  if ((uint32)l < j)
    l = (int32)j;
  for (i = 15; i; i--)
    if (c[i])
      break;
  g = (int32)i;
  if ((uint32)l > i)
    l = (int32)i;
  *m = (uint32)l;

  /* adjust last length count to fill out codes, if needed */
  for (y = 1 << j; j < i; j++, y <<= 1)
    if ((y -= (int32)c[j]) < 0)
      return -3;
  if ((y -= (int32)c[i]) < 0)
    return -3;
  c[i] += (uint32)y;

  /* generate starting offsets into the value table for each length */
  x[1] = j = 0;
  p = c + 1;
  xp = x + 2;
  while (--i)
    *xp++ = (j += *p++);

  /* make a table of values in order of bit lengths */
  p = b;
  i = 0;
  do {
    if ((j = *p++) != 0)
      v[x[j]++] = i;
  } while (++i < n);
  n = x[g];

  /* generate the Huffman codes and for each, make the table entries */
  x[0] = i = 0;
  p = v;
  h = -1;
  w = -l;
  u[0] = NULL;
  q = NULL;
  z = 0;
  for (; k <= g; k++) {
    a = c[k];
    while (a--) {
      /* make tables up to the required level */
      while (k > w + l) {
        h++;
        w += l;
        z = (uint32)(g - w);
        z = z > (uint32)l ? (uint32)l : z;
        if ((f = 1u << (j = (uint32)(k - w))) > a + 1) {
          f -= a + 1;
          xp = c + k;
          if (j < z)
            while (++j < z) {
              if ((f <<= 1) <= *++xp)
                break;
              f -= *xp;
            }
        }
        z = 1u << j;
        if (*hn + z > 1440)
          return -3;   /* overflow of MANY */
        u[h] = q = hp + *hn;
        *hn += z;
        if (h) {
          /* connect to the last table */
          x[h] = i;
          r.bits = (uint8)l;
          r.exop = (uint8)j;
          j = i >> (w - l);
          r.base = (uint32)(q - u[h - 1] - j);
          u[h - 1][j] = r;
        }
        else
          *t = q;
      }

      /* set up the table entry in r */
      r.bits = (uint8)(k - w);
      if (p >= v + n)
        r.exop = 128 + 64;   /* out of values: an invalid code */
      else if (*p < s) {
        r.exop = (uint8)(*p < 256 ? 0 : 32 + 64);   /* 256 is the end of block */
        r.base = *p++;
      }
      else {
        r.exop = (uint8)(e[*p - s] + 16 + 64);
        r.base = d[*p++ - s];
      }

      /* fill code-like entries with r */
      f = 1u << (k - w);
      for (j = i >> w; j < z; j += f)
        q[j] = r;

      /* backwards increment the k-bit code i */
      for (j = 1u << (k - 1); i & j; j >>= 1)
        i ^= j;
      i ^= j;

      /* back up over finished tables */
      mask = (1u << w) - 1;
      while ((i & mask) != x[h]) {
        h--;
        w -= l;
        mask = (1u << w) - 1;
      }
    }
  }
  return y != 0 && g != 1 ? -5 : 0;
}

/* ==== 0x0103278C  (file offset 0x3278C)  inflate_trees_bits ========================================== */
/* zlib 1.1.4's inflate_trees_bits(c, bb, tb, hp, z) (inftrees.c, Mark Adler): the bit-length code tree
   of a dynamic block, from the 19 code lengths c: a work area of 19 words from the stream's zalloc
   (Z_MEM_ERROR, -4, without one), huft_build(c, 19, 19, NULL, NULL, tb, bb, hp, &hn, v), then z->msg
   "oversubscribed dynamic bit lengths tree" on Z_DATA_ERROR, or "incomplete dynamic bit lengths tree"
   and Z_DATA_ERROR (-3) when the set is incomplete (Z_BUF_ERROR) or *bb came back 0; the work area
   freed through zfree. Called by inflate_blocks (mode BTREE). Evidence: 0x0103278c -
   0x0103284c (`mov r1, #0x13` / `mov r2, #4` / `blx r3`, `bl 0x01030624`, `cmn r0, #3`, `cmn r7, #5` /
   `ldrne r0, [r6]`, `str r0, [r4, #0x18]`, `ldr r2, [r4, #0x24]!` / `blx r2`). */
int32 inflate_trees_bits(uint32 *c,uint32 *bb,inflate_huft **tb,inflate_huft *hp,z_stream *z)

{
  int32 r;
  uint32 hn = 0;   /* hufts used in space */
  uint32 *v;       /* work area for huft_build */

  v = (uint32 *)(*z->zalloc)(z->opaque,19,sizeof(uint32));
  if (v == NULL)
    return -4;   /* Z_MEM_ERROR */
  r = huft_build(c,19,19,NULL,NULL,tb,bb,hp,&hn,v);
  if (r == -3)
    z->msg = (char *)STRING_OVERSUBSCRIBED_DYNAMIC_BIT_LENGTHS_TREE;
  else if (r == -5 || *bb == 0) {
    z->msg = (char *)STRING_INCOMPLETE_DYNAMIC_BIT_LENGTHS_TREE;
    r = -3;
  }
  (*z->zfree)(z->opaque,v);
  return r;
}

/* ==== 0x01032858  (file offset 0x32858)  inflate_trees_dynamic ======================================= */
/* zlib 1.1.4's inflate_trees_dynamic(nl, nd, c, bl, bd, tl, td, hp, z) (inftrees.c, Mark Adler): the
   literal / length and distance trees of a dynamic block from the nl + nd code lengths c: a work area
   of 288 words from zalloc (Z_MEM_ERROR, -4, without one); huft_build of the literal / length tree (257
   simple codes, cplens / cplext) and, when it succeeded with *bl not 0, of the distance tree (cpdist /
   cpdext) into the same space; on a failure z->msg is set ("oversubscribed" for Z_DATA_ERROR, else
   "incomplete" with Z_DATA_ERROR; for the distance tree "empty distance tree with lengths" when *bd is
   0 and nl is above 257, Z_MEM_ERROR passed on as it is; PKZIP_BUG_WORKAROUND off, as the binary), the
   work area freed through zfree and the code returned. Called by inflate_blocks (mode
   DTREE). Evidence: 0x01032858 - 0x010329fc (`mov r1, #0x120` / `mov r2, #4`, the two `bl 0x01030624`,
   the `cmn #3` / `cmn #5` / `cmn #4` tests, `cmp r6, #0x100` / `cmphi r6, #0x101`). */
int32 inflate_trees_dynamic(uint32 nl,uint32 nd,uint32 *c,uint32 *bl,uint32 *bd,inflate_huft **tl,
                            inflate_huft **td,inflate_huft *hp,z_stream *z)

{
  int32 r;
  uint32 hn = 0;   /* hufts used in space */
  uint32 *v;       /* work area for huft_build */

  /* allocate work area */
  v = (uint32 *)(*z->zalloc)(z->opaque,288,sizeof(uint32));
  if (v == NULL)
    return -4;   /* Z_MEM_ERROR */

  /* build literal/length tree */
  r = huft_build(c,nl,257,INFLATE_CPLENS,
                 INFLATE_CPLEXT,tl,bl,hp,&hn,v);
  if (r != 0 || *bl == 0) {
    if (r == -3)
      z->msg = (char *)STRING_OVERSUBSCRIBED_LITERAL_SLASH_LENGTH_TREE;
    else if (r != -4) {
      z->msg = (char *)STRING_INCOMPLETE_LITERAL_SLASH_LENGTH_TREE;
      r = -3;
    }
    (*z->zfree)(z->opaque,v);
    return r;
  }

  /* build distance tree */
  r = huft_build(c + nl,nd,0,INFLATE_CPDIST,
                 INFLATE_CPDEXT,td,bd,hp,&hn,v);
  if (r != 0 || (*bd == 0 && nl > 257)) {
    if (r == -3)
      z->msg = (char *)STRING_OVERSUBSCRIBED_DISTANCE_TREE;
    else if (r == -5) {
      z->msg = (char *)STRING_INCOMPLETE_DISTANCE_TREE;
      r = -3;
    }
    else if (r != -4) {
      z->msg = (char *)STRING_EMPTY_DISTANCE_TREE_WITH_LENGTHS;
      r = -3;
    }
    (*z->zfree)(z->opaque,v);
    return r;
  }

  /* done */
  (*z->zfree)(z->opaque,v);
  return 0;
}

/* ==== 0x01032A28  (file offset 0x32A28)  inflate_trees_fixed ========================================= */
/* zlib 1.1.4's inflate_trees_fixed(bl, bd, tl, td, z) (inftrees.c, Mark Adler; BUILDFIXED off, so the
   tables are inffixed.h's): *bl = fixed_bl 9, *bd = fixed_bd 5, *tl = fixed_tl (0x010413DC, 512
   entries), *td = fixed_td (0x010423DC, 32 entries); returns Z_OK. z is not read (zlib's own code does
   not use it either without BUILDFIXED). Called by inflate_blocks (a fixed block).
   Evidence: 0x01032a28 - 0x01032a54 (`mov ip, #9` / `mov r0, #5`, the two `add ..., pc, ...` / `str`,
   `mov r0, #0`); the tables match inffixed.h. */
int32 inflate_trees_fixed(uint32 *bl,uint32 *bd,inflate_huft **tl,inflate_huft **td,z_stream *z)

{
  *bl = 9;   /* fixed_bl */
  *bd = 5;   /* fixed_bd */
  *tl = (inflate_huft *)INFLATE_FIXED_TL;   /* fixed_tl */
  *td = (inflate_huft *)INFLATE_FIXED_TD;   /* fixed_td */
  return 0;
}
