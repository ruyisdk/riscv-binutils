/* Experimental Zl encoding helpers, draft 65c377a.
   Copyright (C) 2026 Free Software Foundation, Inc.
   This file is part of GNU Binutils, distributed under GPL version 3
   or (at your option) any later version.  */

#ifndef RISCV_ZL_H
#define RISCV_ZL_H

#define ZL48(g, m) (UINT64_C (0x1f) | ((uint64_t) (g) << 5) \
		    | ((uint64_t) (m) << 32))
#define ZL64(g, m) (ZL48 (g, 3) | ((uint64_t) (m) << 34))
#define ZL_MASK48 UINT64_C (0xffffffffffff)
#define ZL_MASK64 UINT64_MAX

static inline unsigned int
riscv_zl_insn_length (uint64_t word)
{
  if ((word & 31) != 31)
    return riscv_insn_length (word);
  if (((word >> 32) & 3) != 3)
    return 6;
  /* The reserved length selector is not an 80-bit Zl instruction.  */
  return ((word >> 34) & 7) != 7 ? 8 : 0;
}

struct riscv_zl_slice
{
  unsigned char src, dst, width;
};

struct riscv_zl_field
{
  char code;
  unsigned char bits, align;
  struct riscv_zl_slice slices[5];
};

/* Immediate bits are listed independently of the fixed opcode bits.  */
static const struct riscv_zl_field riscv_zl_fields[] =
{
  {'U', 32, 0, {{12,12,20}, {0,36,12}}},
  {'V', 46, 0, {{12,12,19}, {45,31,1}, {0,38,12}, {31,50,14}}},
  {'I', 26, 0, {{0,20,11}, {25,31,1}, {11,34,14}}},
  {'S', 26, 0, {{0,7,5}, {5,25,6}, {25,31,1}, {11,34,14}}},
  {'P', 30, 0, {{0,16,15}, {29,31,1}, {15,34,14}}},
  {'J', 32, 1, {{12,12,8}, {11,20,1}, {1,21,10}, {31,31,1}, {20,34,11}}},
  {'K', 48, 1, {{12,12,8}, {11,20,1}, {1,21,10}, {47,31,1}, {20,37,27}}},
  {'R', 23, 0, {{0,20,11}, {22,31,1}, {11,34,11}}},
  {'T', 26, 0, {{0,12,3}, {3,20,11}, {25,31,1}, {14,34,11}}},
  {'B', 21, 1, {{11,7,1}, {1,8,4}, {5,25,6}, {20,31,1}, {12,40,8}}},
  {'C', 21, 1, {{11,7,1}, {1,8,4}, {20,31,1}, {5,34,6}, {12,40,8}}},
  {'D', 21, 1, {{11,7,1}, {1,8,4}, {20,31,1}, {5,37,6}, {12,43,8}}},
  {'i', 11, 0, {{0,20,11}}},
  {'j', 24, 0, {{0,20,11}, {11,51,13}}},
  {'k', 12, 0, {{0,20,11}, {11,63,1}}},
  {'b',  6, 0, {{0,20,5}, {5,34,1}}},
  {'d',  5, 0, {{0,34,5}}},
  {'p',  6, 0, {{0,51,6}}},
  {'n',  6, 0, {{0,57,6}}},
  {'l', 16, 0, {{0,20,11}, {11,59,5}}},
  {'h',  8, 0, {{0,51,8}}},
  {'q', 10, 0, {{0,53,10}}},
  {'z',  2, 0, {{0,51,2}}},
  {0, 0, 0, {{0,0,0}}}
};

static inline const struct riscv_zl_field *
riscv_zl_field (char code)
{
  const struct riscv_zl_field *field;
  for (field = riscv_zl_fields; field->code; ++field)
    if (field->code == code)
      return field;
  return NULL;
}

static inline uint64_t
riscv_zl_encode (char code, uint64_t value)
{
  const struct riscv_zl_field *field = riscv_zl_field (code);
  uint64_t result = 0;
  unsigned int i;
  for (i = 0; i < 5 && field->slices[i].width; ++i)
    {
      const struct riscv_zl_slice *s = field->slices + i;
      result |= ((value >> s->src) & ((UINT64_C (1) << s->width) - 1))
		<< s->dst;
    }
  return result;
}

static inline uint64_t
riscv_zl_extract (char code, uint64_t word)
{
  const struct riscv_zl_field *field = riscv_zl_field (code);
  uint64_t result = 0;
  unsigned int i;
  for (i = 0; i < 5 && field->slices[i].width; ++i)
    {
      const struct riscv_zl_slice *s = field->slices + i;
      result |= ((word >> s->dst) & ((UINT64_C (1) << s->width) - 1))
		<< s->src;
    }
  return result;
}

static inline int64_t
riscv_zl_signed (char code, uint64_t word)
{
  unsigned int bits = riscv_zl_field (code)->bits;
  uint64_t value = riscv_zl_extract (code, word);
  uint64_t sign = UINT64_C (1) << (bits - 1);
  return (int64_t) ((value ^ sign) - sign);
}

static inline bool
riscv_zl_fits (char code, int64_t value)
{
  const struct riscv_zl_field *field = riscv_zl_field (code);
  int64_t limit = INT64_C (1) << (field->bits - 1);
  return value >= -limit && value < limit
	 && !(value & ((INT64_C (1) << field->align) - 1));
}

#endif
