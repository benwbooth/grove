#include "ben_common.hpp"

ben::Array<TagDef> core_search__grove_default_tags() {
  BEN_TRACE_FN("core_search__grove_default_tags", "src/core_search.ben", 22);
  BEN_TRACE_LINE(23);
  return ben::make_arr_or_tup(TagDef{ben::String("Red"), static_cast<int64_t>(255LL), static_cast<int64_t>(69LL), static_cast<int64_t>(58LL)}, TagDef{ben::String("Orange"), static_cast<int64_t>(255LL), static_cast<int64_t>(159LL), static_cast<int64_t>(10LL)}, TagDef{ben::String("Yellow"), static_cast<int64_t>(255LL), static_cast<int64_t>(214LL), static_cast<int64_t>(10LL)}, TagDef{ben::String("Green"), static_cast<int64_t>(48LL), static_cast<int64_t>(209LL), static_cast<int64_t>(88LL)}, TagDef{ben::String("Blue"), static_cast<int64_t>(10LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL)}, TagDef{ben::String("Purple"), static_cast<int64_t>(191LL), static_cast<int64_t>(90LL), static_cast<int64_t>(242LL)}, TagDef{ben::String("Gray"), static_cast<int64_t>(142LL), static_cast<int64_t>(142LL), static_cast<int64_t>(147LL)});
}

