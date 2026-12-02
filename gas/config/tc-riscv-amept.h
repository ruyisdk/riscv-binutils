/* Explicitly typed AME operand parsing.
   Copyright (C) 2026 Free Software Foundation, Inc.
   This file is part of GAS, distributed under GPL version 3 or
   (at your option) any later version.  See COPYING3.  */

struct amept_operand
{
  unsigned int reg, type, group, slot, kc;
  bool acc, has_slot;
};

static void
amept_skip_space (char **p)
{
  while (is_whitespace (**p))
    ++*p;
}

static bool
amept_number (char **p, unsigned int limit, unsigned int *value)
{
  char *end;
  unsigned long n;
  if (!ISDIGIT (**p))
    return false;
  n = strtoul (*p, &end, 10);
  if (n > limit)
    return false;
  *p = end;
  *value = n;
  return true;
}

static bool
amept_parse_untyped (char **p, struct amept_operand *operand)
{
  memset (operand, 0, sizeof (*operand));
  operand->group = 1;
  amept_skip_space (p);
  if (strncmp (*p, "sc", 2) == 0 && ((*p)[2] == '0' || (*p)[2] == '1')
      && ((*p)[3] == 'a' || (*p)[3] == 'b'))
    {
      operand->reg = 2 * ((*p)[2] - '0') + ((*p)[3] - 'a');
      *p += 4;
    }
  else
    {
      operand->acc = strncmp (*p, "acc", 3) == 0;
      if (operand->acc)
	*p += 3;
      else if (**p == 'm')
	++*p;
      else
	return false;
      if (!amept_number (p, operand->acc ? 7 : 31, &operand->reg))
	return false;
    }
  if (**p == 'x')
    {
      ++*p;
      if (operand->acc || !amept_number (p, 4, &operand->group)
	  || (operand->group != 2 && operand->group != 4))
	return false;
    }
  return operand->reg % operand->group == 0
	 && operand->reg + operand->group <= (operand->acc ? 8 : 32);
}

static bool
amept_parse_operand_kind (char **p, struct amept_operand *operand, bool elementwise)
{
  char *start;
  unsigned int width, columns;
  if (!amept_parse_untyped (p, operand))
    return false;
  if (**p == '[')
    {
      ++*p;
      operand->has_slot = true;
      if (operand->group != 1
	  || !amept_number (p, 7, &operand->slot) || **p != ']')
	return false;
      ++*p;
    }
  if (**p != '.')
    return false;
  start = ++*p;
  while (ISALNUM (**p))
    ++*p;
  for (operand->type = 0; operand->type < 32; ++operand->type)
    {
      const char *name = amept_type_name (operand->type);
      if (name && strlen (name) == (size_t) (*p - start)
	  && strncmp (start, name, *p - start) == 0)
	break;
    }
  width = amept_type_width (operand->type);
  if (elementwise)
    return width && !operand->acc && operand->group == 1 && !operand->has_slot;
  if (!width || (!operand->acc && operand->has_slot && width >= 16))
    return false;
  if (!operand->acc && !operand->has_slot)
    {
      columns = 16 * operand->group;
      if (columns < width || columns % width != 0)
	return false;
      for (operand->kc = 0; (width << operand->kc) < columns;
	   ++operand->kc)
	;
    }
  return amept_operand_valid (operand->reg, operand->type, operand->kc,
			      operand->slot, operand->acc, true);
}

static bool
amept_parse_operand (char **p, struct amept_operand *operand)
{
  return amept_parse_operand_kind (p, operand, false);
}

static bool
amept_comma (char **p)
{
  amept_skip_space (p);
  if (**p != ',')
    return false;
  ++*p;
  return true;
}

static bool
amept_parse_red (char **p, insn_t *word)
{
  struct amept_operand dst, src;
  if (!amept_parse_operand (p, &dst) || !amept_comma (p)
      || !amept_parse_operand (p, &src) || dst.kc || src.kc)
    return false;
  amept_skip_space (p);
  if (**p == ',')
    {
      const char *rm = amept_round_name (0, dst.type >= 16);
      ++*p;
      amept_skip_space (p);
      if (strncmp (*p, rm, 3) != 0)
	return false;
      *p += 3;
      amept_skip_space (p);
    }
  *word |= (insn_t) dst.reg << 7 | (insn_t) src.reg << 15
	   | (insn_t) (2 * dst.acc + src.acc) << 37
	   | (insn_t) dst.type << 39 | (insn_t) src.type << 48
	   | (insn_t) src.slot << 53 | (insn_t) dst.slot << 61;
  return **p == '\0' && amept_valid_red (*word);
}

