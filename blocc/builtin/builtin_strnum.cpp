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

#include "builtin_strnum.h"
#include <blocc/parse_expression.h>
#include <blocc/exception_parse.h>
#include <blocc/context.h>
#include <blocc/parser.h>
#include <blocc/binary64.h>
#include <blocc/debug.h>

namespace bloc
{

Value& STRNUMExpression::value(Context & ctx) const
{
  Value& val = _args[0]->value(ctx);
  Value v(Value::type_literal);

  double d = 0;

  switch (val.type().major())
  {
  case Type::NO_TYPE:
    break;
  case Type::NUMERIC:
    if (val.isNull())
      return ctx.allocate(std::move(v));
    d = *val.numeric();
    break;
  case Type::INTEGER:
    if (val.isNull())
      return ctx.allocate(std::move(v));
    d = Numeric(*val.integer());
    break;
  default:
    throw RuntimeError(EXC_RT_FUNC_ARG_TYPE_S, KEYWORDS[oper]);
  }

  uint8_t len = 18;
  uint8_t dec = 3;

  Value& a1 = _args[1]->value(ctx);
  switch (a1.type().major())
  {
  case Type::NO_TYPE:
    break;
  case Type::INTEGER:
    if (!a1.isNull())
      len = (*a1.integer() & 0xff);
    break;
  case Type::NUMERIC:
    if (!a1.isNull())
      len = (Integer(*a1.numeric()) & 0xff);
    break;
  default:
    throw RuntimeError(EXC_RT_FUNC_ARG_TYPE_S, KEYWORDS[oper]);
  }

  Value& a2 = _args[2]->value(ctx);
  switch (a2.type().major())
  {
  case Type::NO_TYPE:
    break;
  case Type::INTEGER:
    if (!a2.isNull())
      dec = (*a2.integer() & 0xff);
    break;
  case Type::NUMERIC:
    if (!a2.isNull())
      dec = (Integer(*a2.numeric()) & 0xff);
    break;
  default:
    throw RuntimeError(EXC_RT_FUNC_ARG_TYPE_S, KEYWORDS[oper]);
  }

  char * tmp = new char[(len + 9) & 0x1f8];
  char * end = format_double(d, tmp, len, dec);
  v = Value(new Literal(tmp));
  delete [] tmp;

  if (val.lvalue())
    return ctx.allocate(std::move(v));
  val.swap(Value(std::move(v)));
  return val;
}

STRNUMExpression * STRNUMExpression::parse(Parser& p, Context& ctx)
{
  std::vector<Expression*> args;

  try
  {
    TokenPtr t = p.pop();
    if (t->code != '(')
      throw ParseError(EXC_PARSE_FUNC_ARG_NUM_S, KEYWORDS[FUNC_STRNUM], t);
    args.push_back(ParseExpression::expression(p, ctx));
    if (!ParseExpression::typeChecking(args.back(), Type::NUMERIC, p, ctx))
      throw ParseError(EXC_PARSE_FUNC_ARG_TYPE_S, KEYWORDS[FUNC_STRNUM], t);
    t = p.pop();
    if (t->code != Parser::Chain)
      throw ParseError(EXC_PARSE_FUNC_ARG_NUM_S, KEYWORDS[FUNC_STRNUM], t);
    args.push_back(ParseExpression::expression(p, ctx));
    if (!ParseExpression::typeChecking(args.back(), Type::INTEGER, p, ctx))
      throw ParseError(EXC_PARSE_FUNC_ARG_TYPE_S, KEYWORDS[FUNC_STRNUM], t);
    t = p.pop();
    if (t->code != Parser::Chain)
      throw ParseError(EXC_PARSE_FUNC_ARG_NUM_S, KEYWORDS[FUNC_STRNUM], t);
    args.push_back(ParseExpression::expression(p, ctx));
    if (!ParseExpression::typeChecking(args.back(), Type::INTEGER, p, ctx))
      throw ParseError(EXC_PARSE_FUNC_ARG_TYPE_S, KEYWORDS[FUNC_STRNUM], t);
    assertClosedFunction(p, ctx, FUNC_STRNUM);
    return new STRNUMExpression(std::move(args));
  }
  catch (ParseError& pe)
  {
    DBG(DBG_DEBUG, "exception %p at %s line %d\n", &pe, __PRETTY_FUNCTION__, __LINE__);
    for (Expression * e : args)
      delete e;
    throw;
  }
  return nullptr;
}

}
