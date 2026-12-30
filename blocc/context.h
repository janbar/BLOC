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

#ifndef CONTEXT_H_
#define CONTEXT_H_

#include "symbol.h"
#include "template_stack.h"
#include "exception_runtime.h"
#include "value.h"

#include <string>
#include <forward_list>
#include <algorithm>
#include <chrono>

namespace bloc
{

class Statement;
class Controller;
class FunctorManager;

class Context
{

public:
  virtual ~Context();
  Context();
  Context& operator=(const Context&) = delete;
  Context(int fd_out, int fd_err);

  Context * clone() const;

  Context * clone(int fd_out, int fd_err) const;

  /**
   * Purge the context including all symbols and storage pool.
   * Any executables previously built with the context will no longer work.
   */
  void purge();

  /*========================================================================*/
  /* Symbol and pointer                                                     */
  /*========================================================================*/

  /**
   * Returns the pointer to the symbol with the given name, or null.
   * Note that the symbol name must be in UPPERCASE.
   * Note that calling RegisterSymbol() will invalidate the returned pointer.
   * @param name        the name
   * @return            the pointer to the found symbol
   */
  Symbol * findSymbol(const std::string& name)
  {
    for (MemorySlot& e : _storage_pool)
    {
      if (e.symbol.name() == name)
        return &e.symbol;
    }
    return nullptr;
  }

  /**
   * Returns the symbol with the given identifier.
   * Note that no bounds checking is performed.
   * Note that calling RegisterSymbol() will invalidate the returned reference.
   * @param id          the identifier of memory slot
   * @return            the symbol
   */
  Symbol& getSymbol(unsigned id)
  {
    return _storage_pool[id].symbol;
  }

  void parsingBegin();

  void parsingEnd();

  bool parsing() const
  {
    return (_symbol_recovery != nullptr);
  }

  /**
   * Register a symbol with the given type.
   * WARNING: Registering a new symbol will invalidate all previous references
   * to value ​​and symbol stored in the context.
   * @param name        the name
   * @param type        the type
   * @return            the registered symbol
   */
  Symbol& registerSymbol(const std::string& name, const Type& type);

  /**
   * Returns the pointer to the value bound to the given name, or null.
   * Note that the symbol name must be in UPPERCASE.
   * Note that calling RegisterSymbol() will invalidate the returned pointer.
   * @param name        the name
   * @return            the pointer to the value
   */
  Value * loadVariable(const std::string& symbolName)
  {
    const Symbol * symbol = findSymbol(symbolName);
    if (symbol)
      return &loadVariable(symbol->id());
    return nullptr;
  }

  /**
   * Returns the value bound to the given symbol identifier.
   * Note that calling RegisterSymbol() will invalidate the returned reference.
   * @param id          the symbol id
   * @return            the value
   */
  Value& loadVariable(unsigned id)
  {
    return _storage_pool[id].value;
  }

  /**
   * Clear the value bound to the given symbol identifier.
   * @param id          the symbol id
   */
  void clearVariable(unsigned id)
  {
    _storage_pool[id].value = Value();
  }

  /**
   * Bind the given value to the given symbol identifier.
   * Note that values are swapped, therefore the passed value will contain the
   * payload of the old bound value.
   * Note that calling RegisterSymbol() will invalidate the returned reference.
   * @param id          the symbol id
   * @param value       the value
   * @return            the bound value
   */
  Value& storeVariable(unsigned id, Value&& e);

  void describeSymbol(const std::string& name);
  void describeSymbol(unsigned id);

  void dumpVariables();


  /*========================================================================*/
  /* Functors                                                               */
  /*========================================================================*/

  /**
   * Returns the root manager of this
   */
  FunctorManager& functorManager() { return *_fctm; }

  void dumpFunctors();

  /*========================================================================*/
  /* Control and stack                                                      */
  /*========================================================================*/

  void stackControl(const Controller * stmt, void * data)
  {
    _controlstack.stack({stmt, data});
  }

  /**
   * @return the statement having the control
   */
  const Controller * topControl()
  {
    return _controlstack.empty() ? nullptr : _controlstack.top().stmt;
  }

