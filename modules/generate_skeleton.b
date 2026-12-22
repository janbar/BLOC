import file;
import sys;
import utf8;

# Arguments
# 0: the plugin directory to process; plugin name is the basename

if $ARG.count() < 1 then
  raise missing_arguments;
end if;

PLUGIN = replace(file().basename($ARG.at(0)), " ", "_");
PATH = file().dirname($ARG.at(0)) + file().separator() + PLUGIN;
STAT = file().stat(path)@1;
if STAT == 0 then
  print "Creating directory " PATH " ...";
  if not sys().exec("mkdir " + PATH) then
    raise create_directory_failed;
  end if;
else
  raise directory_not_empty;
end if;

root = PATH + file().separator();
name = utf8(PLUGIN).tolower().translit().string();

function make_source(tmpl:string, name:string) return string is
begin
  nameU = utf8(name).toupper().string();
  nameL = utf8(name).tolower().string();
  nameC = utf8(name).capitalize().string();
  while not isnull(strpos(tmpl, "$1")) loop tmpl = replace(tmpl, "$1", nameU); end loop;
  while not isnull(strpos(tmpl, "$2")) loop tmpl = replace(tmpl, "$2", nameL); end loop;
  while not isnull(strpos(tmpl, "$3")) loop tmpl = replace(tmpl, "$3", nameC); end loop;
  return tmpl;
end;

///////////////////////////////////////////////////////////////////////////////

print "Generating source file " "plugin_" name ".h ...";

tmpl = "
#ifndef PLUGIN_$1_H_
#define PLUGIN_$1_H_

#include <blocc/plugin.h>

namespace bloc
{
namespace plugin
{

class $3Plugin final : public PluginBase
{
public:
  $3Plugin() = default;

  void declareInterface(PLUGIN_INTERFACE * interface) override;

  void * createObject(int ctor_id, bloc::Context& ctx, const std::vector<bloc::Expression*>& args) override;

  void destroyObject(void * object) override;

  Value * executeMethod(
          bloc::Complex& object_this,
          int method_id,
          bloc::Context& ctx,
          const std::vector<bloc::Expression*>& args
          ) override;
};

}
}

#endif /* PLUGIN_$1_H_ */
";

hpp = file(root + "plugin_" + name + ".h", "w");
hpp.write(make_source(tmpl, name));
hpp.close();

///////////////////////////////////////////////////////////////////////////////

print "Generating source file " "plugin_" name ".cpp ...";

tmpl = "
#include \"plugin_$2.h\"
#include <blocc/debug.h>

/*
 * Create the module $3Plugin
 */
PLUGINCREATOR($3Plugin)

//#include \"plugin_lang.h\"

