/*
 *      Copyright (C) 2026 Jean-Luc Barriere
 *
 *  This library is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU Lesser General Public License as published
 *  by the Free Software Foundation; either version 3, or (at your option)
 *  any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public License
 *  along with this library; see the file COPYING.  If not, write to
 *  the Free Software Foundation, 51 Franklin Street, Fifth Floor, Boston,
 *  MA 02110-1301 USA
 *  http://www.gnu.org/copyleft/gpl.html
 *
 */

#include "binary64.h"
#include <dragonbox/dragonbox.h>
#include <fast_float/fast_float.h>
#include <cmath>
#include <cstring>

#define BINARY64_NAN  "nan"
#define BINARY64_INF  "inf"
#define BINARY64_DOT  ".0"

namespace
{
  inline int digit_ascii(unsigned char c)
  {
    if (c >= '0' && c <= '9') return (c - '0');
    if (c >= 'a' && c <= 'f') return (c - 'a' + 10);
    if (c >= 'A' && c <= 'F') return (c - 'A' + 10);
    return (-1);
  }
}

/**
 * Fast equivalent to snprintf("%.15g") with no loss of precision
 */
char* bloc::double_to_chars(double val, char* buf, bool with_dot /*= false*/) noexcept
{
  // processing special cases (NaN, Inf, zero)
  if (std::isnan(val))
  {
    std::memcpy(buf, BINARY64_NAN, sizeof(BINARY64_NAN));
    return buf + sizeof(BINARY64_NAN) - 1;
  }
  if (std::isinf(val))
  {
    if (val < 0)
      *buf++ = '-';
    std::memcpy(buf, BINARY64_INF, sizeof(BINARY64_INF));
    return buf + sizeof(BINARY64_INF) - 1;
  }
  if (val == 0.0)
  {
    if (std::signbit(val))
      *buf++ = '-';
    *buf++ = '0';
    if (!with_dot)
      *buf = '\0';
    else
    {
      std::memcpy(buf, BINARY64_DOT, sizeof(BINARY64_DOT));
      buf += sizeof(BINARY64_DOT) - 1;
    }
    return buf;
  }

  // extract sign of val
  if (val < 0.0)
  {
    *buf++ = '-';
    val = -val;
  }
  auto dec = jkj::dragonbox::to_decimal(val);

  // Converting the mantissa to raw numbers
  char digits[24];
  char* digits_end = ulong64_to_chars(dec.significand, digits);
  unsigned num_digits = static_cast<unsigned>(digits_end - digits);

  // scientific exponent : 8.142 => { 8142 , -3 } => sci_exp = 0
  int sci_exp = dec.exponent + num_digits - 1;

  // standard rule %g : -5 < sci_exp < 15)
  if (sci_exp > -5 && sci_exp < 15)
  {
    if (sci_exp < 0)
    {
      // decimal less than zero : 0.000123
      unsigned pp = -(sci_exp + 1);
      *buf++ = '0';
      *buf++ = '.';
      std::memset(buf, 0x30, pp);
      buf += pp;
      std::memcpy(buf, digits, num_digits);
      buf += num_digits;
    }
    else
    {
      unsigned pp = sci_exp + 1;
      if (pp >= num_digits)
      {
        // integer value : 814200
        std::memcpy(buf, digits, num_digits);
        buf += num_digits;
        int zeros = sci_exp + 1 - num_digits;
        std::memset(buf, 0x30, zeros);
        buf += zeros;
        if (with_dot)
        {
          std::memcpy(buf, BINARY64_DOT, sizeof(BINARY64_DOT));
          buf += sizeof(BINARY64_DOT) - 1;
        }
      }
      else
      {
        // standard decimal : 8.142
        unsigned pp = sci_exp + 1;
        std::memcpy(buf, digits, pp);
        buf += pp;
        *buf++ = '.';
        int rem = num_digits - pp;
        std::memcpy(buf, digits + pp, rem);
        buf += rem;
      }
    }
  }
  else
  {
    // scientific notation : 1.1234e-22
    *buf++ = digits[0];
    if (num_digits > 1)
    {
      *buf++ = '.';
      std::memcpy(buf, digits + 1, num_digits - 1);
      buf += (num_digits - 1);
    }
    *buf++ = 'e';
    if (sci_exp >= 0)
      *buf++ = '+';
    else
    {
      *buf++ = '-';
      sci_exp = -sci_exp;
    }
    buf = ulong64_to_chars(static_cast<uint64_t>(sci_exp), buf);
  }

  *buf = '\0';
  return buf;
}

