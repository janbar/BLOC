#include <iostream>
#include <string>
#include <cstring>
#include <climits>

#include <test.h>

TestingContext ctx;

using namespace bloc;

TEST_CASE("operator I + I")
{
  ctx.reset("7687 + 43453" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 51140 );
  delete e;
}

TEST_CASE("operator I - I")
{
  ctx.reset("7687 - 43453" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == -35766 );
  delete e;
}

TEST_CASE("operator I * I")
{
  ctx.reset("7687 * 43453" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 334023211 );
  delete e;
}

TEST_CASE("operator I / I")
{
  ctx.reset("43453 / 7687" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 5 );
  delete e;
}

TEST_CASE("operator I % I")
{
  ctx.reset("43453 % 7687" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 5018 );
  delete e;
}

TEST_CASE("operator I ** I (POWER)")
{
  Expression * e;
  ctx.reset("7687 ** 3" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 454224591703LL );
  delete e;
  ctx.reset("7687 power 3" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 454224591703LL );
  delete e;
}

TEST_CASE("operator I & I")
{
  ctx.reset("43453 & 7687" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 2053 );
  delete e;
}

TEST_CASE("operator I | I")
{
  ctx.reset("43453 | 7687" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 49087 );
  delete e;
}

TEST_CASE("operator I ^ I (XOR)")
{
  ctx.reset("43453 ^ 7687" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 47034 );
  delete e;
}

TEST_CASE("operator ~ I (bitwise NOT)")
{
  Expression * e;
  ctx.reset("~0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == -1L );
  delete e;
  ctx.reset("~(~0)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 0 );
  delete e;
  ctx.reset("~(-1)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 0 );
  delete e;
  ctx.reset("~(~(-1))" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == -1L );
  delete e;
}

TEST_CASE("operator I << I")
{
  ctx.reset("43453 << 3" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 347624 );
  delete e;
}

TEST_CASE("operator I >> I")
{
  ctx.reset("347624 >> 3" EOE);
  Expression * e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).integer()) == 43453 );
  delete e;
}
