#include <iostream>
#include <string>
#include <cstring>
#include <climits>

#include <test.h>

TestingContext ctx;

using namespace bloc;

TEST_CASE("operator EQ boolean")
{
  Expression * e;
  ctx.reset("true == true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("true == false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("false == false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;

  ctx.reset("null == false" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("false == null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null == true" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("true == null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null == null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator NEQ boolean")
{
  Expression * e;
  ctx.reset("true != true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("true != false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("false != false " EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null != false" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("false != null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null != true" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("true != null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null != null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator LESS boolean")
{
  Expression * e;
  ctx.reset("true < true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("true < false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("false < false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null < false" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("false < null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null < true" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("true < null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null < null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator GREATER boolean")
{
  Expression * e;
  ctx.reset("true > true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("true > false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("false > false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null > false" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("false > null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null > true" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("true > null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null > null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator LEQ boolean")
{
  Expression * e;
  ctx.reset("true <= true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("true <= false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("false <= false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null <= false" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("false <= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null <= true" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("true <= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null <= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator GEQ boolean")
{
  Expression * e;
  ctx.reset("true >= true" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("true >= false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("false >= false" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null >= false" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("false >= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null >= true" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("true >= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null >= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator EQ numeric")
{
  Expression * e;
  ctx.reset("1 == 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("1.0 == 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("1 == 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("0 == 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("0.9 == 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null == 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1 == null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null == 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1.0 == null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator NEQ numeric")
{
  Expression * e;
  ctx.reset("1 != 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("1.0 != 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("1 != 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("0 != 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("0.9 != 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;

  ctx.reset("null != 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1 != null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null != 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1.0 != null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator LESS numeric")
{
  Expression * e;
  ctx.reset("1 < 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("0 < 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("1 < 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("0.9 < 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;

  ctx.reset("null < 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1 < null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null < 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1.0 < null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator GREATER numeric")
{
  Expression * e;
  ctx.reset("1 > 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("0 > 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("0 > 0.9" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("1 > 0.9" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;

  ctx.reset("null > 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1 > null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null > 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1.0 > null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator LEQ numeric")
{
  Expression * e;
  ctx.reset("1 <= 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("1 <= 0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("1 <= 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("1 <= 0.9" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null <= 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1 <= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null <= 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1.0 <= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator GEQ numeric")
{
  Expression * e;
  ctx.reset("1 >= 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("0 >= 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("1 >= 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("0.9 >= 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null >= 1" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1 >= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null >= 1.0" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("1.0 >= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator COMPARE string")
{
  Expression * e;
  ctx.reset("\"abcd\" == \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"abcd\" == \"abcde\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("\"abcd\" != \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("\"abcd\" != \"abcde\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"abcd\" > \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("\"bcde\" > \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"abcd\" >= \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"abcd\" >= \"bcde\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("\"abcd\" < \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
  ctx.reset("\"abcd\" < \"bcde\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"abcd\" <= \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"bcde\" <= \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("null == \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("\"abcd\" == null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null > \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("\"abcd\" > null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null < \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("\"abcd\" < null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null >= \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("\"abcd\" >= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null <= \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("\"abcd\" <= null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("null != \"abcd\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
  ctx.reset("\"abcd\" != null" EOE);
  e = ctx.parseExpression();
  REQUIRE( e->value(ctx).isNull() );
  delete e;
}

TEST_CASE("operator MATCHES string")
{
  Expression * e;

  ctx.reset("\"first.last@learnxinyminutes.com\" matches \"[\\\\w.+-]+@[\\\\w.-]+\\\\.[\\\\w.-]+\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"first.last:learnxinyminutes.com\" matches \"[\\\\w.+-]+@[\\\\w.-]+\\\\.[\\\\w.-]+\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("\"http://www.groovy-lang.org/usergroups.html\" matches \"[\\\\w]+:\\\\/\\\\/[^\\\\/\\\\s?#]+[^\\\\s?#]+(?:\\\\?[^\\\\s#]*)?(?:#[^\\\\s]*)?\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"http:www.groovy-lang.org:usergroups.html\" matches \"[\\\\w]+:\\\\/\\\\/[^\\\\/\\\\s?#]+[^\\\\s?#]+(?:\\\\?[^\\\\s#]*)?(?:#[^\\\\s]*)?\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;

  ctx.reset("\"10.25.10.46\" matches \"(?:(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9])\\\\.){3}(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9])\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == true );
  delete e;
  ctx.reset("\"10.2C.10.46\" matches \"(?:(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9])\\\\.){3}(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9])\"" EOE);
  e = ctx.parseExpression();
  REQUIRE( *(e->value(ctx).boolean()) == false );
  delete e;
}
