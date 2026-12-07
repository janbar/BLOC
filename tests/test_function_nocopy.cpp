#include <iostream>
#include <string>
#include <cstring>
#include <climits>

#include <test.h>

TestingContext ctx;

using namespace bloc;

TEST_CASE("passing variable scalar nocopy")
{
  ctx.purge();
  Executable * e;
  ctx.reset(
          "function func(r nocopy) return undefined is\n"
          "begin\n"
          "  r = \"second\";\n"
          "end;\n"
          "a = \"first\";\n"
          "func(a);\n"
  );
  e = ctx.parse();
  REQUIRE( e->run() == 0 );
  delete e;
  REQUIRE( *(ctx.loadVariable("A")->literal()) == "second" );
}

TEST_CASE("passing variable table nocopy")
{
  ctx.purge();
  Executable * e;
  ctx.reset(
          "function func(t nocopy) return undefined is\n"
          "begin\n"
          "  forall e in t loop e = \"second\"; end loop;\n"
          "end;\n"
          "a = tab(5, \"first\");\n"
          "func(a);\n"
          "b = a.at(4);\n"
  );
  e = ctx.parse();
  REQUIRE( e->run() == 0 );
  delete e;
  REQUIRE( *(ctx.loadVariable("B")->literal()) == "second" );
}

TEST_CASE("passing variable table element nocopy")
{
  ctx.purge();
  Executable * e;
  ctx.reset(
          "function func(r nocopy) return undefined is\n"
          "begin\n"
          "  r = \"second\";\n"
          "end;\n"
          "a = tab(5, \"first\");\n"
          "func(a.at(0));\n"
          "b = a.at(0);\n"
  );
  e = ctx.parse();
  REQUIRE( e->run() == 0 );
  delete e;
  REQUIRE( *(ctx.loadVariable("B")->literal()) == "second" );
}

TEST_CASE("passing temporary table nocopy")
{
  ctx.purge();
  Executable * e;
  ctx.reset(
          "function func(t nocopy) return integer is\n"
          "begin\n"
          "  c = 0;\n"
          "  forall e in t loop\n"
          "     if e == \"first\" then c = c + 1; end if;\n"
          "     e = \"second\";\n"
          "  end loop;\n"
          "  forall e in t loop\n"
          "     if e == \"second\" then c = c + 1; end if;\n"
          "  end loop;\n"
          "  return c;\n"
          "end;\n"
          "a = func(tab(5, \"first\"));\n"
  );
  e = ctx.parse();
  REQUIRE( e->run() == 0 );
  delete e;
  REQUIRE( *(ctx.loadVariable("A")->integer()) == 10 );
}
