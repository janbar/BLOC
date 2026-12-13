#include <iostream>
#include <string>
#include <cstring>
#include <climits>

#include <test.h>
#include <blocc/exception_parse.h>

#include "blocc/exception_runtime.h"

using namespace bloc;

TEST_CASE("Invalide reference of iterator symbol in for loop")
{
  TestingContext ctx;
  Executable * e;
  ctx.reset(
    "for i in 1 to 10 loop\n"
    "a=0,b=0,c=0,d=0,e=0,f=0,g=0,h=0;\n"
    "end loop;\n"
    "for i in 1 to 10 loop\n"
    "j=0,k=0,l=0,m=0,n=0,o=0,p=0,q=0,r=0,s=0,t=0,u=0,v=0,w=0,x=0,y=0,z=0;\n"
    "end loop;\n"
    "i=\"ok\";\n"
  );
  try {
    e = ctx.parse();
    delete e;
    SUCCEED("Succeeded");
  }
  catch(Error& er) {
    FAIL(er.what());
  }
}

TEST_CASE("Invalide reference of iterator symbol in forall loop")
{
  TestingContext ctx;
  Executable * e;
  ctx.reset(
    "forall e in tab(10,random(10)) loop\n"
    "a=0,b=0,c=0,d=0,f=0,g=0,h=0,i=0;\n"
    "end loop;\n"
    "forall e in tab(10,random(10)) loop\n"
    "j=0,k=0,l=0,m=0,n=0,o=0,p=0,q=0,r=0,s=0,t=0,u=0,v=0,w=0,x=0,y=0,z=0;\n"
    "end loop;\n"
    "e=\"ok\";\n"
  );
  try {
    e = ctx.parse();
    delete e;
    SUCCEED("Succeeded");
  }
  catch(Error& er) {
    FAIL(er.what());
  }
}
