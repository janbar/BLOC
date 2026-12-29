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

#ifndef BINARY64_H
#define BINARY64_H

#include <cstdint>

namespace bloc
{

  char* double_to_chars(double val, char* buf, bool with_dot = false) noexcept;

  bool chars_to_double(const char* beg, const char* end, double& val, const char** ptr = nullptr) noexcept;

  char* ulong64_to_chars(uint64_t uval, char* buf) noexcept;

  char* long64_to_chars(int64_t val, char* buf) noexcept;

  bool chars_to_long64(const char* beg, const char* end, int64_t& val, const char** ptr = nullptr, int base = 10) noexcept;

  inline bool isspace_ascii(unsigned char c) noexcept
  {
    return (c < 64) && ((4294983168ULL >> c) & 1);
  }

  char* long64_to_chars16(int64_t val, char* buf) noexcept;

  char* format_double(double val, char* buf, unsigned width, unsigned ndec) noexcept;
}

#endif /* BINARY64_H */

