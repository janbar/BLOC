#ifndef PLUGIN_LANG_H
#define PLUGIN_LANG_H

#include <cstring>
#include <blocc/plugin.h>
#include "plugin_lang_en.h"

static const PLUGIN_LANG_ROW plugin_lang[] = {
  { "en", plugin_en_brief },
  { 0x0, 0x0 },
};

extern "C" LIBBLOC_DLL_EXPORT unsigned PLUGIN_brief(
        const char* lang, const char* brief, const unsigned char** msg)
{
  if (!lang || !brief || !msg)
    return 0;
  const PLUGIN_LANG_ROW * p = plugin_lang;
  size_t lz = ::strlen(lang);
  while (p->lang)
  {
    if (::strncmp(p->lang, lang, lz) == 0)
    {
      const PLUGIN_BRIEF_ROW * b = p->brief_table;
      size_t bz = ::strlen(brief);
      while (b->brief)
      {
        if (::strncmp(b->brief, brief, bz) == 0)
        {
          *msg = b->text;
          return b->text_len;
        }
        ++b;
      }
      return 0;
    }
    ++p;
  }
  return 0;
}

#endif /* PLUGIN_LANG_H */
