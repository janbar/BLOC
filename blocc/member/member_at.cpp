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

#include "member_at.h"
#include <blocc/parse_expression.h>
#include <blocc/exception_parse.h>
#include <blocc/collection.h>
#include <blocc/tuple.h>
#include <blocc/context.h>
#include <blocc/parser.h>
#include <blocc/debug.h>

#include <cstring>
#include <cassert>

namespace bloc
{

MemberATExpression::MemberATExpression(Expression * e, std::vector<Expression*>&& args, const Type& type)
: MemberExpression(BTM_AT, e, std::move(args)), _type(type)
{ }

Value& MemberATExpression::value(Context& ctx) const
{
  Value& val = _exp->value(ctx);
  Value& a0 = _args[0]->value(ctx);
  if (val.isNull() || a0.isNull())
    throw RuntimeError(EXC_RT_INDEX_RANGE_S, a0.toString().c_str());

  /* collection */
  if (val.type().level() > 0)
  {
    Collection * rv = val.collection();
    Integer p = *a0.integer();
    if (p >= 0 && size_t(p) < rv->size())
      return rv->at((unsigned)p).to_lvalue(val.lvalue());
    throw RuntimeError(EXC_RT_INDEX_RANGE_S, a0.toString().c_str());
  }

  switch (val.type().major())
  {
  case Type::LITERAL:
  {
    Literal * rv = val.literal();
    Integer p = *a0.integer();
    if (p >= 0 && size_t(p) < rv->size())
      return ctx.allocate(Value(Integer((unsigned char)rv->at((unsigned) p))));
    throw RuntimeError(EXC_RT_INDEX_RANGE_S, a0.toString().c_str());
  }
  case Type::TABCHAR:
  {
    TabChar * rv = val.tabchar();
    Integer p = *a0.integer();
    if (p >= 0 && size_t(p) < rv->size())
      return ctx.allocate(Value(Integer((unsigned char)rv->at((unsigned) p))));
    throw RuntimeError(EXC_RT_INDEX_RANGE_S, a0.toString().c_str());
  }
  case Type::ROWTYPE:
  {
    Tuple * rv = val.tuple();
    Integer p = *a0.integer();
    // item number start from 1
    if (p > 0 && size_t(p) <= rv->size())
      return rv->at((unsigned)(--p)).to_lvalue(val.lvalue());
    throw RuntimeError(EXC_RT_INDEX_RANGE_S, a0.toString().c_str());
  }
  default:
    break;
  }
  throw RuntimeError(EXC_RT_MEMB_ARG_TYPE_S, KEYWORDS[_builtin]);
}

MemberATExpression * MemberATExpression::parse(Parser& p, Context& ctx, Expression * exp)
{
  std::vector<Expression*> args;
  TokenPtr t = p.pop();

  if (t->code != '(')
    throw ParseError(EXC_PARSE_BAD_MEMB_CALL_S, KEYWORDS[BTM_AT], t);
  try
  {
    Type item_type;
    args.push_back(ParseExpression::expression(p, ctx));
    if (!ParseExpression::typeChecking(args.back(), Type::INTEGER, p, ctx))
      throw ParseError(EXC_PARSE_MEMB_ARG_TYPE_S, KEYWORDS[BTM_AT], t);

    const Type& exp_type = exp->type(ctx);
    /* supported type: collection, literal, tabchar, rowtype */
    if (exp_type.level() == 0)
    {
      switch (exp_type.major())
      {
      case Type::NO_TYPE: /* opaque */
        break;
      case Type::LITERAL:
        item_type = Value::type_integer;
        break;
      case Type::TABCHAR:
        item_type = Value::type_integer;
        break;
      case Type::ROWTYPE:
        break;
      default:
        throw ParseError(EXC_PARSE_MEMB_NOT_IMPL_S, KEYWORDS[BTM_AT], t);
      }
    }
    else
    {
      item_type = exp_type.levelDown();
    }

    assertClosedMember(p, ctx, KEYWORDS[BTM_AT]);
    return new MemberATExpression(exp, std::move(args), item_type);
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

