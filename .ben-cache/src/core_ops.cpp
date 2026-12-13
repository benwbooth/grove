#include "ben_common.hpp"

ben::String core_ops__grove_mkdir(const ben::String& dir, const ben::String& name) {
  BEN_TRACE_FN("core_ops__grove_mkdir", "src/core_ops.ben", 31);
  BEN_TRACE_LINE(32);
  if (name.trim().empty()) {
    return ben::String("Empty folder name");
  }
  BEN_TRACE_LINE(34);
  auto target = (ben::to_str(dir) + ben::String("/") + ben::to_str(name.trim()));
  BEN_TRACE_LINE(35);
  if (fs__path_exists(target)) {
    return (ben::String("Already exists: ") + ben::to_str(name.trim()));
  }
  BEN_TRACE_LINE(37);
  auto r = fs__mkdir_p(target);
  BEN_TRACE_LINE(38);
  if ((!static_cast<bool>(r))) {
    return (ben::String("Failed to create folder: ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
  }
  BEN_TRACE_LINE(40);
  return ben::String("");
}

ben::String core_ops__grove_new_file(const ben::String& dir, const ben::String& name) {
  BEN_TRACE_FN("core_ops__grove_new_file", "src/core_ops.ben", 42);
  BEN_TRACE_LINE(43);
  if (name.trim().empty()) {
    return ben::String("Empty file name");
  }
  BEN_TRACE_LINE(45);
  auto target = (ben::to_str(dir) + ben::String("/") + ben::to_str(name.trim()));
  BEN_TRACE_LINE(46);
  if (fs__path_exists(target)) {
    return (ben::String("Already exists: ") + ben::to_str(name.trim()));
  }
  BEN_TRACE_LINE(48);
  auto r = fs__write_text(target, ben::String(""));
  BEN_TRACE_LINE(49);
  if ((!static_cast<bool>(r))) {
    return (ben::String("Failed to create file: ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
  }
  BEN_TRACE_LINE(51);
  return ben::String("");
}

ben::String core_ops__grove_rename_item(const ben::String& path, const ben::String& new_name) {
  BEN_TRACE_FN("core_ops__grove_rename_item", "src/core_ops.ben", 53);
  BEN_TRACE_LINE(54);
  if (new_name.trim().empty()) {
    return ben::String("Empty name");
  }
  BEN_TRACE_LINE(56);
  auto parent = core_fs__grove_parent_dir(path);
  BEN_TRACE_LINE(57);
  auto dst = (ben::to_str(parent) + ben::String("/") + ben::to_str(new_name.trim()));
  BEN_TRACE_LINE(58);
  if ((parent == ben::String("/"))) {
    dst = (ben::String("/") + ben::to_str(new_name.trim()));
  }
  BEN_TRACE_LINE(60);
  if (fs__path_exists(dst)) {
    return (ben::String("Destination already exists: ") + ben::to_str(new_name.trim()));
  }
  BEN_TRACE_LINE(62);
  auto r = fs__move_path(path, dst);
  BEN_TRACE_LINE(63);
  if ((!static_cast<bool>(r))) {
    return (ben::String("Rename failed: ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
  }
  BEN_TRACE_LINE(65);
  return ben::String("");
}

ben::String core_ops__grove_duplicate_item(const ben::String& path) {
  BEN_TRACE_FN("core_ops__grove_duplicate_item", "src/core_ops.ben", 67);
  BEN_TRACE_LINE(68);
  auto parent = core_fs__grove_parent_dir(path);
  BEN_TRACE_LINE(69);
  auto nm = core_fs__grove_basename(path);
  BEN_TRACE_LINE(70);
  auto dst = (ben::to_str(parent) + ben::String("/") + ben::to_str(nm) + ben::String(" copy"));
  BEN_TRACE_LINE(71);
  if ((parent == ben::String("/"))) {
    dst = (ben::String("/") + ben::to_str(nm) + ben::String(" copy"));
  }
  BEN_TRACE_LINE(73);
  int64_t idx = static_cast<int64_t>(2LL);
  BEN_TRACE_LINE(74);
  while (fs__path_exists(dst)) {
    dst = (ben::to_str(parent) + ben::String("/") + ben::to_str(nm) + ben::String(" copy ") + ben::to_str(idx));
    idx += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(77);
  if (core_fs__grove_is_dir(path)) {
    auto r = fs__copy_tree(path, dst);
    if ((!static_cast<bool>(r))) {
      return (ben::String("Duplicate failed: ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
    }
  } else {
    auto r = fs__copy_file(path, dst);
    if ((!static_cast<bool>(r))) {
      return (ben::String("Duplicate failed: ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
    }
  }
  BEN_TRACE_LINE(85);
  return ben::String("");
}

ben::String core_ops__grove_copy_items(const ben::Array<ben::String>& srcs, const ben::String& dest_dir) {
  BEN_TRACE_FN("core_ops__grove_copy_items", "src/core_ops.ben", 87);
  BEN_TRACE_LINE(88);
  { auto __ben_iter = srcs;
  for (const auto& s : __ben_iter) {
    auto nm = core_fs__grove_basename(s);
    auto dst = (ben::to_str(dest_dir) + ben::String("/") + ben::to_str(nm));
    if (core_fs__grove_is_dir(s)) {
      auto r = fs__copy_tree(s, dst);
      if ((!static_cast<bool>(r))) {
        return (ben::String("Copy failed for ") + ben::to_str(nm) + ben::String(": ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
      }
    } else {
      auto r = fs__copy_file(s, dst);
      if ((!static_cast<bool>(r))) {
        return (ben::String("Copy failed for ") + ben::to_str(nm) + ben::String(": ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
      }
    }
  } }
  BEN_TRACE_LINE(99);
  return ben::String("");
}

ben::String core_ops__grove_move_items(const ben::Array<ben::String>& srcs, const ben::String& dest_dir) {
  BEN_TRACE_FN("core_ops__grove_move_items", "src/core_ops.ben", 101);
  BEN_TRACE_LINE(102);
  { auto __ben_iter = srcs;
  for (const auto& s : __ben_iter) {
    auto nm = core_fs__grove_basename(s);
    auto dst = (ben::to_str(dest_dir) + ben::String("/") + ben::to_str(nm));
    auto r = fs__move_path(s, dst);
    if ((!static_cast<bool>(r))) {
      return (ben::String("Move failed for ") + ben::to_str(nm) + ben::String(": ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
    }
  } }
  BEN_TRACE_LINE(108);
  return ben::String("");
}

ben::String core_ops__grove_link_items(const ben::Array<ben::String>& srcs, const ben::String& dest_dir) {
  BEN_TRACE_FN("core_ops__grove_link_items", "src/core_ops.ben", 110);
  BEN_TRACE_LINE(111);
  { auto __ben_iter = srcs;
  for (const auto& s : __ben_iter) {
    auto nm = core_fs__grove_basename(s);
    auto dst = (ben::to_str(dest_dir) + ben::String("/") + ben::to_str(nm));
    auto r = fs__symlink(s, dst);
    if ((!static_cast<bool>(r))) {
      return (ben::String("Alias failed for ") + ben::to_str(nm) + ben::String(": ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
    }
  } }
  BEN_TRACE_LINE(117);
  return ben::String("");
}

ben::String core_ops__grove_trash_item(const ben::String& path) {
  BEN_TRACE_FN("core_ops__grove_trash_item", "src/core_ops.ben", 119);
  BEN_TRACE_LINE(120);
  auto tdir = core_fs__grove_trash_dir();
  BEN_TRACE_LINE(121);
  auto files_dir = (ben::to_str(tdir) + ben::String("/files"));
  BEN_TRACE_LINE(122);
  auto info_dir = (ben::to_str(tdir) + ben::String("/info"));
  BEN_TRACE_LINE(123);
  (void)(fs__mkdir_p(files_dir));
  BEN_TRACE_LINE(124);
  (void)(fs__mkdir_p(info_dir));
  BEN_TRACE_LINE(125);
  auto base = core_fs__grove_basename(path);
  BEN_TRACE_LINE(126);
  auto tname = base;
  BEN_TRACE_LINE(127);
  int64_t n = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(128);
  while (fs__path_exists((ben::to_str(files_dir) + ben::String("/") + ben::to_str(tname)))) {
    tname = (ben::to_str(base) + ben::String(".") + ben::to_str(n));
    n += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(131);
  auto info_txt = (ben::String("[Trash Info]\nPath=") + ben::to_str(path) + ben::String("\nDeletionDate=2026-12-12T12:00:00\n"));
  BEN_TRACE_LINE(132);
  (void)(fs__write_text((ben::to_str(info_dir) + ben::String("/") + ben::to_str(tname) + ben::String(".trashinfo")), info_txt));
  BEN_TRACE_LINE(133);
  auto r = fs__move_path(path, (ben::to_str(files_dir) + ben::String("/") + ben::to_str(tname)));
  BEN_TRACE_LINE(134);
  if ((!static_cast<bool>(r))) {
    return (ben::String("Trash failed: ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
  }
  BEN_TRACE_LINE(136);
  return ben::String("");
}

ben::String core_ops__grove_restore_trash_item(const ben::String& name) {
  BEN_TRACE_FN("core_ops__grove_restore_trash_item", "src/core_ops.ben", 138);
  BEN_TRACE_LINE(139);
  auto tdir = core_fs__grove_trash_dir();
  BEN_TRACE_LINE(140);
  auto src = (ben::to_str(tdir) + ben::String("/files/") + ben::to_str(name));
  BEN_TRACE_LINE(141);
  auto info_p = (ben::to_str(tdir) + ben::String("/info/") + ben::to_str(name) + ben::String(".trashinfo"));
  BEN_TRACE_LINE(142);
  auto orig_p = ben::String("");
  BEN_TRACE_LINE(143);
  if (fs__path_exists(info_p)) {
    auto raw = ben::or_else(fs__read_text(info_p), ben::String(""));
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& ln : __ben_iter) {
      if (ben::str_starts_with(ln, ben::String("Path="))) {
        orig_p = core_fs__grove_path_from_uri((ben::String("file://") + ben::ben_slice(ln, static_cast<int64_t>(5LL), static_cast<int64_t>(ln.size()))));
        break;
      }
    } }
  }
  BEN_TRACE_LINE(149);
  if (orig_p.empty()) {
    auto home = ben::or_else(env__get_env(ben::String("HOME")), ben::String("/home/ben"));
    orig_p = (ben::to_str(home) + ben::String("/") + ben::to_str(name));
  }
  BEN_TRACE_LINE(152);
  auto parent = core_fs__grove_parent_dir(orig_p);
  BEN_TRACE_LINE(153);
  if ((!parent.empty())) {
    (void)(fs__mkdir_p(parent));
  }
  BEN_TRACE_LINE(155);
  auto r = fs__move_path(src, orig_p);
  BEN_TRACE_LINE(156);
  if ((!static_cast<bool>(r))) {
    return (ben::String("Restore failed: ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r))));
  }
  BEN_TRACE_LINE(158);
  (void)(fs__remove_file(info_p));
  BEN_TRACE_LINE(159);
  return ben::String("");
}

ben::String core_ops__grove_empty_trash() {
  BEN_TRACE_FN("core_ops__grove_empty_trash", "src/core_ops.ben", 161);
  BEN_TRACE_LINE(162);
  auto tdir = core_fs__grove_trash_dir();
  BEN_TRACE_LINE(163);
  auto files_dir = (ben::to_str(tdir) + ben::String("/files"));
  BEN_TRACE_LINE(164);
  auto info_dir = (ben::to_str(tdir) + ben::String("/info"));
  BEN_TRACE_LINE(165);
  if (fs__path_exists(files_dir)) {
    { auto __ben_iter = fs__list_dir(files_dir);
    for (const auto& nm : __ben_iter) {
      if (((nm.empty() || (nm == ben::String("."))) || (nm == ben::String("..")))) {
        continue;
      }
      auto fp = (ben::to_str(files_dir) + ben::String("/") + ben::to_str(nm));
      if (core_fs__grove_is_dir(fp)) {
        (void)(fs__remove_tree(fp));
      } else {
        (void)(fs__remove_file(fp));
      }
    } }
  }
  BEN_TRACE_LINE(174);
  if (fs__path_exists(info_dir)) {
    { auto __ben_iter = fs__list_dir(info_dir);
    for (const auto& nm : __ben_iter) {
      if ((((!nm.empty()) && (nm != ben::String("."))) && (nm != ben::String("..")))) {
        (void)(fs__remove_file((ben::to_str(info_dir) + ben::String("/") + ben::to_str(nm))));
      }
    } }
  }
  BEN_TRACE_LINE(178);
  return ben::String("");
}

ben::Array<BatchRenamePreview> core_ops__grove_batch_rename_preview(const ben::Array<ben::String>& paths, const ben::String& find_txt, const ben::String& rep_txt, const ben::String& prefix, const ben::String& suffix, const ben::String& case_mode) {
  BEN_TRACE_FN("core_ops__grove_batch_rename_preview", "src/core_ops.ben", 180);
  BEN_TRACE_LINE(181);
  ben::Array<BatchRenamePreview> out;
  BEN_TRACE_LINE(182);
  int64_t idx = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(183);
  { auto __ben_iter = paths;
  for (const auto& p : __ben_iter) {
    auto old_nm = core_fs__grove_basename(p);
    auto new_nm = old_nm;
    if ((!find_txt.empty())) {
      new_nm = string__replace_all(new_nm, ben::make_arr_or_tup(find_txt, rep_txt));
    }
    if ((!prefix.empty())) {
      new_nm = (prefix + new_nm);
    }
    if ((!suffix.empty())) {
      new_nm = (new_nm + suffix);
    }
    if ((case_mode == ben::String("lower"))) {
      new_nm = string__to_ascii_lower(new_nm);
    } else {
      if ((case_mode == ben::String("upper"))) {
        new_nm = core_fs__grove_to_upper(new_nm);
      } else {
        if ((case_mode == ben::String("number"))) {
          new_nm = (ben::to_str(idx) + ben::String("_") + ben::to_str(new_nm));
        }
      }
    }
    out.push_back(BatchRenamePreview{old_nm, new_nm, p});
    idx += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(200);
  return out;
}

ben::String core_ops__grove_batch_rename_apply(const ben::Array<BatchRenamePreview>& previews) {
  BEN_TRACE_FN("core_ops__grove_batch_rename_apply", "src/core_ops.ben", 202);
  BEN_TRACE_LINE(203);
  { auto __ben_iter = previews;
  for (const auto& pr : __ben_iter) {
    if (((pr.new_name != pr.old_name) && (!pr.new_name.empty()))) {
      auto err = core_ops__grove_rename_item(pr.full_path, pr.new_name);
      if ((!err.empty())) {
        return err;
      }
    }
  } }
  BEN_TRACE_LINE(208);
  return ben::String("");
}

ben::String core_ops__grove_checksum(const ben::String& path, const ben::String& algo) {
  BEN_TRACE_FN("core_ops__grove_checksum", "src/core_ops.ben", 210);
  BEN_TRACE_LINE(211);
  if (((!fs__path_exists(path)) || core_fs__grove_is_dir(path))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(213);
  auto cmd = ben::String("sha256sum");
  BEN_TRACE_LINE(214);
  if ((algo == ben::String("md5"))) {
    cmd = ben::String("md5sum");
  } else {
    if ((algo == ben::String("sha1"))) {
      cmd = ben::String("sha1sum");
    } else {
      if ((algo == ben::String("sha512"))) {
        cmd = ben::String("sha512sum");
      }
    }
  }
  BEN_TRACE_LINE(220);
  if (process__which(cmd).empty()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(222);
  auto r = process__run_cmd(cmd, [&]() { auto _v0 = path; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(223);
  if ((!static_cast<bool>(r))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(225);
  auto parts = ben::str_split(ben::or_else(r, ben::String("")).trim(), ben::String(" "));
  BEN_TRACE_LINE(226);
  if ((__ben_field_or_len(parts) >= static_cast<int64_t>(1LL))) {
    return ben::get_idx<0>(parts);
  }
  BEN_TRACE_LINE(228);
  return ben::String("");
}

ben::Array<DesktopApp> core_ops__grove_apps_for_file(const ben::String& path) {
  BEN_TRACE_FN("core_ops__grove_apps_for_file", "src/core_ops.ben", 230);
  BEN_TRACE_LINE(231);
  ben::Array<DesktopApp> out;
  BEN_TRACE_LINE(232);
  auto home = ben::or_else(env__get_env(ben::String("HOME")), ben::String("/home/ben"));
  BEN_TRACE_LINE(233);
  auto dirs = ben::make_arr_or_tup((ben::to_str(home) + ben::String("/.local/share/applications")), ben::String("/run/current-system/sw/share/applications"), ben::String("/usr/share/applications"));
  BEN_TRACE_LINE(234);
  ben::Array<ben::String> seen;
  BEN_TRACE_LINE(235);
  { auto __ben_iter = dirs;
  for (const auto& d : __ben_iter) {
    if ((!fs__path_exists(d))) {
      continue;
    }
    { auto __ben_iter = fs__list_dir(d);
    for (const auto& fnm : __ben_iter) {
      if ((!ben::str_ends_with(fnm, ben::String(".desktop")))) {
        continue;
      }
      auto fp = (ben::to_str(d) + ben::String("/") + ben::to_str(fnm));
      auto raw = ben::or_else(fs__read_text(fp), ben::String(""));
      if ((raw.empty() || ben::contains_any(raw, ben::String("NoDisplay=true")))) {
        continue;
      }
      auto nm = ben::String("");
      auto ex = ben::String("");
      auto ic = ben::String("application-x-executable");
      { auto __ben_iter = ben::RsValue::field_or_lines(raw);
      for (const auto& ln : __ben_iter) {
        if ((nm.empty() && ben::str_starts_with(ln, ben::String("Name=")))) {
          nm = ben::ben_slice(ln, static_cast<int64_t>(5LL), static_cast<int64_t>(ln.size())).trim();
        } else {
          if ((ex.empty() && ben::str_starts_with(ln, ben::String("Exec=")))) {
            ex = ben::ben_slice(ln, static_cast<int64_t>(5LL), static_cast<int64_t>(ln.size())).trim();
          } else {
            if (ben::str_starts_with(ln, ben::String("Icon="))) {
              ic = ben::ben_slice(ln, static_cast<int64_t>(5LL), static_cast<int64_t>(ln.size())).trim();
            }
          }
        }
      } }
      if ((((!nm.empty()) && (!ex.empty())) && (!ben::contains_any(seen, nm)))) {
        seen.push_back(nm);
        out.push_back(DesktopApp{nm, ex, ic, fp});
        if ((__ben_field_or_len(out) >= static_cast<int64_t>(16LL))) {
          return out;
        }
      }
    } }
  } }
  BEN_TRACE_LINE(260);
  return out;
}

ben::String core_ops__grove_diff_files(const ben::String& path_a, const ben::String& path_b) {
  BEN_TRACE_FN("core_ops__grove_diff_files", "src/core_ops.ben", 262);
  BEN_TRACE_LINE(263);
  if (((!fs__path_exists(path_a)) || (!fs__path_exists(path_b)))) {
    return ben::String("Select two files to compare.");
  }
  BEN_TRACE_LINE(265);
  auto r = process__run_sh((ben::String("diff -u '") + ben::to_str(string__replace_all(path_a, ben::make_arr_or_tup(ben::String("'"), ben::String("'\\''")))) + ben::String("' '") + ben::to_str(string__replace_all(path_b, ben::make_arr_or_tup(ben::String("'"), ben::String("'\\''")))) + ben::String("' 2>&1 || true")));
  BEN_TRACE_LINE(266);
  if ((!static_cast<bool>(r))) {
    return ben::String("diff unavailable");
  }
  BEN_TRACE_LINE(268);
  auto out_diff = ben::or_else(r, ben::String("")).trim();
  BEN_TRACE_LINE(269);
  if (out_diff.empty()) {
    return ben::String("Files are identical.");
  }
  BEN_TRACE_LINE(271);
  return out_diff;
}

GitStatusInfo core_ops__grove_git_info(const ben::String& dir) {
  BEN_TRACE_FN("core_ops__grove_git_info", "src/core_ops.ben", 273);
  BEN_TRACE_LINE(274);
  if ((process__which(ben::String("git")).empty() || (!fs__path_exists(dir)))) {
    return GitStatusInfo{false, ben::String(""), static_cast<int64_t>(0LL), {}};
  }
  BEN_TRACE_LINE(276);
  auto rb = process__run_cmd(ben::String("git"), ben::make_arr_or_tup(ben::String("-C"), dir, ben::String("rev-parse"), ben::String("--abbrev-ref"), ben::String("HEAD")));
  BEN_TRACE_LINE(277);
  if ((!static_cast<bool>(rb))) {
    return GitStatusInfo{false, ben::String(""), static_cast<int64_t>(0LL), {}};
  }
  BEN_TRACE_LINE(279);
  auto branch = ben::or_else(rb, ben::String("")).trim();
  BEN_TRACE_LINE(280);
  auto rs = process__run_cmd(ben::String("git"), ben::make_arr_or_tup(ben::String("-C"), dir, ben::String("status"), ben::String("--porcelain")));
  BEN_TRACE_LINE(281);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(282);
  if ((!(!static_cast<bool>(rs)))) {
    { auto __ben_iter = ben::RsValue::field_or_lines(ben::or_else(rs, ben::String("")));
    for (const auto& ln : __ben_iter) {
      if ((!ln.trim().empty())) {
        lines.push_back(ln);
      }
    } }
  }
  BEN_TRACE_LINE(286);
  return GitStatusInfo{true, ben::move(branch), __ben_field_or_len(lines), lines};
}

ben::String core_ops__grove_git_action(const ben::String& dir, const ben::String& op, const ben::String& msg) {
  BEN_TRACE_FN("core_ops__grove_git_action", "src/core_ops.ben", 288);
  BEN_TRACE_LINE(289);
  if (process__which(ben::String("git")).empty()) {
    return ben::String("git not found");
  }
  BEN_TRACE_LINE(291);
  if ((op == ben::String("add"))) {
    auto r = process__run_cmd(ben::String("git"), ben::make_arr_or_tup(ben::String("-C"), dir, ben::String("add"), ben::String("-A")));
    if ((!static_cast<bool>(r))) {
      return __ben_field_or_msg(ben::RsValue::field_or_error(r));
    }
    return ben::String("Staged all changes");
  }
  BEN_TRACE_LINE(296);
  if ((op == ben::String("commit"))) {
    auto cm = msg.trim();
    if (cm.empty()) {
      cm = ben::String("Update from Grove");
    }
    auto r = process__run_cmd(ben::String("git"), ben::make_arr_or_tup(ben::String("-C"), dir, ben::String("commit"), ben::String("-m"), cm));
    if ((!static_cast<bool>(r))) {
      return __ben_field_or_msg(ben::RsValue::field_or_error(r));
    }
    return (ben::String("Committed: ") + ben::to_str(cm));
  }
  BEN_TRACE_LINE(304);
  if ((op == ben::String("pull"))) {
    auto r = process__run_cmd(ben::String("git"), ben::make_arr_or_tup(ben::String("-C"), dir, ben::String("pull")));
    if ((!static_cast<bool>(r))) {
      return __ben_field_or_msg(ben::RsValue::field_or_error(r));
    }
    return ben::String("Pulled latest changes");
  }
  BEN_TRACE_LINE(309);
  if ((op == ben::String("push"))) {
    auto r = process__run_cmd(ben::String("git"), ben::make_arr_or_tup(ben::String("-C"), dir, ben::String("push")));
    if ((!static_cast<bool>(r))) {
      return __ben_field_or_msg(ben::RsValue::field_or_error(r));
    }
    return ben::String("Pushed changes");
  }
  BEN_TRACE_LINE(314);
  return ben::String("");
}

ben::Array<ben::String> core_ops__grove_btrfs_subvols(const ben::String& dir) {
  BEN_TRACE_FN("core_ops__grove_btrfs_subvols", "src/core_ops.ben", 316);
  BEN_TRACE_LINE(317);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(318);
  if ((!process__which(ben::String("btrfs")).empty())) {
    auto r = process__run_cmd(ben::String("btrfs"), ben::make_arr_or_tup(ben::String("subvolume"), ben::String("list"), dir));
    if ((!(!static_cast<bool>(r)))) {
      { auto __ben_iter = ben::RsValue::field_or_lines(ben::or_else(r, ben::String("")));
      for (const auto& ln : __ben_iter) {
        if ((!ln.trim().empty())) {
          out.push_back(ln.trim());
        }
      } }
    }
  }
  BEN_TRACE_LINE(324);
  if (out.empty()) {
    auto r2 = process__run_cmd(ben::String("findmnt"), ben::make_arr_or_tup(ben::String("-T"), dir, ben::String("-o"), ben::String("SOURCE,FSTYPE,TARGET,OPTIONS"), ben::String("-n")));
    auto r2_txt = ben::or_else(r2, ben::String("")).trim();
    if (((!(!static_cast<bool>(r2))) && (!r2_txt.empty()))) {
      out.push_back(ben::move(r2_txt));
    }
  }
  BEN_TRACE_LINE(329);
  return out;
}

int64_t core_ops__grove_root_helper_run(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("core_ops__grove_root_helper_run", "src/core_ops.ben", 331);
  BEN_TRACE_LINE(332);
  if ((__ben_field_or_len(args) < static_cast<int64_t>(2LL))) {
    ben::print(ben::String("grove --root-helper <chmod|mkdir|rm> ..."));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(335);
  auto op = ben::get_idx<0>(args);
  BEN_TRACE_LINE(336);
  if ((op == ben::String("mkdir"))) {
    auto r = fs__mkdir_p(ben::get_idx<1>(args));
    if ((!static_cast<bool>(r))) {
      ben::print(__ben_field_or_msg(ben::RsValue::field_or_error(r)));
      return static_cast<int64_t>(1LL);
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(342);
  if (((op == ben::String("chmod")) && (__ben_field_or_len(args) >= static_cast<int64_t>(3LL)))) {
    auto mode = string__parse_i64(ben::get_idx<1>(args), static_cast<int64_t>(644LL));
    auto r = fs__chmod(ben::get_idx<2>(args), mode);
    if ((!static_cast<bool>(r))) {
      ben::print(__ben_field_or_msg(ben::RsValue::field_or_error(r)));
      return static_cast<int64_t>(1LL);
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(349);
  return static_cast<int64_t>(0LL);
}