static bool
amept_parse_copy (char **p, insn_t *word)
{
  struct amept_operand dst, src;
  unsigned int type, kc = 0;
  if (!amept_parse_untyped (p, &dst) || !amept_comma (p)
      || !amept_parse_untyped (p, &src))
    return false;
  if (dst.acc || src.acc)
    {
      if ((!dst.acc && dst.group != 2) || (!src.acc && src.group != 2))
	return false;
      type = 9;
    }
  else
    {
      if (dst.group != src.group)
	return false;
      type = 7;
      kc = dst.group == 4 ? 2 : dst.group == 2 ? 1 : 0;
    }
  *word |= (insn_t) dst.reg << 7 | (insn_t) src.reg << 15
	   | (insn_t) (2 * dst.acc + src.acc) << 25
	   | (insn_t) type << 39 | (insn_t) type << 48 | (insn_t) kc << 58;
  amept_skip_space (p);
  return **p == '\0' && amept_valid_copy (*word);
}

static bool
amept_parse_aux32 (char **p, insn_t *word)
{
  struct amept_operand matrix;
  unsigned int op = amept_field (*word, 25, 127);
  unsigned int bank = op >= 52 ? 0 : op == 48 ? 1 : 2;
  bool extract = bank == 0 && op < 56;
  unsigned int scalar = 0, index = 0;
  amept_skip_space (p);
  if (extract && (!reg_lookup (p, RCLASS_GPR, &scalar) || !amept_comma (p)))
    return false;
  if (!amept_parse_untyped (p, &matrix) || matrix.acc
      || (bank != 2 && matrix.group != 1))
    return false;
  if (!extract && bank != 2)
    {
      if (!amept_comma (p))
	return false;
      amept_skip_space (p);
      if (!reg_lookup (p, RCLASS_GPR, &scalar))
	return false;
    }
  if (bank == 0)
    {
      if (!amept_comma (p))
	return false;
      amept_skip_space (p);
      if (!reg_lookup (p, RCLASS_GPR, &index))
	return false;
    }
  *word |= (insn_t) (extract ? scalar : matrix.reg) << 7
	   | (insn_t) (extract ? matrix.reg : scalar) << 15
	   | (insn_t) index << 20;
  if (bank == 2)
    *word |= (insn_t) (matrix.group == 4 ? 2 : matrix.group == 2 ? 1 : 0) << 20;
  amept_skip_space (p);
  return **p == '\0' && amept_valid_aux32 (*word, xlen);
}

