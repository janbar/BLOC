/*
 *      Copyright (C) 2022-2026 Jean-Luc Barriere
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

#include "bloc_capi.h"
#include "context.h"
#include "parser.h"
#include "expression.h"
#include "exception_runtime.h"
#include "exception_parse.h"
#include "parse_expression.h"
#include "parse_statement.h"
#include "plugin_manager.h"
#include "string_reader.h"
#include "object.h"
#include "tuple.h"
#include "collection.h"
#include "value.h"
#include "debug.h"

#define to_bool(a) ((a) == bloc_true ? true : false)
#define to_sno(id) ((id)+1)
#define to_sid(no) ((no)-1)

static struct { const char * msg; int no; } bloc_error = { "", 0 };

const char*
bloc_strerror() {
  return bloc_error.msg;
}

int
bloc_errno() {
  return bloc_error.no;
}

static void
bloc_error_raz()
{
  bloc_error = { "", 0 };
}

static void
bloc_error_set(const char *msg, int no)
{
  bloc_error.msg = msg;
  bloc_error.no = no;
}

const char*
bloc_version() { return bloc::Context::version(); }

const char*
bloc_version_header() { return bloc::Context::versionHeader(); }

int
bloc_compatible() { return bloc::Context::compatible(); }

void
bloc_unban_plugin(const char * name)
{
  if (name != nullptr)
    bloc::PluginManager::instance().unbanPlugin(name);
}

void
bloc_clear_plugin_permissions()
{
  bloc::PluginManager::instance().clearPermissions();
}

void
bloc_deinit_plugins() { bloc::PluginManager::destroy(); }

void
bloc_debug(int level)
{
  bloc::DBGLevel(level);
}

void
bloc_free_context(bloc_context *ctx)
{
  if (ctx)
    delete reinterpret_cast<bloc::Context*>(ctx);
}

bloc_context*
bloc_create_context(int fd_out, int fd_err)
{
  return reinterpret_cast<bloc_context*>(new bloc::Context(fd_out, fd_err));
}

bloc_context*
bloc_clone_context(bloc_context *ctx)
{
  bloc::Context * clone = reinterpret_cast<bloc::Context*>(ctx)->clone();
  return reinterpret_cast<bloc_context*>(clone);
}

bloc_context*
bloc_clone_context2(bloc_context *ctx, int fd_out, int fd_err)
{
  bloc::Context * clone = reinterpret_cast<bloc::Context*>(ctx)->clone(fd_out, fd_err);
  return reinterpret_cast<bloc_context*>(clone);
}

void
bloc_ctx_purge(bloc_context *ctx)
{
  reinterpret_cast<bloc::Context*>(ctx)->purge();
}

bloc_symbol
bloc_ctx_register_symbol(bloc_context *ctx, const char *name, bloc_type type)
{
  bloc::Type t((bloc::Type::TypeMajor)type.major, 0, type.ndim);
  try
  {
    bloc::Symbol& s = reinterpret_cast<bloc::Context*>(ctx)->registerSymbol(name, t);
    return to_sno(s.id());
  }
  catch (bloc::ParseError& pe)
  {
    bloc_error_set(pe.what(), pe.no);
    return 0;
  }
}

bloc_bool
bloc_ctx_store_variable(bloc_context *ctx, bloc_symbol symbol, bloc_value *v)
{
  if (!symbol)
    return bloc_false;
  try
  {
    reinterpret_cast<bloc::Context*>(ctx)->storeVariable(
            to_sid(symbol), std::move(*reinterpret_cast<bloc::Value*>(v)));
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_symbol
bloc_ctx_find_symbol(bloc_context *ctx, const char *name)
{
  bloc::Symbol * s = reinterpret_cast<bloc::Context*>(ctx)->findSymbol(name);
  if (s)
    return to_sno(s->id());
  return 0;
}

bloc_value*
bloc_ctx_load_variable(bloc_context *ctx, bloc_symbol symbol)
{
  if (!symbol)
    return nullptr;
  bloc::Value& v = reinterpret_cast<bloc::Context*>(ctx)->loadVariable(
          to_sid(symbol));
  return reinterpret_cast<bloc_value*>(&v);
}

void
bloc_ctx_enable_trace(bloc_context *ctx, bloc_bool yesno)
{
  reinterpret_cast<bloc::Context*>(ctx)->trace(to_bool(yesno));
}

bloc_bool
bloc_ctx_trace(bloc_context *ctx)
{
  return (reinterpret_cast<bloc::Context*>(ctx)->trace() ? bloc_true : bloc_false);
}

void
bloc_ctx_purge_working_mem(bloc_context *ctx)
{
  reinterpret_cast<bloc::Context*>(ctx)->purgeWorkingMemory();
}

FILE*
bloc_ctx_out(bloc_context *ctx)
{
  return reinterpret_cast<bloc::Context*>(ctx)->ctxout();
}

FILE*
bloc_ctx_err(bloc_context *ctx)
{
  return reinterpret_cast<bloc::Context*>(ctx)->ctxerr();
}

void
bloc_free_value(bloc_value *v)
{
  if (v)
    delete reinterpret_cast<bloc::Value*>(v);
}

bloc_value*
bloc_create_null(bloc_type_major type)
{
  switch(type)
  {
  case BLOC_BOOLEAN:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_boolean));
  case BLOC_INTEGER:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_integer));
  case BLOC_NUMERIC:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_numeric));
  case BLOC_LITERAL:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_literal));
  case BLOC_OBJECT:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_object));
  case BLOC_TABCHAR:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_tabchar));
  case BLOC_ROWTYPE:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_rowtype));
  case BLOC_POINTER:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_pointer));
  case BLOC_IMAGINARY:
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_imaginary));
  default:
   return reinterpret_cast<bloc_value*>(new bloc::Value());
  }
}

bloc_value*
bloc_create_boolean(bloc_bool v)
{
  return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Bool(to_bool(v))));
}

bloc_value*
bloc_create_integer(int64_t v)
{
  return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Integer(v)));
}

bloc_value*
bloc_create_numeric(double v)
{
  return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Numeric(v)));
}

bloc_value*
bloc_create_literal(const char *v)
{
  if (!v)
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_literal));
  bloc::Literal * lv = new bloc::Literal(v);
  return reinterpret_cast<bloc_value*>(new bloc::Value(lv));
}

bloc_value*
bloc_create_object(bloc_object *v)
{
  if (!v)
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_object));
  bloc::Object * o = new bloc::Object(*reinterpret_cast<bloc::Object*>(v));
  return reinterpret_cast<bloc_value*>(new bloc::Value(o));
}

bloc_value*
bloc_create_tabchar(const char *v, unsigned len)
{
  if (!v)
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_tabchar));
  bloc::TabChar * tv = new bloc::TabChar(v, v + len);
  return reinterpret_cast<bloc_value*>(new bloc::Value(tv));
}

bloc_value*
bloc_create_imaginary(bloc_pair i)
{
  bloc::Imaginary * ii = new bloc::Imaginary;
  ii->a = i.a;
  ii->b = i.b;
  return reinterpret_cast<bloc_value*>(new bloc::Value(ii));
}

bloc_value*
bloc_create_tuple(bloc_row *v)
{
  if (!v)
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_rowtype));
  bloc::Tuple * tup = new bloc::Tuple(*reinterpret_cast<bloc::Tuple*>(v));
  return reinterpret_cast<bloc_value*>(new bloc::Value(tup));
}

bloc_value*
bloc_create_tuple_move(bloc_row *v)
{
  if (!v)
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_rowtype));
  bloc::Tuple * tup = new bloc::Tuple(std::move(*reinterpret_cast<bloc::Tuple*>(v)));
  return reinterpret_cast<bloc_value*>(new bloc::Value(tup));
}

bloc_value*
bloc_create_table(bloc_array *v)
{
  if (!v)
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_no_type.levelUp()));
  bloc::Collection * tab = new bloc::Collection(*reinterpret_cast<bloc::Collection*>(v));
  return reinterpret_cast<bloc_value*>(new bloc::Value(tab));
}

bloc_value*
bloc_create_table_move(bloc_array *v)
{
  if (!v)
    return reinterpret_cast<bloc_value*>(new bloc::Value(bloc::Value::type_no_type.levelUp()));
  bloc::Collection * tab = new bloc::Collection(std::move(*reinterpret_cast<bloc::Collection*>(v)));
  return reinterpret_cast<bloc_value*>(new bloc::Value(tab));
}

bloc_value*
bloc_create_value_move(bloc_value *v)
{
  if (!v)
    return reinterpret_cast<bloc_value*>(new bloc::Value());
  return reinterpret_cast<bloc_value*>(new bloc::Value(std::move(*reinterpret_cast<bloc::Value*>(v))));
}

bloc_bool
bloc_assign_literal(bloc_value *val, const char *v)
{
  bloc::Value * mv = reinterpret_cast<bloc::Value*>(val);
  const bloc::Type& type = mv->type();
  if (type.level())
    return bloc_false;
  if (type == bloc::Type::LITERAL || type == bloc::Type::NO_TYPE)
  {
    if (!v)
      mv->swap(bloc::Value(bloc::Value::type_literal).to_lvalue(mv->lvalue()));
    else
    {
      bloc::Literal * lv = new bloc::Literal(v);
      mv->swap(bloc::Value(lv).to_lvalue(mv->lvalue()));
    }
    return bloc_true;
  }
  return bloc_false;
}

bloc_bool
bloc_assign_tabchar(bloc_value *val, const char *v, unsigned len)
{
  bloc::Value * mv = reinterpret_cast<bloc::Value*>(val);
  const bloc::Type& type = mv->type();
  if (type.level())
    return bloc_false;
  if (type == bloc::Type::TABCHAR || type == bloc::Type::NO_TYPE)
  {
    if (!v)
      mv->swap(bloc::Value(bloc::Value::type_tabchar).to_lvalue(mv->lvalue()));
    else
    {
      bloc::TabChar * tv = new bloc::TabChar(v, v + len);
      mv->swap(bloc::Value(tv).to_lvalue(mv->lvalue()));
    }
    return bloc_true;
  }
  return bloc_false;
}

void
bloc_assign_null(bloc_value *val)
{
  bloc::Value * mv = reinterpret_cast<bloc::Value*>(val);
  if (!mv->isNull())
    mv->swap(bloc::Value(mv->type()).to_lvalue(mv->lvalue()));
}

bloc_type
bloc_value_type(bloc_value *v)
{
  const bloc::Type& type = reinterpret_cast<bloc::Value*>(v)->type();
  bloc_type t = { (bloc_type_major)type.major(), type.level() };
  return t;
}

bloc_bool
bloc_value_isnull(bloc_value *v)
{
  return (reinterpret_cast<bloc::Value*>(v)->isNull() ? bloc_true : bloc_false);
}

bloc_bool
bloc_boolean(bloc_value* v, bloc_bool **buf)
{
  try
  {
    *buf = reinterpret_cast<bloc_bool*>(reinterpret_cast<bloc::Value*>(v)->boolean());
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_integer(bloc_value* v, int64_t **buf)
{
  try
  {
    *buf = reinterpret_cast<bloc::Value*>(v)->integer();
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_numeric(bloc_value* v, double **buf)
{
  try
  {
    *buf = reinterpret_cast<bloc::Value*>(v)->numeric();
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_literal(bloc_value* v, const char **buf)
{
  try
  {
    bloc::Literal * str = reinterpret_cast<bloc::Value*>(v)->literal();
    *buf = str->data();
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_tabchar(bloc_value* v, const char **buf, unsigned *len)
{
  try
  {
    bloc::TabChar * tc = reinterpret_cast<bloc::Value*>(v)->tabchar();
    *buf = tc->data();
    *len = (unsigned)tc->size();
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_table(bloc_value *v, bloc_array **array)
{
  try
  {
    bloc::Collection * tab = reinterpret_cast<bloc::Value*>(v)->collection();
    *array = reinterpret_cast<bloc_array*>(tab);
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_tuple(bloc_value *v, bloc_row **row)
{
  try
  {
    bloc::Tuple * tup = reinterpret_cast<bloc::Value*>(v)->tuple();
    *row = reinterpret_cast<bloc_row*>(tup);
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_imaginary(bloc_value* v, bloc_pair **buf)
{
  try
  {
    *buf = reinterpret_cast<bloc_pair*>(reinterpret_cast<bloc::Value*>(v)->imaginary());
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_plugin(bloc_value* v, bloc_object **buf)
{
  try
  {
    bloc::Object * ob = reinterpret_cast<bloc::Value*>(v)->object();
    *buf = reinterpret_cast<bloc_object*>(ob);
    return bloc_true;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

void*
bloc_plugin_handle(bloc_object *obj)
{
  if (obj)
    return reinterpret_cast<bloc::Object*>(obj)->instance();
  return nullptr;
}

const char*
bloc_plugin_name(bloc_object *obj)
{
  if (obj)
    return reinterpret_cast<bloc::Object*>(obj)->typeIdName();
  return nullptr;
}

unsigned
bloc_plugin_typeid(bloc_object *obj)
{
  if (obj)
    return reinterpret_cast<bloc::Object*>(obj)->typeId();
  return 0;
}


unsigned
bloc_array_size(bloc_array *array)
{
  bloc::Collection * tab = reinterpret_cast<bloc::Collection*>(array);
  return (unsigned) tab->size();
}

bloc_bool
bloc_array_item(bloc_array *array, unsigned index, bloc_value **v)
{
  bloc::Collection * tab = reinterpret_cast<bloc::Collection*>(array);
  if (index < tab->size())
  {
    *v = reinterpret_cast<bloc_value*>(&tab->at(index));
    return bloc_true;
  }
  return bloc_false;
}

unsigned
bloc_tuple_size(bloc_row *row)
{
  bloc::Tuple * tup = reinterpret_cast<bloc::Tuple*>(row);
  return (unsigned) tup->size();
}

bloc_bool
bloc_tuple_item(bloc_row *row, unsigned index, bloc_value **v)
{
  bloc::Tuple * tup = reinterpret_cast<bloc::Tuple*>(row);
  if (index < tup->size())
  {
    *v = reinterpret_cast<bloc_value*>(&tup->at(index));
    return bloc_true;
  }
  return bloc_false;
}

bloc_expression*
bloc_parse_expression(bloc_context *ctx, const char *text)
{
  bloc::Context& _ctx = *reinterpret_cast<bloc::Context*>(ctx);
  bloc::StringReader reader(text);
  bloc::Parser * p = bloc::Parser::createInteractiveParser(_ctx, reader);
  try
  {
    bloc_error_raz();
    bloc::Expression * e = bloc::ParseExpression::expression(*p, _ctx);
    delete p;
    return reinterpret_cast<bloc_expression*>(e);
  }
  catch (bloc::ParseError& pe)
  {
    delete p;
    bloc_error_set(pe.what(), pe.no);
    return nullptr;
  }
}

void
bloc_free_expression(bloc_expression *e)
{
  if (e)
    delete reinterpret_cast<bloc::Expression*>(e);
}

bloc_type
bloc_expression_type(bloc_context *ctx, bloc_expression *e)
{
  const bloc::Type& type = reinterpret_cast<bloc::Expression*>(e)->type(*reinterpret_cast<bloc::Context*>(ctx));
  bloc_type t = { (bloc_type_major)type.major(), type.level() };
  return t;
}

bloc_value*
bloc_evaluate_expression(bloc_context *ctx, bloc_expression *e)
{
  try
  {
    bloc::Value& v = reinterpret_cast<bloc::Expression*>(e)->value(*reinterpret_cast<bloc::Context*>(ctx));
    /* Do not expose LVALUE to the API client, as it could be a constant that
     * must not be modified; such a modification would corrupt the context.
     */
    if (v.lvalue())
      return reinterpret_cast<bloc_value*>(&(reinterpret_cast<bloc::Context*>(ctx)->allocate(v.clone())));
    else
      return reinterpret_cast<bloc_value*>(&v);
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return nullptr;
  }
}