/**
 * Fast equivalent to stod
 */
bool bloc::chars_to_double(const char* beg, const char* end, double& val, const char** ptr /*= nullptr*/) noexcept
{
  while (beg < end && isspace_ascii(*beg))
    beg += 1;
  // fast conversion
  auto ret = fast_float::from_chars(beg, end, val);
  if (ptr)
    *ptr = ret.ptr;
  // test for error
  return (ret.ec == std::errc());
}

// table of pairs from "00" to "99"
static const char DIGITS_LUT[200] = {
  '0','0','0','1','0','2','0','3','0','4','0','5','0','6','0','7',
  '0','8','0','9','1','0','1','1','1','2','1','3','1','4','1','5',
  '1','6','1','7','1','8','1','9','2','0','2','1','2','2','2','3',
  '2','4','2','5','2','6','2','7','2','8','2','9','3','0','3','1',
  '3','2','3','3','3','4','3','5','3','6','3','7','3','8','3','9',
  '4','0','4','1','4','2','4','3','4','4','4','5','4','6','4','7',
  '4','8','4','9','5','0','5','1','5','2','5','3','5','4','5','5',
  '5','6','5','7','5','8','5','9','6','0','6','1','6','2','6','3',
  '6','4','6','5','6','6','6','7','6','8','6','9','7','0','7','1',
  '7','2','7','3','7','4','7','5','7','6','7','7','7','8','7','9',
  '8','0','8','1','8','2','8','3','8','4','8','5','8','6','8','7',
  '8','8','8','9','9','0','9','1','9','2','9','3','9','4','9','5',
  '9','6','9','7','9','8','9','9' };

/**
 * Fast equivalent to std::to_string(ULL)
 */
char* bloc::ulong64_to_chars(uint64_t uval, char* buf) noexcept
{
  char data[24];
  char *p = data + sizeof(data) - 1;

  // processing by pair of digit, and starting at the end
  while (uval >= 100)
  {
    const unsigned idx = (uval % 100) * 2;
    uval /= 100UL;
    *--p = DIGITS_LUT[idx + 1];
    *--p = DIGITS_LUT[idx];
  }

  // processing the last pair of digit, or single digit
  if (uval < 10)
  {
    *--p = static_cast<char>('0' + uval);
  }
  else
  {
    const unsigned idx = static_cast<unsigned>(uval) * 2;
    *--p = DIGITS_LUT[idx + 1];
    *--p = DIGITS_LUT[idx];
  }

  // fill the output buffer
  size_t len = data + sizeof(data) - p - 1;
  std::memcpy(buf, p, len);
  buf += len;
  *buf = '\0';
  return buf;
}

/**
 * Fast equivalent to std::to_string(LL)
 */
char* bloc::long64_to_chars(int64_t val, char* buf) noexcept
{
  char data[24];
  char *p = data + sizeof(data) - 1;
  uint64_t uval = static_cast<uint64_t>(val);

  if (val < 0)
  {
    *buf++ = '-';
    uval = 0ULL - uval;
  }

  // processing by pair of digit, and starting at the end
  while (uval >= 100)
  {
    const unsigned idx = (uval % 100) * 2;
    uval /= 100UL;
    *--p = DIGITS_LUT[idx + 1];
    *--p = DIGITS_LUT[idx];
  }

  // processing the last pair of digit, or single digit
  if (uval < 10)
  {
    *--p = static_cast<char>('0' + uval);
  }
  else
  {
    const unsigned idx = static_cast<unsigned>(uval) * 2;
    *--p = DIGITS_LUT[idx + 1];
    *--p = DIGITS_LUT[idx];
  }

  // fill the output buffer
  size_t len = data + sizeof(data) - p - 1;
  std::memcpy(buf, p, len);
  buf += len;
  *buf = '\0';
  return buf;
}