bool core_search___glob_match_at(const ben::String& pat, int64_t pi, const ben::String& txt, int64_t ti) {
  BEN_TRACE_FN("core_search___glob_match_at", "src/core_search.ben", 33);
  BEN_TRACE_LINE(34);
  auto pn = __ben_field_or_len(pat);
  BEN_TRACE_LINE(35);
  auto tn = __ben_field_or_len(txt);
  BEN_TRACE_LINE(36);
  if (((pi == pn) && (ti == tn))) {
    return true;
  }
  BEN_TRACE_LINE(38);
  if ((pi == pn)) {
    return false;
  }
  BEN_TRACE_LINE(40);
  auto pc = ben::ben_slice(pat, pi, (pi + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(41);
  if ((pc == ben::String("*"))) {
    auto k = ti;
    while ((k <= tn)) {
      if (core_search___glob_match_at(pat, (pi + static_cast<int64_t>(1LL)), txt, k)) {
        return true;
      }
      k += static_cast<int64_t>(1LL);
    }
    return false;
  }
  BEN_TRACE_LINE(48);
  if ((ti == tn)) {
    return false;
  }
  BEN_TRACE_LINE(50);
  auto tc = ben::ben_slice(txt, ti, (ti + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(51);
  if ((pc == ben::String("?"))) {
    return core_search___glob_match_at(pat, (pi + static_cast<int64_t>(1LL)), txt, (ti + static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(53);
  if ((pc == ben::String("["))) {
    auto end_idx = (pi + static_cast<int64_t>(1LL));
    auto negate = false;
    if (((end_idx < pn) && ((ben::ben_slice(pat, end_idx, (end_idx + static_cast<int64_t>(1LL))) == ben::String("!")) || (ben::ben_slice(pat, end_idx, (end_idx + static_cast<int64_t>(1LL))) == ben::String("^"))))) {
      negate = true;
      end_idx += static_cast<int64_t>(1LL);
    }
    auto matched = false;
    auto found_close = false;
    auto j = end_idx;
    while ((j < pn)) {
      auto c = ben::ben_slice(pat, j, (j + static_cast<int64_t>(1LL)));
      if (((c == ben::String("]")) && (j > end_idx))) {
        found_close = true;
        end_idx = j;
        break;
      }
      if (((((j + static_cast<int64_t>(2LL)) < pn) && (ben::ben_slice(pat, (j + static_cast<int64_t>(1LL)), (j + static_cast<int64_t>(2LL))) == ben::String("-"))) && (ben::ben_slice(pat, (j + static_cast<int64_t>(2LL)), (j + static_cast<int64_t>(3LL))) != ben::String("]")))) {
        auto lo = ben::ben_slice(pat, j, (j + static_cast<int64_t>(1LL)));
        auto hi = ben::ben_slice(pat, (j + static_cast<int64_t>(2LL)), (j + static_cast<int64_t>(3LL)));
        if (((tc >= lo) && (tc <= hi))) {
          matched = true;
        }
        j += static_cast<int64_t>(3LL);
      } else {
        if ((tc == c)) {
          matched = true;
        }
        j += static_cast<int64_t>(1LL);
      }
    }
    if (found_close) {
      if (negate) {
        matched = (!matched);
      }
      if (matched) {
        return core_search___glob_match_at(pat, (end_idx + static_cast<int64_t>(1LL)), txt, (ti + static_cast<int64_t>(1LL)));
      }
      return false;
    }
  }
  BEN_TRACE_LINE(84);
  if ((pc == tc)) {
    return core_search___glob_match_at(pat, (pi + static_cast<int64_t>(1LL)), txt, (ti + static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(86);
  return false;
}

bool core_search__grove_glob_match(const ben::String& pattern, const ben::String& name) {
  BEN_TRACE_FN("core_search__grove_glob_match", "src/core_search.ben", 88);
  BEN_TRACE_LINE(89);
  auto p = string__to_ascii_lower(pattern);
  BEN_TRACE_LINE(90);
  auto t = string__to_ascii_lower(name);
  BEN_TRACE_LINE(91);
  return core_search___glob_match_at(p, static_cast<int64_t>(0LL), t, static_cast<int64_t>(0LL));
}

bool core_search__grove_has_glob(const ben::String& query) {
  BEN_TRACE_FN("core_search__grove_has_glob", "src/core_search.ben", 93);
  BEN_TRACE_LINE(94);
  return ((ben::contains_any(query, ben::String("*")) || ben::contains_any(query, ben::String("?"))) || ben::contains_any(query, ben::String("[")));
}

bool core_search__grove_name_matches(const ben::String& query, const ben::String& name) {
  BEN_TRACE_FN("core_search__grove_name_matches", "src/core_search.ben", 96);
  BEN_TRACE_LINE(97);
  auto q = query.trim();
  BEN_TRACE_LINE(98);
  if (q.empty()) {
    return true;
  }
  BEN_TRACE_LINE(100);
  if (core_search__grove_has_glob(q)) {
    return core_search__grove_glob_match(q, name);
  }
  BEN_TRACE_LINE(102);
  auto low = string__to_ascii_lower(name);
  BEN_TRACE_LINE(103);
  { auto __ben_iter = ben::str_split(string__to_ascii_lower(q), ben::String(" "));
  for (const auto& word : __ben_iter) {
    auto w = word.trim();
    if (((!w.empty()) && (!ben::contains_any(low, w)))) {
      return false;
    }
  } }
  BEN_TRACE_LINE(107);
  return true;
}

bool core_search__grove_kind_matches(const ben::String& kind, const DirEntry& e) {
  BEN_TRACE_FN("core_search__grove_kind_matches", "src/core_search.ben", 109);
  BEN_TRACE_LINE(110);
  if ((kind.empty() || (kind == ben::String("all")))) {
    return true;
  }
  BEN_TRACE_LINE(112);
  if ((kind == ben::String("folder"))) {
    return e.is_dir;
  }
  BEN_TRACE_LINE(114);
  if (e.is_dir) {
    return false;
  }
  BEN_TRACE_LINE(116);
  auto ext = e.ext;
  BEN_TRACE_LINE(117);
  if ((kind == ben::String("image"))) {
    return ((((((((((ext == ben::String("png")) || (ext == ben::String("jpg"))) || (ext == ben::String("jpeg"))) || (ext == ben::String("webp"))) || (ext == ben::String("gif"))) || (ext == ben::String("svg"))) || (ext == ben::String("heic"))) || (ext == ben::String("avif"))) || (ext == ben::String("bmp"))) || (ext == ben::String("tiff")));
  }
  BEN_TRACE_LINE(119);
  if ((kind == ben::String("video"))) {
    return ((((((ext == ben::String("mp4")) || (ext == ben::String("mkv"))) || (ext == ben::String("webm"))) || (ext == ben::String("mov"))) || (ext == ben::String("avi"))) || (ext == ben::String("m4v")));
  }
  BEN_TRACE_LINE(121);
  if ((kind == ben::String("audio"))) {
    return ((((((ext == ben::String("mp3")) || (ext == ben::String("flac"))) || (ext == ben::String("ogg"))) || (ext == ben::String("wav"))) || (ext == ben::String("m4a"))) || (ext == ben::String("opus")));
  }
  BEN_TRACE_LINE(123);
  if ((kind == ben::String("pdf"))) {
    return (ext == ben::String("pdf"));
  }
  BEN_TRACE_LINE(125);
  if ((kind == ben::String("document"))) {
    return (((((((ext == ben::String("pdf")) || (ext == ben::String("txt"))) || (ext == ben::String("md"))) || (ext == ben::String("doc"))) || (ext == ben::String("docx"))) || (ext == ben::String("odt"))) || (ext == ben::String("rtf")));
  }
  BEN_TRACE_LINE(127);
  if ((kind == ben::String("archive"))) {
    return ((((((((ext == ben::String("zip")) || (ext == ben::String("tar"))) || (ext == ben::String("gz"))) || (ext == ben::String("xz"))) || (ext == ben::String("zst"))) || (ext == ben::String("7z"))) || (ext == ben::String("rar"))) || (ext == ben::String("iso")));
  }
  BEN_TRACE_LINE(129);
  if ((kind == ben::String("code"))) {
    return ((((((((((((ext == ben::String("ben")) || (ext == ben::String("rs"))) || (ext == ben::String("py"))) || (ext == ben::String("js"))) || (ext == ben::String("ts"))) || (ext == ben::String("c"))) || (ext == ben::String("cpp"))) || (ext == ben::String("h"))) || (ext == ben::String("qml"))) || (ext == ben::String("sh"))) || (ext == ben::String("json"))) || (ext == ben::String("toml")));
  }
  BEN_TRACE_LINE(131);
  return true;
}

void core_search___walk_search(const ben::String& dir, const ben::String& query, const ben::String& kind_filter, int64_t depth, int64_t max_depth, int64_t max_res, ben::Array<DirEntry>& out) {
  BEN_TRACE_FN("core_search___walk_search", "src/core_search.ben", 133);
  BEN_TRACE_LINE(134);
  if (((__ben_field_or_len(out) >= max_res) || (depth > max_depth))) {
    return;
  }
  BEN_TRACE_LINE(136);
  ben::Array<ben::String> empty;
  BEN_TRACE_LINE(137);
  auto names = ben::or_else(fs_list_dir(dir), empty);
  BEN_TRACE_LINE(138);
  { auto __ben_iter = names;
  for (const auto& nm : __ben_iter) {
    if ((__ben_field_or_len(out) >= max_res)) {
      break;
    }
    if ((((nm.empty() || (nm == ben::String("."))) || (nm == ben::String(".."))) || ben::str_starts_with(nm, ben::String(".")))) {
      continue;
    }
    auto fp = (ben::to_str(dir) + ben::String("/") + ben::to_str(nm));
    if ((dir == ben::String("/"))) {
      fp = (ben::String("/") + ben::to_str(nm));
    }
    auto is_d = core_fs__grove_is_dir(fp);
    auto e = DirEntry{nm, fp, is_d, false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), core_fs__grove_kind_label(nm, is_d), core_fs__grove_ext(nm), ben::String(""), false, ben::String("")};
    if ((core_search__grove_name_matches(query, nm) && core_search__grove_kind_matches(kind_filter, e))) {
      out.push_back(e);
    }
    if ((is_d && (depth < max_depth))) {
      core_search___walk_search(fp, query, kind_filter, (depth + static_cast<int64_t>(1LL)), max_depth, max_res, out);
    }
  } }
  BEN_TRACE_LINE(164);
  ben::Unit{};
}

DirListing core_search__grove_search_run(const ben::String& root, const ben::String& query, const ben::String& kind_filter, bool content_mode, int64_t max_res) {
  BEN_TRACE_FN("core_search__grove_search_run", "src/core_search.ben", 166);
  BEN_TRACE_LINE(167);
  ben::Array<DirEntry> out;
  BEN_TRACE_LINE(168);
  if ((content_mode && (!query.trim().empty()))) {
    auto rg = process__which(ben::String("rg"));
    auto r_ok = false;
    auto raw = ben::String("");
    if ((!rg.empty())) {
      auto r = process__run_cmd(rg, ben::make_arr_or_tup(ben::String("-l"), ben::String("--max-count=1"), ben::String("--hidden"), ben::String("--glob"), ben::String("!.git"), query.trim(), root));
      if ((!(!static_cast<bool>(r)))) {
        raw = ben::or_else(r, ben::String(""));
        r_ok = true;
      }
    }
    if ((!r_ok)) {
      auto r2 = process__run_cmd(ben::String("grep"), ben::make_arr_or_tup(ben::String("-rlI"), query.trim(), root));
      if ((!(!static_cast<bool>(r2)))) {
        raw = ben::or_else(r2, ben::String(""));
      }
    }
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& ln : __ben_iter) {
      auto fp = ln.trim();
      if (fp.empty()) {
        continue;
      }
      auto nm = core_fs__grove_basename(fp);
      auto e = DirEntry{nm, fp, false, ben::str_starts_with(nm, ben::String(".")), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), core_fs__grove_kind_label(nm, false), core_fs__grove_ext(nm), ben::String(""), false, ben::String("")};
      if (core_search__grove_kind_matches(kind_filter, e)) {
        out.push_back(e);
        if ((__ben_field_or_len(out) >= max_res)) {
          break;
        }
      }
    } }
  } else {
    core_search___walk_search(root, query, kind_filter, static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), max_res, out);
  }
  BEN_TRACE_LINE(206);
  int64_t dirs = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(207);
  int64_t files = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(208);
  { auto __ben_iter = out;
  for (const auto& e : __ben_iter) {
    if (e.is_dir) {
      dirs += static_cast<int64_t>(1LL);
    } else {
      files += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(213);
  return DirListing{(ben::String("search:") + ben::to_str(query)), (ben::String("Search: ") + ben::to_str(query)), ben::move(out), dirs, files, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String("")};
}

ben::String core_search___tags_file() {
  BEN_TRACE_FN("core_search___tags_file", "src/core_search.ben", 224);
  BEN_TRACE_LINE(225);
  return (ben::to_str(core_settings__grove_config_dir()) + ben::String("/tags.tsv"));
}

bool core_search__grove_set_item_tag(const ben::String& path, const ben::String& tag) {
  BEN_TRACE_FN("core_search__grove_set_item_tag", "src/core_search.ben", 227);
  BEN_TRACE_LINE(228);
  auto dir = core_settings__grove_config_dir();
  BEN_TRACE_LINE(229);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(230);
  auto p = core_search___tags_file();
  BEN_TRACE_LINE(231);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(232);
  if (fs__path_exists(p)) {
    auto raw = ben::or_else(fs__read_text(p), ben::String(""));
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& ln : __ben_iter) {
      auto t = ln.trim();
      if (t.empty()) {
        continue;
      }
      auto cols = ben::str_split(t, ben::String("\t"));
      if (((__ben_field_or_len(cols) >= static_cast<int64_t>(2LL)) && (ben::get_idx<0>(cols) != path))) {
        lines.push_back(t);
      }
    } }
  }
  BEN_TRACE_LINE(241);
  if ((!tag.empty())) {
    lines.push_back((ben::to_str(path) + ben::String("\t") + ben::to_str(tag)));
  }
  BEN_TRACE_LINE(243);
  auto r = fs__write_text(p, (ben::str_join(lines, ben::String("\n")) + ben::String("\n")));
  BEN_TRACE_LINE(244);
  return (!(!static_cast<bool>(r)));
}

DirListing core_search__grove_items_with_tag(const ben::String& tag) {
  BEN_TRACE_FN("core_search__grove_items_with_tag", "src/core_search.ben", 246);
  BEN_TRACE_LINE(247);
  auto p = core_search___tags_file();
  BEN_TRACE_LINE(248);
  ben::Array<DirEntry> out;
  BEN_TRACE_LINE(249);
  if (fs__path_exists(p)) {
    auto raw = ben::or_else(fs__read_text(p), ben::String(""));
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& ln : __ben_iter) {
      auto cols = ben::str_split(ln.trim(), ben::String("\t"));
      if (((__ben_field_or_len(cols) >= static_cast<int64_t>(2LL)) && (ben::get_idx<1>(cols) == tag))) {
        auto fp = ben::get_idx<0>(cols);
        if (fs__path_exists(fp)) {
          auto nm = core_fs__grove_basename(fp);
          auto is_d = core_fs__grove_is_dir(fp);
          out.push_back(DirEntry{nm, fp, is_d, ben::str_starts_with(nm, ben::String(".")), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), core_fs__grove_kind_label(nm, is_d), core_fs__grove_ext(nm), tag, false, ben::String("")});
        }
      }
    } }
  }
  BEN_TRACE_LINE(271);
  int64_t dirs = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(272);
  int64_t files = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(273);
  { auto __ben_iter = out;
  for (const auto& e : __ben_iter) {
    if (e.is_dir) {
      dirs += static_cast<int64_t>(1LL);
    } else {
      files += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(278);
  return DirListing{(ben::String("tag:") + ben::to_str(tag)), (ben::String("Tag: ") + ben::to_str(tag)), ben::move(out), dirs, files, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String("")};
}

ben::Array<SmartFolder> core_search__grove_load_smart_folders() {
  BEN_TRACE_FN("core_search__grove_load_smart_folders", "src/core_search.ben", 289);
  BEN_TRACE_LINE(290);
  ben::Array<SmartFolder> out;
  BEN_TRACE_LINE(291);
  auto p = (ben::to_str(core_settings__grove_config_dir()) + ben::String("/smart_folders.tsv"));
  BEN_TRACE_LINE(292);
  if ((!fs__path_exists(p))) {
    auto home = ben::or_else(env__get_env(ben::String("HOME")), ben::String("/home/ben"));
    return ben::make_arr_or_tup(SmartFolder{ben::String("Recent Documents"), home, ben::String("*"), ben::String("document"), false}, SmartFolder{ben::String("Images"), home, ben::String("*"), ben::String("image"), false});
  }
  BEN_TRACE_LINE(298);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(299);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& ln : __ben_iter) {
    auto cols = ben::str_split(ln.trim(), ben::String("\t"));
    if ((__ben_field_or_len(cols) >= static_cast<int64_t>(4LL))) {
      auto cm = ((__ben_field_or_len(cols) >= static_cast<int64_t>(5LL)) && (ben::get_idx<4>(cols) == ben::String("1")));
      out.push_back(SmartFolder{ben::get_idx<0>(cols), ben::get_idx<1>(cols), ben::get_idx<2>(cols), ben::get_idx<3>(cols), cm});
    }
  } }
  BEN_TRACE_LINE(304);
  return out;
}

bool core_search__grove_save_smart_folder(const SmartFolder& sf) {
  BEN_TRACE_FN("core_search__grove_save_smart_folder", "src/core_search.ben", 306);
  BEN_TRACE_LINE(307);
  auto dir = core_settings__grove_config_dir();
  BEN_TRACE_LINE(308);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(309);
  auto p = (ben::to_str(dir) + ben::String("/smart_folders.tsv"));
  BEN_TRACE_LINE(310);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(311);
  if (fs__path_exists(p)) {
    auto raw = ben::or_else(fs__read_text(p), ben::String(""));
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& ln : __ben_iter) {
      auto t = ln.trim();
      if (((!t.empty()) && (!ben::str_starts_with(t, (ben::to_str(sf.name) + ben::String("\t")))))) {
        lines.push_back(t);
      }
    } }
  }
  BEN_TRACE_LINE(317);
  auto cm = ben::String("0");
  BEN_TRACE_LINE(318);
  if (sf.content_mode) {
    cm = ben::String("1");
  }
  BEN_TRACE_LINE(320);
  lines.push_back((ben::to_str(sf.name) + ben::String("\t") + ben::to_str(sf.root) + ben::String("\t") + ben::to_str(sf.query) + ben::String("\t") + ben::to_str(sf.kind) + ben::String("\t") + ben::to_str(cm)));
  BEN_TRACE_LINE(321);
  auto r = fs__write_text(p, (ben::str_join(lines, ben::String("\n")) + ben::String("\n")));
  BEN_TRACE_LINE(322);
  return (!(!static_cast<bool>(r)));
}