namespace bloc
{
namespace plugin
{
namespace $2
{

/*
 * The module interface
 */
enum Method
{
  String = 0, Append,
};

/**********************************************************************/
/*  Constructors                                                      */
/**********************************************************************/
static PLUGIN_TYPE ctor_0_args[]  = {
  { \"O\", 0 }, // $2
};

static PLUGIN_CTOR ctors[] =
{
  { 0,      1,  ctor_0_args,
          \"copy ctor\" },
};

/**********************************************************************/
/*  Method arguments                                                  */
/*  mode:         type: decl,ndim                                     */
/**********************************************************************/
static PLUGIN_ARG append_args[]  = {
  { PLUGIN_IN,    { \"L\", 0 } },
};

/**********************************************************************/
/*  Methods list                                                      */
/*  id:       name:         ret: decl,ndim  args_count,args:          */
/**********************************************************************/
static PLUGIN_METHOD methods[] =
{
  { String,     \"string\",       { \"L\", 0 },     0, nullptr,
          \"method string return string\" },
  { Append,     \"append\",       { \"O\", 0 },     1, append_args,
          \"method append returns this\" },
};

/**
 * The state of $2 handle
 */
struct Handle {
  std::string _val;

  Handle() { }
  ~Handle() { }
};

} /* namespace $2 */

void $3Plugin::declareInterface(PLUGIN_INTERFACE * interface)
{
  interface->name = \"$2\";
  interface->method_count = sizeof($2::methods) / sizeof(PLUGIN_METHOD);
  interface->methods = $2::methods;
  interface->ctors_count = sizeof($2::ctors) / sizeof(PLUGIN_CTOR);
  interface->ctors = $2::ctors;
}

void * $3Plugin::createObject(int ctor_id, bloc::Context& ctx, const std::vector<bloc::Expression*>& args)
{
  $2::Handle * h = new $2::Handle();
  try
  {
    switch(ctor_id)
    {

    case 0: /* $2 ( $2 ), copy constructor */
    {
      /* the complex handle to copy */
      $2::Handle * o = nullptr;
      bloc::Value& a0 = args[0]->value(ctx);
      if (a0.isNull() || (o = static_cast<$2::Handle*>(a0.complex()->instance())) == nullptr)
        throw RuntimeError(EXC_RT_OTHER_S, \"Invalid arguments.\");
      *h = *o;
      break;
    }

    default:  /* default ctor */
      break;
    }
  }
  catch (...)
  {
    delete h;
    throw;
  }
  return h;
}

void $3Plugin::destroyObject(void * object)
{
  $2::Handle * h = static_cast<$2::Handle*>(object);
  delete h;
}

bloc::Value * $3Plugin::executeMethod(
          bloc::Complex& object_this,
          int method_id,
          bloc::Context& ctx,
          const std::vector<bloc::Expression*>& args
          )
{
  $2::Handle * h = static_cast<$2::Handle*>(object_this.instance());
  switch (method_id)
  {

  case $2::String:
  {
    return new bloc::Value(new bloc::Literal(h->_val));
  }

  case $2::Append:
  {
    bloc::Value& a0 = args[0]->value(ctx);
    if (!a0.isNull())
    {
      h->_val.append(*a0.literal());
    }
    return new bloc::Value(new bloc::Complex(object_this));
  }

  default:
    break;
  }
  return nullptr;
}

} /* namespace plugin */
} /* namespace bloc */
";

cpp = file(root + "plugin_" + name + ".cpp", "w");
cpp.write(make_source(tmpl, name));
cpp.close();

///////////////////////////////////////////////////////////////////////////////

print "Generating CMake project for " "bloc_" name " ...";

tmpl = "cmake_minimum_required(VERSION 3.8.2...3.20)
project (bloc_$2 CXX C)

###############################################################################
# core library version must be set
if(NOT BLOC_LIB_SOVERSION)
  find_package(blocc REQUIRED)
  if (DEFINED blocc_VERSION_MAJOR AND NOT blocc_VERSION_MAJOR STREQUAL ""
  AND DEFINED blocc_VERSION_MINOR AND NOT blocc_VERSION_MINOR STREQUAL "")
    set(BLOC_LIB_SOVERSION \"${blocc_VERSION_MAJOR}.${blocc_VERSION_MINOR}\")
  else()
    message(FATAL_ERROR \"Core library version not set\")
  endif()
endif()

# build module \"$2\"
file(GLOB bloc_$2_SOURCES plugin_$2.cpp)
file(GLOB bloc_$2_HEADERS plugin_$2.h)

add_library (bloc_$2 SHARED ${bloc_$2_SOURCES})
add_dependencies(bloc_$2 blocc)
target_link_libraries(bloc_$2 blocc)

set_target_properties(bloc_$2 PROPERTIES
  SOVERSION ${BLOC_LIB_SOVERSION}
)

###############################################################################
# install targets

if(NOT SKIP_INSTALL_ALL)

  if(NOT MSVC)
    # Set install paths
    include(GNUInstallDirs)
    install(TARGETS bloc_$2 LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
  else()
    install(TARGETS bloc_$2 CONFIGURATIONS Debug Release MinSizeRel RelWithDebInfo
      RUNTIME DESTINATION bin)
  endif()

endif()
";

cmake = file(root + "CMakeLists.txt", "w");
cmake.write(make_source(tmpl, name));
cmake.close();

print "Elapsed: " getsys("clock");
