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

#include "tuple.h"

#include <cstring>
#include <cassert>

namespace bloc
{

Tuple::Tuple(container_t&& items)
{
  v.swap(items);
}

Tuple::Tuple(const Tuple& t) noexcept : v()
{
  /* clone elements */
  v.reserve(t.size());
  for (const Value& e : t.v)
    v.push_back(e.clone());
}

void Tuple::swap(Tuple& t) noexcept
{
  v.swap(t.v);
}

void Tuple::copy(const Tuple& t) noexcept
{
  v.clear();
  /* clone elements */
  v.reserve(t.size());
  for (const Value& e : t.v)
    v.push_back(e.clone());
}

}
