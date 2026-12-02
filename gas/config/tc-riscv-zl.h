/* Operand validation for experimental xzl0p1.  */
static bool
zl_parse_operand (char code, char **arg, insn_t *word,
		  expressionS *imm_expr, bfd_reloc_code_real_type *imm_reloc)
{
  expressionS expression;
  int64_t value;
  char *p = *arg;
  unsigned int regno;
  bfd_reloc_code_real_type reloc = BFD_RELOC_UNUSED;
  bool modifier = false;
  if (code == 'd')
    {
      if (!reg_lookup (&p, RCLASS_GPR, &regno))
	return false;
      *word |= riscv_zl_encode (code, regno);
      *arg = p;
      return true;
    }

  if (code == 'U' && *p == '%')
    {
      if (strncmp (p, "%xzl_lo32(", 10) == 0
	  && (*word & UINT64_C (0xf0000007f)) == ZL48 (0, 0))
	{
	  reloc = BFD_RELOC_RISCV_XZL_LO32;
	  p += 10;
	}
      else if (strncmp (p, "%xzl_pcrel_lo32(", 16) == 0
	       && (*word & UINT64_C (0xf0000007f))
		  == ZL48 (0, 0) + (UINT64_C (2) << 34))
	{
	  reloc = BFD_RELOC_RISCV_XZL_PCREL_LO32;
	  p += 16;
	}
      else if (strncmp (p, "%xzl_pcrel_hi32(", 16) == 0
	       && (*word & UINT64_C (0xf0000007f))
		  == ZL48 (0, 0) + (UINT64_C (3) << 34))
	{
	  reloc = BFD_RELOC_RISCV_XZL_PCREL_HI32;
	  p += 16;
	}
      else
	return false;
      modifier = true;
    }
  my_getExpression (&expression, p, modifier);
  if (modifier && *expr_parse_end != ')')
    return false;
  if (expression.X_op == O_symbol)
    {
      if (!modifier)
	switch (code)
	  {
	  case 'U':
	    switch ((*word >> 34) & 3)
	      {
	      case 0: reloc = BFD_RELOC_RISCV_XZL_ABS32; break;
	      case 1: reloc = BFD_RELOC_RISCV_XZL_HI32; break;
	      case 2: reloc = BFD_RELOC_RISCV_XZL_PCREL32; break;
	      default: return false;
	      }
	    break;
	  case 'V': reloc = (*word & (UINT64_C (1) << 37))
			     ? BFD_RELOC_RISCV_XZL_PCREL46
			     : BFD_RELOC_RISCV_XZL_ABS46; break;
	  case 'I': reloc = BFD_RELOC_RISCV_XZL_I26; break;
	  case 'S': reloc = BFD_RELOC_RISCV_XZL_S26; break;
	  case 'P': reloc = BFD_RELOC_RISCV_XZL_P30; break;
	  case 'J': reloc = BFD_RELOC_RISCV_XZL_J32; break;
	  case 'K': reloc = BFD_RELOC_RISCV_XZL_J48; break;
	  case 'R': reloc = BFD_RELOC_RISCV_XZL_R23; break;
	  case 'T': reloc = BFD_RELOC_RISCV_XZL_T26; break;
	  case 'B': reloc = BFD_RELOC_RISCV_XZL_B21; break;
	  case 'C': reloc = BFD_RELOC_RISCV_XZL_C21; break;
	  case 'D': reloc = BFD_RELOC_RISCV_XZL_D21; break;
	  default: return false;
	  }
      *imm_expr = expression;
      *imm_reloc = reloc;
      *arg = expr_parse_end + modifier;
      return true;
    }
  if (modifier)
    return false;
  if (expression.X_op != O_constant)
    return false;
  value = expression.X_add_number;
  switch (code)
    {
    case 'U':
      if (value < INT32_MIN || (value >= 0 && (uint64_t) value > UINT32_MAX))
	return false;
      break;
    case 'b':
    case 'p':
      if (value < 0 || value >= xlen)
	return false;
      break;
    case 'n':
      if (value < 1 || value + riscv_zl_extract ('p', *word) > xlen)
	return false;
      --value;
      break;
    case 'l':
      if (((*word >> 12) & 7) >= 6)
	{
	  if (value < 0 || value > UINT16_MAX)
	    return false;
	  break;
	}
      if (!riscv_zl_fits (code, value))
	return false;
      break;
    case 'h':
      {
	int64_t low = ((*word >> 12) & 7) >= 6
		      ? (int64_t) riscv_zl_extract ('l', *word)
		      : riscv_zl_signed ('l', *word);
	if (value < low || value > low + 255)
	  return false;
	value -= low;
	break;
      }
    case 'q':
      if (value < 0 || value > 1023)
	return false;
      break;
    case 'z':
      if (value != 1 && value != 2 && value != 4)
	return false;
      value = value == 4 ? 2 : value == 2;
      break;
    default:
      if (!riscv_zl_fits (code, value))
	return false;
      break;
    }
  *word |= riscv_zl_encode (code, value);
  *arg = expr_parse_end;
  return true;
}
