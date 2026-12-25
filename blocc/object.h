/*
 *      Copyright (C) 2022-2026 Jean-Luc Barriere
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

#ifndef OBJECT_H_
#define OBJECT_H_

#include "intrinsic_type.h"

#include <string>
#include <vector>

namespace bloc
{

class Expression;
class Context;

class Object
{
  Type _type;
  void * _instance = nullptr;
  int * _refcount = nullptr;

  Object(Type::TypeMinor type_id, void * handle);

public:

  /**
   * The object factory
   * @param type_id
   * @param ctor_id
   * @param ctx
   * @param args
   * @return the object or nullptr
   */
  static Object * newInstance(
          Type::TypeMinor type_id,
          int ctor_id,
          Context& ctx,
          const std::vector<Expression*>& args);

  bool operator==(const Object& c) const { return (_refcount && this->_instance == c._instance); }
  bool operator!=(const Object& c) const { return !(*this == c); }

  ~Object();

  Object(const Object& c);

  Object(Object&& c) noexcept;

  Object& operator=(const Object& c);

  void swap(Object& c) noexcept;

  void swap(Object&& c) noexcept;

  Type::TypeMinor typeId() const { return _type.minor(); }

  const char * typeIdName() const;

  void * instance() const { return _instance; }

  const Type& object_type() const { return _type; }
};

}

#endif /* OBJECT_H_ */