static bool
amept_parse (char **p, insn_t *word)
{
  struct amept_operand dst, a, b;
  bool short_form = riscv_insn_length (*word) == 4;
  bool scaled = !short_form && amept_field (*word, 25, 127) >= 2;
  if (short_form)
    *word = AMEPT_MM_MATCH | ((insn_t) amept_field (*word, 29, 1) << 25);
  bool cvt = amept_field (*word, 12, 7) == 2;
  bool floating;
  unsigned int rm, sat = 0, kc;
  if (!amept_parse_operand (p, &dst) || !amept_comma (p)
      || !amept_parse_operand (p, &a))
    return false;
  if (cvt)
    {
      if (dst.kc != a.kc)
	return false;
      kc = a.kc;
      *word |= (insn_t) (2 * dst.acc + a.acc) << 25;
      *word |= (insn_t) dst.slot << 61 | (insn_t) a.slot << 53;
    }
  else
    {
      if (!dst.acc || dst.has_slot || a.acc || a.has_slot || !amept_comma (p)
	  || !amept_parse_operand (p, &b) || b.acc || b.has_slot
	  || a.kc != b.kc)
	return false;
      kc = a.kc;
      *word |= (insn_t) b.reg << 20 | (insn_t) b.type << 53;
    }
  if (scaled)
    {
      unsigned int pair = 0;
      for (unsigned int i = 0; i < 2; ++i)
	{
	  unsigned int index;
	  if (!amept_comma (p))
	    return false;
	  amept_skip_space (p);
	  if (strncmp (*p, "sc", 2) != 0 || ((*p)[2] != '0' && (*p)[2] != '1')
	      || (*p)[3] != (i ? 'b' : 'a') || (*p)[4] != '[')
	    return false;
	  unsigned int selected = (*p)[2] - '0';
	  if (i && selected != pair)
	    return false;
	  pair = selected;
	  *p += 5;
	  if (!amept_number (p, 3, &index) || *(*p)++ != ']')
	    return false;
	  *word |= (insn_t) index << (i ? 61 : 37);
	}
      *word |= (insn_t) pair << 63;
    }
  floating = dst.type >= 16 || a.type >= 16;
  rm = floating ? 7 : 0;
  amept_skip_space (p);
  if (**p == ',')
    {
      char *start;
      size_t len;
      ++*p;
      amept_skip_space (p);
      start = *p;
      while (ISALPHA (**p))
	++*p;
      len = *p - start;
      if (len == 3 && strncmp (start, "sat", 3) == 0)
	sat = 1;
      else
	{
	  for (rm = 0; rm < 8; ++rm)
	    {
	      const char *name = amept_round_name (rm, floating);
	      if (name && strlen (name) == len
		  && strncmp (start, name, len) == 0)
		break;
	    }
	  if (rm == 8)
	    return false;
	  amept_skip_space (p);
	  if (**p == ',')
	    {
	      ++*p;
	      amept_skip_space (p);
	      if (strncmp (*p, "sat", 3) != 0)
		return false;
	      *p += 3;
	      sat = 1;
	    }
	}
    }
  amept_skip_space (p);
  *word |= (insn_t) dst.reg << 7 | (insn_t) a.reg << 15
	   | (insn_t) dst.type << 39 | (insn_t) a.type << 48
	   | (insn_t) kc << 58 | (insn_t) rm << 44 | (insn_t) sat << 47;
  if (**p != '\0' || !amept_valid (*word))
    return false;
  if (short_form)
    {
      *word = amept_shorten_mm (*word);
      return *word != 0;
    }
  return true;
}

static bool
amept_parse_ew (char **p, insn_t *word)
{
  struct amept_operand dst, a, b;
  unsigned int op = amept_field (*word, 26, 63);
  unsigned int kind = 0, reg = 0, type = 0, high = 0;
  unsigned int rm, sat, mod = 0, last_option = 0;
  bool acc = amept_field (*word, 25, 1);
  bool floating;
  if (!amept_parse_operand_kind (p, &dst, !acc) || !amept_comma (p)
      || !amept_parse_operand_kind (p, &a, !acc)
      || (acc && (!dst.acc || dst.has_slot || !a.acc || a.has_slot)))
    return false;
  floating = a.type >= 16;
  rm = floating && amept_ew_rounds (op) ? 7 : 0;
  sat = op == AMEPT_EW_SMUL
	|| (amept_ew_rounds (op) && a.type >= 16 && a.type <= 18);
  if (!amept_ew_unary (op))
    {
      if (!amept_comma (p))
	return false;
      amept_skip_space (p);
      /* Try the typed operand without consuming a possible absolute symbol.  */
      char *end = *p;
      if (amept_parse_operand_kind (&end, &b, !acc))
	{
	  if (acc && (b.kc != 0 || (b.acc && b.has_slot)))
	    return false;
	  *p = end;
	  reg = b.reg;
	  type = b.type;
	  if (acc)
	    {
      kind = b.acc ? 0 : 4;
	      high = b.slot;
	    }
	}
      else
	{
	  type = a.type;
	  if (op == AMEPT_EW_MUL2EXP)
	    for (type = 0; amept_type_width (type) < amept_type_width (a.type);
		 type += 2)
	      ;
	  if (reg_lookup (p, RCLASS_GPR, &reg))
    kind = 1;
	  else
	    {
	      expressionS immediate;
	      my_getExpression (&immediate, *p, false);
	      if (immediate.X_op != O_constant
		  || immediate.X_add_number < -64 || immediate.X_add_number > 63)
		return false;
	      *p = expr_parse_end;
      kind = 2;
	      reg = immediate.X_add_number & 31;
	      high = ((unsigned int) immediate.X_add_number >> 5) & 3;
	    }
	}
    }
  amept_skip_space (p);
  while (**p == ',')
    {
      char *start;
      size_t len;
      unsigned int option;
      ++*p;
      amept_skip_space (p);
      start = *p;
      while (ISALPHA (**p))
	++*p;
      len = *p - start;
      if (len == 3 && strncmp (start, "sat", 3) == 0)
	{
	  option = 2;
	  sat = 1;
	}
      else if (len == 3 && strncmp (start, "mod", 3) == 0)
	{
	  option = 3;
	  mod = 1;
	}
      else
	{
	  option = 1;
	  for (rm = 0; rm < 8; ++rm)
	    {
	      const char *name = amept_round_name (rm, floating);
	      if (name && strlen (name) == len && strncmp (start, name, len) == 0)
		break;
	    }
	  if (rm == 8)
	    return false;
	}
      if (option <= last_option)
	return false;
      last_option = option;
      amept_skip_space (p);
    }
  if (mod && (op != AMEPT_EW_MUL2EXP || floating))
    return false;
  unsigned int broadcast = amept_field (*word, 58, 7);
  if (broadcast && kind != 4)
    return false;
  if (broadcast)
    kind = broadcast;
  *word |= (insn_t) dst.reg << 7 | (insn_t) a.reg << 15 | (insn_t) reg << 20
	   | (insn_t) kind << 58 | (insn_t) dst.type << 39 | (insn_t) rm << 44
	   | (insn_t) sat << 47 | (insn_t) a.type << 48 | (insn_t) type << 53
	   | (insn_t) mod << 26;
  if (kind == 2)
    *word |= (insn_t) high << 37;
  else if (acc)
    *word |= (insn_t) high << 61;
  return **p == '\0' && (acc ? amept_valid_acc_ew (*word, xlen)
			    : amept_valid_ew (*word, xlen));
}

