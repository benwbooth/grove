#include "ben_common.hpp"

bool core_archives__grove_is_archive_path(const ben::String& path) {
  BEN_TRACE_FN("core_archives__grove_is_archive_path", "src/core_archives.ben", 18);
  BEN_TRACE_LINE(19);
  auto ext = core_fs__grove_ext(core_fs__grove_basename(path));
  BEN_TRACE_LINE(20);
  return ((((((((((((((ext == ben::String("zip")) || (ext == ben::String("tar"))) || (ext == ben::String("gz"))) || (ext == ben::String("tgz"))) || (ext == ben::String("xz"))) || (ext == ben::String("txz"))) || (ext == ben::String("zst"))) || (ext == ben::String("bz2"))) || (ext == ben::String("7z"))) || (ext == ben::String("rar"))) || (ext == ben::String("iso"))) || (ext == ben::String("cab"))) || (ext == ben::String("deb"))) || (ext == ben::String("rpm")));
}

ben::String core_archives___pick_archiver() {
  BEN_TRACE_FN("core_archives___pick_archiver", "src/core_archives.ben", 22);
  BEN_TRACE_LINE(23);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("bsdtar"), ben::String("tar"), ben::String("7z"), ben::String("unzip"));
  for (const auto& tool : __ben_iter) {
    if ((!process__which(tool).empty())) {
      return tool;
    }
  } }
  BEN_TRACE_LINE(26);
  return ben::String("");
}

