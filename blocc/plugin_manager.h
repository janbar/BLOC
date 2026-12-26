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

#ifndef PLUGIN_MANAGER_H_
#define PLUGIN_MANAGER_H_

#include "plugin.h"
#include "intrinsic_type.h"

#include <string>
#include <vector>

namespace bloc
{

struct PLUGGED_MODULE
{
  void* dlhandle;
  plugin::PluginBase* plugin;
  PLUGIN_INTERFACE interface;
  DLSYM_BRIEF brief;

  PLUGGED_MODULE();
  ~PLUGGED_MODULE();
  PLUGGED_MODULE(const PLUGGED_MODULE&) = delete;
  PLUGGED_MODULE& operator=(const PLUGGED_MODULE&) = delete;
};

class PluginManager
{

public:
  ~PluginManager();

  static PluginManager& instance();

  static void destroy();

  std::vector<const PLUGIN_INTERFACE*> reportInterfaces() const;

  unsigned findModuleTypeId(const std::string& name) const;

  const PLUGGED_MODULE& plugged(unsigned type_id) const
  {
    if (type_id < _modules.size())
        return *_modules[type_id];
    return *_modules[0];
  }

  /**
   * Load and plug a module by name
   * @param name the plugin name
   * @return the registered type id, else 0
   */
  unsigned importModuleByName(const std::string& name);

  /**
   * Load and plug a module by path
   * @param libpath the path of the library
   * @return the registered type id, else 0
   */
  unsigned importModuleByPath(const std::string& libpath);

  /**
   * Plug an embedded module (local or preloaded)
   * @param plugin the plugin instance
   * @return the registered type id, else 0
   */
  unsigned plugModuleHandle(plugin::PluginBase* plugin);

  void clearPermissions() { _trustedPluginNames.clear(); }
  void unbanPlugin(const std::string& name);
  bool bannedPlugin(const std::string& name);

  /* type helper */
  static Type makeType(PLUGIN_TYPE plugin_type, unsigned type_id);

private:
  PluginManager();

  static PluginManager * _instance;
  std::vector<PLUGGED_MODULE*> _modules;

  std::vector<std::string> _trustedPluginNames;

  unsigned registerModule(void* dlhandle);
};

}

#endif /* PLUGIN_MANAGER_H_ */
