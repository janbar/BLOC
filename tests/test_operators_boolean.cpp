#include <iostream>
#include <string>
#include <cstring>
#include <climits>

#include <test.h>

TestingContext ctx;

using namespace bloc;

TEST_CASE("operator TRUE")
{
  ctx.reset("true" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
}

TEST_CASE("operator FALSE")
{
  ctx.reset("false" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
}

TEST_CASE("operator B && B")
{
  Expression * e;
  ctx.reset("true && true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("true && false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("false && false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("false && null" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("null && false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null && null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null && true" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("true && null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator B || B")
{
  Expression * e;
  ctx.reset("true || true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("true || false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("false || false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("true || null" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("null || true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;

  ctx.reset("null || null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null || false" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("false || null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator B XOR B")
{
  Expression * e;
  ctx.reset("true xor true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("true xor false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("false xor false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null xor null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null xor false" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("false xor null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null xor true" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("true xor null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator !B (NOT)")
{
  Expression * e;
  ctx.reset("!true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false);
  delete e;
  ctx.reset("not true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false);
  delete e;
  ctx.reset("!false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true);
  delete e;
  ctx.reset("not false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true);
  delete e;

  ctx.reset("not null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("!null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("not(!null)" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("break on first operand")
{
  Expression * e;
  ctx.reset("false && (1/0 == 1)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("null && (1/0 == 1)" EOE);
  e = ctx.parseExpression();
  REQUIRE_THROWS( e->value(ctx) );
  delete e;
  ctx.reset("true && (1/0 == 1)" EOE);
  e = ctx.parseExpression();
  REQUIRE_THROWS( e->value(ctx) );
  delete e;

  ctx.reset("true || (1/0 == 1)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("false || (1/0 == 1)" EOE);
  e = ctx.parseExpression();
  REQUIRE_THROWS( e->value(ctx) );
  delete e;
  ctx.reset("null || (1/0 == 1)" EOE);
  e = ctx.parseExpression();
  REQUIRE_THROWS( e->value(ctx) );
  delete e;
}
