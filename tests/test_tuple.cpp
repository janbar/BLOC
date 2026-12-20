#include <iostream>
#include <string>
#include <cstring>
#include <climits>

#include <test.h>
#include <blocc/exception_parse.h>
#include <blocc/tuple.h>

TestingContext ctx;

using namespace bloc;

TEST_CASE("tuple CTOR")
{
  Expression * e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)" EOE);
  e = ctx.parseExpression();
  REQUIRE_NOTHROW( e->value(ctx).tuple() );
  delete e;
}

TEST_CASE("tuple item 0")
{
  Expression * e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)@0" EOE);
  try
  {
    e = ctx.parseExpression();
    delete e;
    FAIL("No throw");
  }
  catch(ParseError& pe) { SUCCEED(pe.what()); }
}

TEST_CASE("tuple item out at parse time")
{
  Expression * e = nullptr;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)@6" EOE);
  REQUIRE_NOTHROW( (e = ctx.parseExpression()) );
  delete e;
}

TEST_CASE("tuple item out at run time")
{
  Expression * e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)@6" EOE);
  e = ctx.parseExpression();
  REQUIRE_THROWS( e->value(ctx) );
  delete e;
}

TEST_CASE("tuple item@")
{
  Expression * e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)@1" EOE);
  e = ctx.parseExpression();
  REQUIRE( (e->type(ctx) == Type::NO_TYPE && *(e->value(ctx).literal()) == "abcd") );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)@2" EOE);
  e = ctx.parseExpression();
  REQUIRE( (e->type(ctx) == Type::NO_TYPE && *(e->value(ctx).integer()) == 1234) );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)@3" EOE);
  e = ctx.parseExpression();
  REQUIRE( (e->type(ctx) == Type::NO_TYPE && *(e->value(ctx).numeric()) == 0.123) );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)@4" EOE);
  e = ctx.parseExpression();
  REQUIRE( (e->type(ctx) == Type::NO_TYPE && e->value(ctx).tabchar()->size() == 16) );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true)@5" EOE);
  e = ctx.parseExpression();
  REQUIRE( (e->type(ctx) == Type::NO_TYPE && *(e->value(ctx).boolean()) == true) );
  delete e;
}

TEST_CASE("tuple item.set@")
{
  Expression * e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@1(\"xxxx\")" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).tuple()->at(0).literal()) == "xxxx" );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@2(5678)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).tuple()->at(1).integer()) == 5678 );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@3(0.456)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).tuple()->at(2).numeric()) == 0.456 );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@4(raw(4,0x41))" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).tuple()->at(3).tabchar()->size() == 4 );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@5(false)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).tuple()->at(4).boolean()) == false );
  delete e;
}

TEST_CASE("tuple item.set@ bad type")
{
  Expression * e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@1(0)" EOE);
  e = ctx.parseExpression();
  try { (void)e->value(ctx); delete e; FAIL("No throw"); }
  catch(RuntimeError& re) { SUCCEED(re.what()); }

  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@2(true)" EOE);
  e = ctx.parseExpression();
  try { (void)e->value(ctx); delete e; FAIL("No throw"); }
  catch(RuntimeError& re) { SUCCEED(re.what()); }

  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@3(raw(4,0x40))" EOE);
  e = ctx.parseExpression();
  try { (void)e->value(ctx); delete e; FAIL("No throw"); }
  catch(RuntimeError& re) { SUCCEED(re.what()); }

  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@4(0.456)" EOE);
  e = ctx.parseExpression();
  try { (void)e->value(ctx); delete e; FAIL("No throw"); }
  catch(RuntimeError& re) { SUCCEED(re.what()); }

  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@5(1234)" EOE);
  e = ctx.parseExpression();
  try { (void)e->value(ctx); delete e; FAIL("No throw"); }
  catch(RuntimeError& re) { SUCCEED(re.what()); }
}

TEST_CASE("tuple item.set@ type mixing")
{
  Expression * e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@2(4.56)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).tuple()->at(1).integer()) == 4 );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@3(5678)" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).tuple()->at(2).numeric()) == 5678.0 );
  delete e;

  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@2(null)@2" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).integer() == nullptr );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@3(null)@3" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).numeric() == nullptr );
  delete e;
  ctx.reset("tup(\"abcd\", 1234, 0.123, raw(16, 0x20), true).set@1(null)@1" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).literal() == nullptr );
  delete e;
}