void
bloc_free_executable(bloc_executable *exec)
{
  if (exec)
    delete reinterpret_cast<bloc::Executable*>(exec);
}

bloc_executable*
bloc_parse_executable(bloc_context *ctx, const char *text, bloc_parsing_position *pos)
{
  try
  {
    bloc_error_raz();
    bloc::Context& _ctx = *reinterpret_cast<bloc::Context*>(ctx);
    bloc::StringReader reader(text);
    bloc::Executable * x = bloc::Parser::parse(_ctx, reader);
    return reinterpret_cast<bloc_executable*>(x);
  }
  catch (bloc::ParseError& pe)
  {
    if (pos)
    {
      pos->lno = pe.token->line;
      pos->pno = pe.token->column;
    }
    bloc_error_set(pe.what(), pe.no);
    return nullptr;
  }
}

bloc_bool
bloc_execute(bloc_executable *exec)
{
  try
  {
    if (reinterpret_cast<bloc::Executable*>(exec)->run() == 0)
      return bloc_true;
    else
      return bloc_false;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_bool
bloc_execute2(bloc_context *ctx, bloc_executable *exec)
{
  try
  {
    if (reinterpret_cast<bloc::Executable*>(exec)->run(
            *reinterpret_cast<bloc::Context*>(ctx),
            reinterpret_cast<bloc::Executable*>(exec)->statements()) == 0)
      return bloc_true;
    else
      return bloc_false;
  }
  catch (bloc::RuntimeError& re)
  {
    bloc_error_set(re.what(), re.no);
    return bloc_false;
  }
}

bloc_value*
bloc_drop_returned(bloc_context *ctx)
{
  bloc::Value * v = new bloc::Value();
  v->swap(reinterpret_cast<bloc::Context*>(ctx)->dropReturned());
  return reinterpret_cast<bloc_value*>(v);
}

void
bloc_break(bloc_context *ctx)
{
  reinterpret_cast<bloc::Context*>(ctx)->returnCondition(true);
}

void
bloc_reset_stop(bloc_context *ctx)
{
  reinterpret_cast<bloc::Context*>(ctx)->returnCondition(false);
}