/**
 * Fast equivalent to stoll for bases 0 (auto), 2, 10 and 16
 * base = 0 : the base is defined regarding the prefix 0X (base 16)
 *            or 0B (base 2), else 10
 */
bool bloc::chars_to_long64(const char* beg, const char* end, int64_t& val, const char** ptr, int base /*= 10*/) noexcept
{
  if (base < 0 || base > 16 || ((66821U >> base) & 1) == 0)
    return false; // invalid base

  while (beg < end && isspace_ascii(*beg))
    beg += 1;

  // is signed ?
  bool neg = false;
  if (beg < end && (*beg == '-' || *beg == '+'))
  {
    neg = (*beg == '-');
    beg += 1;
  }

  // bits 0 | 2 | 16
  if (((65541U >> base) & 1) && *beg == '0')
  {
    if (++beg == end)
    {
      // the value is a single 0
      if (ptr != nullptr)
        *ptr = beg;
      val = 0;
      return true;
    }

    // bits 0 | 16
    if (((65537U >> base) & 1) && (*beg == 'x' || *beg == 'X'))
    {
      // the prefix is consumed: if the next charactere is a digit
      // then parse using base 16
      if (++beg < end && digit_ascii(*beg) >= 0)
      {
        base = 16;
      }
      else
      {
        // the value is a single 0
        if (ptr != nullptr)
          *ptr = (beg - 1);
        val = 0;
        return true;
      }
    }
    // bits 0 | 2
    else if (((5U >> base) & 1) && (*beg == 'b' || *beg == 'B'))
    {
      // the prefix is consumed: if the next charactere is a digit
      // then parse using base 2
      if (++beg < end && digit_ascii(*beg) >= 0)
      {
        base = 2;
      }
      else
      {
        // the value is a single 0
        if (ptr != nullptr)
          *ptr = (beg - 1);
        val = 0;
        return true;
      }
    }
    else
    {
      beg -= 1; // go back
      if (base == 0)
        base = 10; // default to base 10
    }
  }
  else if (base == 0)
  {
    base = 10; // default to base 10
  }

  // processing of the remainder, until the end or an overflow occurs
  bool has_digits = false;
  uint64_t acc = 0;
  const uint64_t limit = (
          neg ? (static_cast<uint64_t>(INT64_MAX) + 1)
              : static_cast<uint64_t>(INT64_MAX));

  if (base == 2)
  {
    while (beg < end)
    {
      const int digit = digit_ascii(static_cast<unsigned char>(*beg));
      if (digit < 0 || digit >= 2)
        break;
      has_digits = true;
      const uint64_t tmp = (acc << 1) + static_cast<uint64_t>(digit);
      if (acc >= tmp && acc != 0)
        return false; // overflow
      acc = tmp;
      beg += 1;
    }
  }
  else if (base == 10)
  {
    while (beg < end)
    {
      const int digit = digit_ascii(static_cast<unsigned char>(*beg));
      if (digit < 0 || digit >= 10)
        break;
      has_digits = true;
      const uint64_t tmp = acc * 10UL + static_cast<uint64_t>(digit);
      if (acc >= tmp && acc != 0)
        return false; // overflow
      acc = tmp;
      beg += 1;
    }
  }
  else
  {
    while (beg < end)
    {
      const int digit = digit_ascii(static_cast<unsigned char>(*beg));
      if (digit < 0 || digit >= 16)
        break;
      has_digits = true;
      const uint64_t tmp = (acc << 4) + static_cast<uint64_t>(digit);
      if (acc >= tmp && acc != 0)
        return false; // overflow
      acc = tmp;
      beg += 1;
    }
  }

  if (!has_digits)
    return false; // not a number
  if (ptr != nullptr)
    *ptr = beg;
  if (neg)
    val = (acc == limit ? INT64_MIN : - static_cast<int64_t>(acc));
  else
    val = static_cast<int64_t>(acc);
  return true;
}

// table of hex digits from "0" to "F"
static const char HEXA_LUT[16] = {
  '0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F' };