static bool
amept_parse32 (char **p, insn_t *word)
{
  bool long_form = riscv_insn_length (*word) == 8;
  unsigned int op = amept_field (*word, 25, 127);
  unsigned int selector = amept_field (*word, 20, 31);
  bool special = !long_form && op == 48;
  unsigned int bank = long_form ? (op & 4 ? 5 : 4)
    : special ? (selector < 2 ? 7 : 6) : op >= 32 ? 5 : 4;
  if (special)
    op = selector < 2 ? selector : selector - 4;
  struct amept_operand matrix;
  unsigned int base, stride = 0;
  bool acc = bank == 5 || bank == 7 || (bank == 6 && op >= 2);

  amept_skip_space (p);
  if (bank == 7 && op == 1)
    return **p == '\0';
  if (!amept_parse_untyped (p, &matrix) || matrix.acc != acc
      || (bank != 4 && matrix.group != 1))
    return false;
  unsigned int group = matrix.group;
  *word |= (insn_t) matrix.reg << 7;
  if (bank == 7)
    {
      amept_skip_space (p);
      return **p == '\0' && amept_valid32 (*word);
    }
  if (!amept_comma (p))
    return false;
  amept_skip_space (p);
  if (**p != '(')
    return false;
  ++*p;
  amept_skip_space (p);
  if (!reg_lookup (p, RCLASS_GPR, &base))
    return false;
  amept_skip_space (p);
  if (**p != ')')
    return false;
  ++*p;
  amept_skip_space (p);
  if (bank != 6)
    {
      if (amept_comma (p))
	{
	  amept_skip_space (p);
	  if (!reg_lookup (p, RCLASS_GPR, &stride))
	    return false;
	}
      /* Only full strided and transposing M loads default LD to x0.  */
      else if (bank != 4 || (long_form ? op != 0 && op != 2 : op >= 16))
	return false;
    }
  *word |= (insn_t) base << 15 | (insn_t) stride << 20;
  if (bank == 4 && long_form)
    *word |= (insn_t) (group == 4 ? 2 : group == 2 ? 1 : 0) << 39;
  if (bank == 4 && !long_form)
    {
      static const unsigned int groups[8] = {1, 2, 4, 1, 2, 4, 2, 4};
      if (group != groups[op & 7])
	return false;
    }
  amept_skip_space (p);
  return **p == '\0' && (long_form ? amept_valid_partial (*word)
			       : amept_valid32 (*word));
}