  /**
   * @return the payload of control
   */
  void * topControlData()
  {
    return _controlstack.empty() ? nullptr : _controlstack.top().data;
  }

  void unstackControl();

  size_t execLevel() const { return _execstack.size(); }

  const Statement * execStatement() const { return _execstack.top(); }

  void execBegin(const Statement * s) { _execstack.stack(s); }

  void execEnd() { _execstack.unstack(); }

  bool stopCondition() const
  {
    return ((_flags & (FLAG_BREAK|FLAG_CONTINUE|FLAG_RETURN)) != 0
            || _root->returnCondition()); /* handle program exit */
  }

  void breakCondition(bool b)
  {
    if (b) _flags |= FLAG_BREAK; else _flags &= ~(FLAG_BREAK);
  }

  bool breakCondition() const { return (_flags & FLAG_BREAK) != 0; }

  void continueCondition(bool b)
  {
    if (b) _flags |= FLAG_CONTINUE; else _flags &= ~(FLAG_CONTINUE);
  }

  bool continueCondition() const { return (_flags & FLAG_CONTINUE) != 0; }

  void returnCondition(bool b)
  {
    if (b) _flags |= FLAG_RETURN; else _flags &= ~(FLAG_RETURN);
  }

  bool returnCondition() const { return (_flags & FLAG_RETURN) != 0; }

  void saveReturned(Value& ret);

  /**
   * Returns the returned value by the last RUN.
   * @return the value
   */
  Value& dropReturned() { return _returned; }

  /*========================================================================*/
  /* Events                                                                 */
  /*========================================================================*/

  void onStatementEnd(const Statement * s) { _temporary_storage.clear(); }

  void onRuntimeError();

  /*========================================================================*/
  /* Trace                                                                  */
  /*========================================================================*/

  double timestamp() const
  {
    auto ts = std::chrono::steady_clock::now();
    std::chrono::duration<double> diff = ts - _ts_init;
    return diff.count();
  }

  double elapsed(double from) const
  {
    auto ts = std::chrono::steady_clock::now();
    std::chrono::duration<double> diff = ts - _ts_init;
    return (diff.count() - from);
  }

  void trace(bool b);

  bool trace() const { return (_flags & FLAG_TRACE) != 0; }

  void recursion(uint8_t r) { _recursion = r; }

  uint8_t recursion() const { return _recursion; }

  /*========================================================================*/
  /* Temporary storage management                                           */
  /*========================================================================*/

  Value& allocate(Value&& v) { return _temporary_storage.keep(std::move(v)); }

  size_t allocationCount() const { return _temporary_storage.count(); }

  void deallocate(size_t hwm) { _temporary_storage.free(hwm); }

  /**
   * Purge temporary storage allocated by a standalone expression or statement.
   * Unlike running Executable where purging is performed after completion or
   * failure, a manual purge of working allocations is required:
   *
   * Processing an Expression:
   * It is obvious that the working memory is needed as long as the payload has
   * not been processed. Also the memory is not freed on exception. So in any
   * case we have to perform the purge, either after the payload has been
   * processed, or catching exception RuntimeError.
   * Examples:
   *   try {
   *     Expression * e = Parser.parseExpression();
   *     result = e->value(ctx).clone();
   *     delete e;
   *     ctx.purgeWorkingMemory();  --> run the purge after copying result
   *   } catch (RuntimeError& re) {
   *     ctx.purgeWorkingMemory();  --> run the purge on exception
   *     ...
   *   }
   *
   * Processing a Statement:
   * Upon successful completion, purging is performed automatically. It is only
   * in case of failure that we have to manually execute the purge.
   * Examples:
   *   try {
   *     Statement * s = Parser.parseStatement();
   *     Statement * s_nxt = s;
   *     while (s_nxt) {
   *       s_nxt = s_nxt->doit(ctx);
   *       ...
   *     }
   *   } catch (RuntimeError& re) {
   *     ctx.purgeWorkingMemory();  --> run the purge on exception
   *     ...
   *   }
   */
  void purgeWorkingMemory() { _temporary_storage.purge(); }

  /*========================================================================*/
  /* Environment                                                            */
  /*========================================================================*/

  FILE * ctxout() const { return _sout; }
  FILE * ctxerr() const { return _serr; }

