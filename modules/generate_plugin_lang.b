import file;

function HASHSTR(key:string) return string is
begin
  return hex(hash(key), 8);
end;

function generate_source(root:string, lang:string, path:string) return string is
begin
  print "... Processing lang [" lang "]";
  filename = "plugin_lang_" + lang + ".h";
  out = file(root + filename,"w");
  out.write("#include <blocc/plugin.h>\n\n");

  prefix = "plugin_" + lang;
  secsrc = tab(0, str());

  forall k in file().dir(path) loop
    if k@1 == 1 and k@3 matches "msg_.*\\.txt" then
      print "... Processing file " path file().separator() k@3;
      # Extract the brief from filename
      brief = substr(k@3, 4, k@3.count()-8);
      txt = file(path + file().separator() + k@3, "r");
      buf:bytes, tmp:bytes, while txt.read(tmp, 1024) > 0 loop buf.concat(tmp); end loop;
      txt.close();
      txtname = prefix + "_" + HASHSTR(brief) + "_txt";

      # fill section source
      secsrc.concat("{ """ + brief + """, " + str(buf.count()) + ", " + txtname + " },\n");

      out.write("static const unsigned char " + txtname + "[] = {\n  ");
      for i in 1 to buf.count() loop
        out.write("0x" + hex(buf.at(i-1), 2));
        if i < buf.count() then
          if i % 12 == 0 then out.write(",\n  "); else out.write(", "); end if;
        end if;
      end loop;
      out.write(" };\n\n");
    end if;
  end loop;

  # write brief source
  print "... Processing brief " lang;
  out.write("static const PLUGIN_BRIEF_ROW " + prefix + "_brief[] = {\n");
  forall src in secsrc loop
    out.write("  " + src);
  end loop;
  out.write("  { 0x0, 0x0, 0x0 },\n");
  out.write("};\n\n");

  print "... File " out.filename() " has been updated";
  out.close();
  return filename;
end;

# Arguments
# 0: the plugin directory to process; plugin name is the basename

if file().stat($ARG.at(0))@1 != 2 then
  raise plugin_not_found;
end if;

PluginName = file().basename($ARG.at(0));
PluginRoot = file().dirname($ARG.at(0)) + file().separator() + PluginName + file().separator();
PluginMsgDB = PluginRoot + "msgdb";  // the subfolder containing languages/messages

print "... Generating messages for the plugin '" PluginName "'";

# Rewrite the main header
main = file(PluginRoot + "plugin_lang.h", "w");
main.write("#ifndef PLUGIN_LANG_H\n");
main.write("#define PLUGIN_LANG_H\n\n");
main.write("#include <cstring>\n");
main.write("#include <blocc/plugin.h>\n");

langsrc = tab(0, str());

# for all languages, generate an header
forall e in file().dir(PluginMsgDB) loop
  if e@1 == 2 and e@3 matches "lang_.*" then
    lang = substr(e@3, 5);
    fn = generate_source(PluginRoot, lang, PluginMsgDB + file().separator() + e@3);
    main.write("#include """ + fn + """\n");
    langsrc.concat("{ """ + lang + """, " + "plugin_" + lang + "_brief },\n");
  end if;
end loop;

main.write("\n");

main.write("static const PLUGIN_LANG_ROW plugin_lang[] = {\n");
forall src in langsrc loop
   main.write("  " + src);
end loop;
main.write("  { 0x0, 0x0 },\n");
main.write("};\n\n");

# define PLUGIN_brief
main.write("extern ""C"" LIBBLOC_DLL_EXPORT unsigned PLUGIN_brief(\n");
main.write("        const char* lang, const char* brief, const unsigned char** msg)\n");
main.write("{\n");
main.write("  if (!lang || !brief || !msg)\n");
main.write("    return 0;\n");
main.write("  const PLUGIN_LANG_ROW * p = plugin_lang;\n");
main.write("  size_t lz = ::strlen(lang);\n");
main.write("  while (p->lang)\n");
main.write("  {\n");
main.write("    if (::strncmp(p->lang, lang, lz) == 0)\n");
main.write("    {\n");
main.write("      const PLUGIN_BRIEF_ROW * b = p->brief_table;\n");
main.write("      size_t bz = ::strlen(brief);\n");
main.write("      while (b->brief)\n");
main.write("      {\n");
main.write("        if (::strncmp(b->brief, brief, bz) == 0)\n");
main.write("        {\n");
main.write("          *msg = b->text;\n");
main.write("          return b->text_len;\n");
main.write("        }\n");
main.write("        ++b;\n");
main.write("      }\n");
main.write("      return 0;\n");
main.write("    }\n");
main.write("    ++p;\n");
main.write("  }\n");
main.write("  return 0;\n");
main.write("}\n");

main.write("\n#endif /* PLUGIN_LANG_H */\n");

print "... File " main.filename() " has been updated";
main.close();

print "Elapsed: " getsys("clock");
