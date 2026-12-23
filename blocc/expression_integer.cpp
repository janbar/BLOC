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

#include "expression_integer.h"
#include "parse_expression.h"

#include <string>

namespace bloc
{

std::string IntegerExpression::unparse(Context& ctx) const
{
  return ParseExpression::unparseInteger(*v.integer(), b);
}

IntegerExpression * IntegerExpression::parse(const std::string& text, int base /*= 10*/)
{
  return new IntegerExpression(ParseExpression::parseInteger(text, base), base);
}

}