  void error(const RuntimeError& error) { _last_error = error; }
  const RuntimeError& error() { return _last_error; }

  static const char * version();

  static const char * versionHeader();

  static int compatible();

  static const char * country();

  static const char * language();

  static double random(double max);

  /**
   * Set context as trusted to allow use of restricted plugins
   * @param b enable or disable use of restricted plugins
   */
  void trusted(bool b);

  bool trusted() const { return (_flags & FLAG_TRUSTED) != 0; }

  /* public constants */
  Value& valTrue() noexcept { return _const_true; }
  Value& valFalse() noexcept { return _const_false; }
  Value& valBNull() noexcept { return _const_bnull; }

private:
  Context * _root;
  FunctorManager * _fctm = nullptr;

  struct BackedSymbol
  {
    unsigned id;
    Type type;
    explicit BackedSymbol(const Symbol& s) : id(s.id()), type(s.type()) { }
    ~BackedSymbol() = default;
  };

  std::vector<BackedSymbol> * _symbol_recovery = nullptr;

  FILE * _sout = nullptr; // stream for output
  FILE * _serr = nullptr; // stream for errors

  enum Flag
  {
    FLAG_TRUSTED    = 0x01,
    FLAG_BREAK      = 0x02,
    FLAG_CONTINUE   = 0x04,
    FLAG_RETURN     = 0x08,
    FLAG_TRACE      = 0x10,
  };
  uint8_t _flags = 0;

  uint8_t _recursion = 0;

  std::chrono::steady_clock::time_point _ts_init;

  /* memory slots */
  struct MemorySlot
  {
    Value value;
    Symbol symbol;

    ~MemorySlot() = default;

    explicit MemorySlot(const Symbol& s)
    : value(s.type())
    , symbol(s) { }

    explicit MemorySlot(Symbol&& s)
    : value(s.type())
    , symbol(std::move(s)) { }

    explicit MemorySlot(const MemorySlot& m)
    : value(std::move(m.value.clone().to_lvalue(true)))
    , symbol(m.symbol) { }

    MemorySlot& operator=(const MemorySlot& m)
    {
      value = std::move(m.value.clone().to_lvalue(true));
      symbol = m.symbol;
      return *this;
    }

    explicit MemorySlot(MemorySlot&& m) noexcept
    : value(std::move(m.value))
    , symbol(std::move(m.symbol)) { }

    MemorySlot& operator=(MemorySlot&& m) noexcept
    {
      if (this == &m)
        return *this;
      value = std::move(m.value);
      symbol = std::move(m.symbol);
      return *this;
    }
  };

  std::vector<MemorySlot> _storage_pool;

  /* stack of looping statement */
  struct Control
  {
    /* the statement that takes control */
    const Controller * stmt;
    /* the opaque data held by the statement */
    void * data;
  };

  Stack<Control> _controlstack;

  /* stack of block statement */
  Stack<const Statement*> _execstack;

  /* temporary pool */
  class Pool
  {
    size_t wm = 0;
    std::vector<Value*> pool;
  public:
    Pool() { }
    Pool(const Pool&) = delete;
    Pool& operator=(const Pool&) = delete;
    ~Pool()
    {
      for (Value * v : pool)
        delete v;
    }
    Value& keep(Value&& v)
    {
      if (wm < pool.size())
        pool[wm]->swap(std::move(v));
      else
        pool.push_back(new Value(std::move(v)));
      return *pool[wm++];
    }
    void clear()
    {
      wm = 0;
    }
    void purge()
    {
      wm = 0;
      for (Value * v : pool)
        v->swap(Value());
    }
    size_t count() const { return wm; }
    size_t reserved() const { return pool.size(); }
    void free(size_t hwm) { if (hwm < wm) wm = hwm; }
  };

  Pool _temporary_storage;

  RuntimeError _last_error;

  Value _returned;

  /* constants */
  Value _const_true;
  Value _const_false;
  Value _const_bnull;

  void _init() noexcept;

  friend class FunctorManager;
  explicit Context(const Context& ctx);
  Context * createChildShell(Context& root) const;
  Context * createChildRuntime(Context& root, uint8_t recursion) const;
};

}

#endif /* CONTEXT_H_ */
