/*
 *      Copyright (C) 2022 Jean-Luc Barriere
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "plugin.h"

#include <cstring>
#include <cstddef>
#include <cassert>

namespace bloc
{
namespace plugin
{

#define NA Type::NO_TYPE
static const Type::TypeMajor __match_type_code__[] = {
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,

  NA, NA, Type::BOOLEAN, Type::IMAGINARY, NA, NA, NA, NA,
  NA, Type::INTEGER, NA, NA, Type::LITERAL, NA, Type::NUMERIC,
  Type::COMPLEX, NA, NA, Type::ROWTYPE, NA, NA, NA, NA, NA,
  Type::TABCHAR, NA, NA, NA, NA, NA, NA, NA,

  NA, NA, Type::BOOLEAN, Type::IMAGINARY, NA, NA, NA, NA,
  NA, Type::INTEGER, NA, NA, Type::LITERAL, NA, Type::NUMERIC,
  Type::COMPLEX, NA, NA, Type::ROWTYPE, NA, NA, NA, NA, NA,
  Type::TABCHAR, NA, NA, NA, NA, NA, NA, NA,

  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
  NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
};
#undef NA

Type
make_type(PLUGIN_TYPE type_def, Type::TypeMinor type_id)
{
  unsigned len = ::strlen(type_def.decl);
  if (len == 0)
    return Type(Type::NO_TYPE, 0, type_def.ndim);
  if (len == 1)
  {
    Type::TypeMajor t = __match_type_code__[(unsigned char) type_def.decl[0]];
    return Type(t, (t == Type::COMPLEX ? type_id : 0), type_def.ndim);
  }
  return Type(Type::ROWTYPE, 0, type_def.ndim);
}

} /* namespace import */
} /* namespace bloc */