ArchiveResult core_archives__grove_archive_list(const ben::String& path) {
  BEN_TRACE_FN("core_archives__grove_archive_list", "src/core_archives.ben", 28);
  BEN_TRACE_LINE(29);
  if ((!fs__path_exists(path))) {
    return ArchiveResult{false, (ben::String("Archive not found: ") + ben::to_str(path)), {}};
  }
  BEN_TRACE_LINE(31);
  ben::Array<ArchiveEntry> out;
  BEN_TRACE_LINE(32);
  auto ext = core_fs__grove_ext(core_fs__grove_basename(path));
  BEN_TRACE_LINE(33);
  auto raw = ben::String("");
  BEN_TRACE_LINE(34);
  auto ok = false;
  BEN_TRACE_LINE(35);
  if ((!process__which(ben::String("bsdtar")).empty())) {
    auto r = process__run_cmd(ben::String("bsdtar"), ben::make_arr_or_tup(ben::String("-tvf"), path));
    if ((!(!static_cast<bool>(r)))) {
      raw = ben::or_else(r, ben::String(""));
      ok = true;
    }
  } else {
    if (((ext == ben::String("zip")) && (!process__which(ben::String("unzip")).empty()))) {
      auto r = process__run_cmd(ben::String("unzip"), ben::make_arr_or_tup(ben::String("-l"), path));
      if ((!(!static_cast<bool>(r)))) {
        raw = ben::or_else(r, ben::String(""));
        ok = true;
      }
    } else {
      if (((((ext == ben::String("7z")) || (ext == ben::String("rar"))) || (ext == ben::String("iso"))) && (!process__which(ben::String("7z")).empty()))) {
        auto r = process__run_cmd(ben::String("7z"), ben::make_arr_or_tup(ben::String("l"), path));
        if ((!(!static_cast<bool>(r)))) {
          raw = ben::or_else(r, ben::String(""));
          ok = true;
        }
      } else {
        if ((!process__which(ben::String("tar")).empty())) {
          auto r = process__run_cmd(ben::String("tar"), ben::make_arr_or_tup(ben::String("-tvf"), path));
          if ((!(!static_cast<bool>(r)))) {
            raw = ben::or_else(r, ben::String(""));
            ok = true;
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(55);
  if ((!ok)) {
    return ArchiveResult{false, (ben::String("Failed to list archive: ") + ben::to_str(path)), {}};
  }
  BEN_TRACE_LINE(57);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& ln : __ben_iter) {
    auto t = ln.trim();
    if ((((t.empty() || ben::str_starts_with(t, ben::String("Archive:"))) || ben::str_starts_with(t, ben::String("Length"))) || ben::str_starts_with(t, ben::String("---")))) {
      continue;
    }
    auto parts = ben::str_split(t, ben::String(" "));
    ben::Array<ben::String> clean;
    { auto __ben_iter = parts;
    for (const auto& p : __ben_iter) {
      if ((!p.empty())) {
        clean.push_back(p);
      }
    } }
    if ((__ben_field_or_len(clean) >= static_cast<int64_t>(2LL))) {
      auto nm = clean[(__ben_field_or_len(clean) - static_cast<int64_t>(1LL))];
      auto is_d = (ben::str_starts_with(t, ben::String("d")) || ben::str_ends_with(nm, ben::String("/")));
      int64_t sz = static_cast<int64_t>(0LL);
      if ((__ben_field_or_len(clean) >= static_cast<int64_t>(5LL))) {
        sz = string__parse_i64(ben::get_idx<4>(clean), static_cast<int64_t>(0LL));
      }
      out.push_back(ArchiveEntry{nm, sz, is_d, core_fs__grove_kind_label(nm, is_d)});
    }
  } }
  BEN_TRACE_LINE(73);
  return ArchiveResult{true, (ben::String("Listed ") + ben::to_str(__ben_field_or_len(out)) + ben::String(" item(s) in ") + ben::to_str(core_fs__grove_basename(path))), out};
}

ArchiveResult core_archives__grove_archive_extract(const ben::String& archive_path, const ben::String& dest_dir) {
  BEN_TRACE_FN("core_archives__grove_archive_extract", "src/core_archives.ben", 75);
  BEN_TRACE_LINE(76);
  if ((!fs__path_exists(archive_path))) {
    return ArchiveResult{false, (ben::String("Archive not found: ") + ben::to_str(archive_path)), {}};
  }
  BEN_TRACE_LINE(78);
  (void)(fs__mkdir_p(dest_dir));
  BEN_TRACE_LINE(79);
  auto ext = core_fs__grove_ext(core_fs__grove_basename(archive_path));
  BEN_TRACE_LINE(80);
  if ((!process__which(ben::String("bsdtar")).empty())) {
    auto r = process__run_cmd(ben::String("bsdtar"), ben::make_arr_or_tup(ben::String("-xf"), archive_path, ben::String("-C"), dest_dir));
    if ((!(!static_cast<bool>(r)))) {
      return ArchiveResult{true, (ben::String("Extracted ") + ben::to_str(core_fs__grove_basename(archive_path)) + ben::String(" to ") + ben::to_str(dest_dir)), {}};
    }
  }
  BEN_TRACE_LINE(84);
  if (((ext == ben::String("zip")) && (!process__which(ben::String("unzip")).empty()))) {
    auto r = process__run_cmd(ben::String("unzip"), ben::make_arr_or_tup(ben::String("-o"), archive_path, ben::String("-d"), dest_dir));
    if ((!(!static_cast<bool>(r)))) {
      return ArchiveResult{true, (ben::String("Extracted ") + ben::to_str(core_fs__grove_basename(archive_path)) + ben::String(" to ") + ben::to_str(dest_dir)), {}};
    }
  }
  BEN_TRACE_LINE(88);
  if ((!process__which(ben::String("tar")).empty())) {
    auto r = process__run_cmd(ben::String("tar"), ben::make_arr_or_tup(ben::String("-xf"), archive_path, ben::String("-C"), dest_dir));
    if ((!(!static_cast<bool>(r)))) {
      return ArchiveResult{true, (ben::String("Extracted ") + ben::to_str(core_fs__grove_basename(archive_path)) + ben::String(" to ") + ben::to_str(dest_dir)), {}};
    }
  }
  BEN_TRACE_LINE(92);
  return ArchiveResult{false, (ben::String("Failed to extract ") + ben::to_str(archive_path)), {}};
}

ArchiveResult core_archives__grove_archive_compress(const ben::Array<ben::String>& srcs, const ben::String& out_archive) {
  BEN_TRACE_FN("core_archives__grove_archive_compress", "src/core_archives.ben", 94);
  BEN_TRACE_LINE(95);
  if (srcs.empty()) {
    return ArchiveResult{false, ben::String("No source paths specified"), {}};
  }
  BEN_TRACE_LINE(97);
  auto ext = core_fs__grove_ext(core_fs__grove_basename(out_archive));
  BEN_TRACE_LINE(98);
  if (((ext == ben::String("zip")) && (!process__which(ben::String("zip")).empty()))) {
    ben::Array<ben::String> args = ben::make_arr_or_tup(ben::String("-rq"), out_archive);
    { auto __ben_iter = srcs;
    for (const auto& s : __ben_iter) {
      args.push_back(s);
    } }
    auto r = process__run_cmd(ben::String("zip"), args);
    if ((!(!static_cast<bool>(r)))) {
      return ArchiveResult{true, (ben::String("Created archive ") + ben::to_str(out_archive)), {}};
    }
  }
  BEN_TRACE_LINE(105);
  if ((!process__which(ben::String("tar")).empty())) {
    ben::Array<ben::String> args = ben::make_arr_or_tup(ben::String("-czf"), out_archive);
    if ((ext == ben::String("tar"))) {
      args = ben::make_arr_or_tup(ben::String("-cf"), out_archive);
    } else {
      if (((ext == ben::String("xz")) || (ext == ben::String("txz")))) {
        args = ben::make_arr_or_tup(ben::String("-cJf"), out_archive);
      }
    }
    { auto __ben_iter = srcs;
    for (const auto& s : __ben_iter) {
      auto parent = core_fs__grove_parent_dir(s);
      auto nm = core_fs__grove_basename(s);
      if ((!parent.empty())) {
        args.push_back(ben::String("-C"));
        args.push_back(parent);
      }
      args.push_back(nm);
    } }
    auto r = process__run_cmd(ben::String("tar"), args);
    if ((!(!static_cast<bool>(r)))) {
      return ArchiveResult{true, (ben::String("Created archive ") + ben::to_str(out_archive)), {}};
    }
  }
  BEN_TRACE_LINE(121);
  if ((!process__which(ben::String("bsdtar")).empty())) {
    ben::Array<ben::String> args = ben::make_arr_or_tup(ben::String("-acf"), out_archive);
    { auto __ben_iter = srcs;
    for (const auto& s : __ben_iter) {
      args.push_back(s);
    } }
    auto r = process__run_cmd(ben::String("bsdtar"), args);
    if ((!(!static_cast<bool>(r)))) {
      return ArchiveResult{true, (ben::String("Created archive ") + ben::to_str(out_archive)), {}};
    }
  }
  BEN_TRACE_LINE(128);
  return ArchiveResult{false, (ben::String("Failed to create archive ") + ben::to_str(out_archive)), {}};
}

ArchiveResult core_archives__grove_archive_test(const ben::String& archive_path) {
  BEN_TRACE_FN("core_archives__grove_archive_test", "src/core_archives.ben", 130);
  BEN_TRACE_LINE(131);
  if ((!fs__path_exists(archive_path))) {
    return ArchiveResult{false, (ben::String("Archive not found: ") + ben::to_str(archive_path)), {}};
  }
  BEN_TRACE_LINE(133);
  auto res = core_archives__grove_archive_list(archive_path);
  BEN_TRACE_LINE(134);
  if (res.ok) {
    return ArchiveResult{true, (ben::String("Archive OK: ") + ben::to_str(core_fs__grove_basename(archive_path)) + ben::String(" (") + ben::to_str(__ben_field_or_len(res.entries)) + ben::String(" entries verified)")), res.entries};
  }
  BEN_TRACE_LINE(136);
  return ArchiveResult{false, (ben::String("Archive test failed: ") + ben::to_str(archive_path)), {}};
}

ben::Array<ben::String> core_archives__grove_optical_drives() {
  BEN_TRACE_FN("core_archives__grove_optical_drives", "src/core_archives.ben", 138);
  BEN_TRACE_LINE(139);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(140);
  if (fs__path_exists(ben::String("/sys/class/block"))) {
    { auto __ben_iter = fs__list_dir(ben::String("/sys/class/block"));
    for (const auto& nm : __ben_iter) {
      if (ben::str_starts_with(nm, ben::String("sr"))) {
        out.push_back((ben::String("/dev/") + ben::to_str(nm)));
      }
    } }
  }
  BEN_TRACE_LINE(144);
  return out;
}

ben::String core_archives__grove_burn_iso(const ben::Array<ben::String>& srcs, const ben::String& out_iso, const ben::String& vol_label) {
  BEN_TRACE_FN("core_archives__grove_burn_iso", "src/core_archives.ben", 146);
  BEN_TRACE_LINE(147);
  if (srcs.empty()) {
    return ben::String("No files selected to burn");
  }
  BEN_TRACE_LINE(149);
  auto tool = process__which(ben::String("xorriso"));
  BEN_TRACE_LINE(150);
  if (tool.empty()) {
    tool = process__which(ben::String("genisoimage"));
  }
  BEN_TRACE_LINE(152);
  if (tool.empty()) {
    tool = process__which(ben::String("mkisofs"));
  }
  BEN_TRACE_LINE(154);
  if (tool.empty()) {
    return ben::String("No ISO creation tool (xorriso/genisoimage) found on PATH");
  }
  BEN_TRACE_LINE(156);
  ben::Array<ben::String> args;
  BEN_TRACE_LINE(157);
  if (ben::str_ends_with(tool, ben::String("xorriso"))) {
    args = ben::make_arr_or_tup(ben::String("-as"), ben::String("mkisofs"), ben::String("-V"), vol_label, ben::String("-o"), out_iso);
  } else {
    args = ben::make_arr_or_tup(ben::String("-V"), vol_label, ben::String("-o"), out_iso);
  }
  BEN_TRACE_LINE(161);
  { auto __ben_iter = srcs;
  for (const auto& s : __ben_iter) {
    args.push_back(s);
  } }
  BEN_TRACE_LINE(163);
  auto r = process__run_cmd(tool, args);
  BEN_TRACE_LINE(164);
  if ((!static_cast<bool>(r))) {
    return (ben::String("ISO creation failed: ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
  }
  BEN_TRACE_LINE(166);
  return (ben::String("Created disc image ") + ben::to_str(out_iso));
}