char* bloc::long64_to_chars16(int64_t val, char* buf) noexcept
{
  char data[24];
  char *p = data + sizeof(data) - 1;
  uint64_t uval = static_cast<uint64_t>(val);

  if (val < 0)
  {
    *buf++ = '-';
    uval = 0ULL - uval;
  }
  *buf++ = '0';
  *buf++ = 'x';

  // processing by group of 4 bits, and starting at the end
  while (uval >= 16)
  {
    const unsigned idx = (uval & 0xF);
    uval = uval >> 4;
    *--p = HEXA_LUT[idx];
  }

  // processing the last group
  *--p = HEXA_LUT[uval];

  // fill the output buffer
  size_t len = data + sizeof(data) - p - 1;
  std::memcpy(buf, p, len);
  buf += len;
  *buf = '\0';
  return buf;
}

char* bloc::format_double(double val, char* buf, unsigned width, unsigned ndec) noexcept
{
  char* beg = buf;

  int fint = static_cast<int>(width) - 1;
  if (ndec)
    fint -= static_cast<int>(ndec) + 1;

  // is format valid ?
  if (fint < 1)
  {
    *buf = '\0';
    return buf;
  }

  // processing special cases (NaN, Inf, Zero)
  if (std::isinf(val))
  {
    if (std::signbit(val))
      *buf++ = '-';
    else
      *buf++ = '+';
    std::memset(buf, '#', fint);
    buf += fint;
    if (ndec)
    {
      *buf++ = '.';
      std::memset(buf, '#', ndec);
      buf += ndec;
    }
    *buf = '\0';
    return buf;
  }
  if (std::isnan(val))
  {
    std::memset(buf, ' ', width);
    buf += width;
    *buf = '\0';
    return buf;
  }
  if (val == 0.0)
  {
    std::memset(buf, ' ', width);
    buf += width - (ndec ? ndec + 3 : 2);
    if (std::signbit(val))
      *buf = '-';
    ++buf;
    *buf++ = '0';
    if (ndec)
    {
      *buf++ = '.';
      std::memset(buf, 0x30, ndec);
      buf += ndec;
    }
    *buf = '\0';
    return buf;
  }

  // fill with blank
  std::memset(buf, ' ', width);

  // extract sign of val
  bool neg = std::signbit(val);

  if (neg)
    val = -val;
  auto dec = jkj::dragonbox::to_decimal(val);

  // Converting the mantissa to raw numbers
  char digits[24];
  char* digits_end = ulong64_to_chars(dec.significand, digits);
  int num_digits = static_cast<int>(digits_end - digits);
  int num_int = num_digits + dec.exponent;

  if (num_int > fint)
  {
    /* overflow */
    if (neg)
      *buf++ = '-';
    else
      *buf++ = '+';
    std::memset(buf, '#', fint);
    buf += fint;
    if (ndec)
    {
      *buf++ = '.';
      std::memset(buf, '#', ndec);
      buf += ndec;
    }
    *buf = '\0';
    return buf;
  }

  if (num_int < 0)
    buf += width - (ndec ? ndec + 3 : 2);
  else
    buf += width - num_int - (ndec ? ndec + 2 : 1);

  if (neg)
    *buf = '-';
  ++buf;

  if (num_int <= 0)
  {
    *buf++ = '0';
    if (ndec)
    {
      *buf++ = '.';
      std::memset(buf, 0x30, ndec);
      unsigned c = (-num_int);
      if (c >= ndec)
        buf += ndec;
      else
      {
        buf += c;
        c = ndec - c;
        std::memcpy(buf, digits, (c > num_digits ? num_digits : c));
        buf += c;
      }
    }
  }
  else
  {
    if (num_int >= num_digits)
    {
      unsigned c = num_int - num_digits;
      std::memcpy(buf, digits, num_digits);
      buf += num_digits;
      std::memset(buf, 0x30, c);
      buf += c;
      if (ndec)
      {
        *buf++ = '.';
        std::memset(buf, 0x30, ndec);
        buf += ndec;
      }
    }
    else
    {
      std::memcpy(buf, digits, num_int);
      buf += num_int;
      if (ndec)
      {
        *buf++ = '.';
        std::memset(buf, 0x30, ndec);
        unsigned c = num_digits - num_int;
        std::memcpy(buf, digits + num_int, (c > ndec ? ndec : c));
        buf += ndec;
      }
    }
  }

  *buf = '\0';
  return buf;
}
