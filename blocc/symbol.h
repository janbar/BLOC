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

#ifndef SYMBOL_H_
#define SYMBOL_H_

#include "intrinsic_type.h"

namespace bloc
{

class Symbol final : public Type
{
  std::string _name;
  unsigned _id;
  enum flag { SAFETY = 0x1, LOCKED = 0x2, NOCOPY = 0x4, };
  mutable int _flags = 0x0;

public:

  constexpr static char SAFETY_QUALIFIER = '$';

  ~Symbol() = default;

  Symbol(unsigned id, const std::string& name, const Type& type)
  : Type(type), _name(name), _id(id) { }

  Symbol(const Symbol&) = default;
  Symbol& operator=(const Symbol&) = default;

  Symbol(Symbol&& s) noexcept
  : Type(s._major, s._minor, s._level)
  , _name(std::move(s._name))
  , _id(s._id)
  , _flags(s._flags)
  { }

  Symbol& operator=(Symbol&& s) noexcept
  {
    if (this == &s)
      return *this;
    Type::_major = s._major;
    Type::_minor = s._minor;
    Type::_level = s._level;
    _name = std::move(s._name);
    _id = s._id;
    _flags = s._flags;
    return *this;
  }

  unsigned id() const { return _id; }

  const std::string& name() const { return _name; }

  /**
   * Enable immutable type constraint.
   * When this constraint is enabled, the major type cannot be modified.
   * @param b true to enable else false
   */
  void safety(bool b) const { _flags = (b ? _flags | SAFETY : _flags & ~SAFETY); }

  /**
   * Enable constness constraint.
   * When this constraint is enabled, neither the payload nor the type
   * can be modified.
   * @param b true to enable else false
   */
  void locked(bool b) const { _flags = (b ? _flags | LOCKED : _flags & ~LOCKED); }

  /**
   * Test type is immutable.
   * Constness also reinforces the constraint.
   * @return true or false
   */
  bool safety() const { return ((_flags & (SAFETY|LOCKED)) != 0); }

  /**
   * Test constness constraint.
   * @return true or false
   */
  bool locked() const { return ((_flags & LOCKED) != 0); }

  void upgrade(const Type& to_type);

  /**
   * The safety check result returned by check_safety().
   */
  enum SafetyCheck {
    SAFE_KO = 0, /* not safe */
    SAFE_EQU,    /* safer    */
    SAFE_UPG,    /* feasible */
  };
  /**
   * Try to valid an opaque or qualified type against this symbol in safe mode,
   * and during parsing stage.
   */
  SafetyCheck check_safety(const Type& type) const noexcept;

  void nocopy(bool b) const { _flags = (b ? _flags | NOCOPY : _flags & ~NOCOPY); }

  bool nocopy() const { return ((_flags & NOCOPY) != 0); }
};

}

#endif /* SYMBOL_H_ */
