#include "ben_common.hpp"

ben::String core_disks___unquote_kv(const ben::String& tok, const ben::String& key) {
  BEN_TRACE_FN("core_disks___unquote_kv", "src/core_disks.ben", 33);
  BEN_TRACE_LINE(34);
  auto pfx = (ben::to_str(key) + ben::String("=\""));
  BEN_TRACE_LINE(35);
  if ((!ben::str_starts_with(tok, pfx))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(37);
  auto v = ben::ben_slice(tok, __ben_field_or_len(pfx), static_cast<int64_t>(tok.size()));
  BEN_TRACE_LINE(38);
  if (ben::str_ends_with(v, ben::String("\""))) {
    v = ben::ben_slice(v, static_cast<int64_t>(0LL), (__ben_field_or_len(v) - static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(40);
  return v;
}

ben::String core_disks___parse_lsblk_field(const ben::String& line, const ben::String& key) {
  BEN_TRACE_FN("core_disks___parse_lsblk_field", "src/core_disks.ben", 42);
  BEN_TRACE_LINE(43);
  auto needle = (ben::to_str(key) + ben::String("=\""));
  BEN_TRACE_LINE(44);
  if ((!ben::contains_any(line, needle))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(46);
  auto parts = ben::str_split(line, needle);
  BEN_TRACE_LINE(47);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(2LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(49);
  auto sub = ben::str_split(ben::get_idx<1>(parts), ben::String("\""));
  BEN_TRACE_LINE(50);
  if ((__ben_field_or_len(sub) >= static_cast<int64_t>(1LL))) {
    return ben::get_idx<0>(sub);
  }
  BEN_TRACE_LINE(52);
  return ben::String("");
}

ben::Array<DiskInfo> core_disks__grove_list_disks() {
  BEN_TRACE_FN("core_disks__grove_list_disks", "src/core_disks.ben", 54);
  BEN_TRACE_LINE(55);
  ben::Array<DiskInfo> disks;
  BEN_TRACE_LINE(56);
  if (process__which(ben::String("lsblk")).empty()) {
    return disks;
  }
  BEN_TRACE_LINE(58);
  auto r = process__run_cmd(ben::String("lsblk"), ben::make_arr_or_tup(ben::String("-P"), ben::String("-b"), ben::String("-o"), ben::String("NAME,KNAME,TYPE,SIZE,FSTYPE,LABEL,MOUNTPOINT,MODEL,PTTYPE")));
  BEN_TRACE_LINE(59);
  if ((!static_cast<bool>(r))) {
    return disks;
  }
  BEN_TRACE_LINE(61);
  { auto __ben_iter = ben::RsValue::field_or_lines(ben::or_else(r, ben::String("")));
  for (const auto& ln : __ben_iter) {
    auto t = ln.trim();
    if (t.empty()) {
      continue;
    }
    auto typ = core_disks___parse_lsblk_field(t, ben::String("TYPE"));
    auto nm = core_disks___parse_lsblk_field(t, ben::String("NAME"));
    auto kname = core_disks___parse_lsblk_field(t, ben::String("KNAME"));
    auto sz = string__parse_i64(core_disks___parse_lsblk_field(t, ben::String("SIZE")), static_cast<int64_t>(0LL));
    auto fst = core_disks___parse_lsblk_field(t, ben::String("FSTYPE"));
    auto lbl = core_disks___parse_lsblk_field(t, ben::String("LABEL"));
    auto mp = core_disks___parse_lsblk_field(t, ben::String("MOUNTPOINT"));
    auto mdl = core_disks___parse_lsblk_field(t, ben::String("MODEL")).trim();
    auto ptt = core_disks___parse_lsblk_field(t, ben::String("PTTYPE"));
    if (((typ == ben::String("disk")) && (sz > static_cast<int64_t>(0LL)))) {
      auto show_mdl = mdl;
      if (show_mdl.empty()) {
        show_mdl = nm;
      }
      auto show_pt = ptt;
      if (show_pt.empty()) {
        show_pt = ben::String("gpt");
      }
      disks.push_back(DiskInfo{(ben::String("/dev/") + ben::to_str(kname)), show_mdl, sz, core_fs__grove_format_size(sz), show_pt, {}});
    } else {
      if (((typ == ben::String("part")) && (__ben_field_or_len(disks) > static_cast<int64_t>(0LL)))) {
        auto di = (__ben_field_or_len(disks) - static_cast<int64_t>(1LL));
        auto d = disks[di];
        int64_t pct = static_cast<int64_t>(10LL);
        if ((d.size_bytes > static_cast<int64_t>(0LL))) {
          pct = ((sz * static_cast<int64_t>(100LL)) / d.size_bytes);
        }
        if ((pct < static_cast<int64_t>(2LL))) {
          pct = static_cast<int64_t>(2LL);
        }
        auto pts = d.parts;
        pts.push_back(DiskPart{nm, (ben::String("/dev/") + ben::to_str(kname)), fst, lbl, mp, sz, core_fs__grove_format_size(sz), pct});
        d.parts = pts;
        disks.set(di, d);
      }
    }
  } }
  BEN_TRACE_LINE(110);
  return disks;
}

ben::Array<DuItem> core_disks__grove_disk_usage(const ben::String& path) {
  BEN_TRACE_FN("core_disks__grove_disk_usage", "src/core_disks.ben", 112);
  BEN_TRACE_LINE(113);
  ben::Array<DuItem> out;
  BEN_TRACE_LINE(114);
  if (((!fs__path_exists(path)) || (!core_fs__grove_is_dir(path)))) {
    return out;
  }
  BEN_TRACE_LINE(116);
  auto r = process__run_sh((ben::String("du -B1 -d 1 '") + ben::to_str(string__replace_all(path, ben::make_arr_or_tup(ben::String("'"), ben::String("'\\''")))) + ben::String("' 2>/dev/null | sort -rn | head -n 16")));
  BEN_TRACE_LINE(117);
  if ((!static_cast<bool>(r))) {
    return out;
  }
  BEN_TRACE_LINE(119);
  int64_t max_b = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(120);
  ben::Array<DuItem> raw_items;
  BEN_TRACE_LINE(121);
  { auto __ben_iter = ben::RsValue::field_or_lines(ben::or_else(r, ben::String("")));
  for (const auto& ln : __ben_iter) {
    auto t = ln.trim();
    if (t.empty()) {
      continue;
    }
    auto cols = ben::str_split(t, ben::String("\t"));
    if ((__ben_field_or_len(cols) >= static_cast<int64_t>(2LL))) {
      auto b = string__parse_i64(ben::get_idx<0>(cols).trim(), static_cast<int64_t>(0LL));
      auto p = ben::get_idx<1>(cols).trim();
      if ((p == path)) {
        if ((b > max_b)) {
          max_b = b;
        }
        continue;
      }
      if (((b > max_b) && raw_items.empty())) {
        max_b = b;
      }
      auto nm = core_fs__grove_basename(p);
      raw_items.push_back(DuItem{nm, p, b, core_fs__grove_format_size(b), static_cast<int64_t>(0LL), core_fs__grove_is_dir(p)});
    }
  } }
  BEN_TRACE_LINE(144);
  { auto __ben_iter = raw_items;
  for (const auto& it : __ben_iter) {
    auto pct = ((it.bytes * static_cast<int64_t>(100LL)) / max_b);
    if (((pct < static_cast<int64_t>(2LL)) && (it.bytes > static_cast<int64_t>(0LL)))) {
      pct = static_cast<int64_t>(2LL);
    }
    out.push_back(DuItem{it.name, it.path, it.bytes, it.size_str, pct, it.is_dir});
  } }
  BEN_TRACE_LINE(156);
  return out;
}

ben::String core_disks__grove_eject_path(const ben::String& mp) {
  BEN_TRACE_FN("core_disks__grove_eject_path", "src/core_disks.ben", 158);
  BEN_TRACE_LINE(159);
  auto ud = process__which(ben::String("udisksctl"));
  BEN_TRACE_LINE(160);
  if ((!ud.empty())) {
    auto r = process__run_cmd(ud, ben::make_arr_or_tup(ben::String("unmount"), ben::String("-p"), mp));
    if ((!(!static_cast<bool>(r)))) {
      return (ben::String("Ejected ") + ben::to_str(mp));
    }
  }
  BEN_TRACE_LINE(164);
  auto r2 = process__run_cmd(ben::String("umount"), [&]() { auto _v0 = mp; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(165);
  if ((!static_cast<bool>(r2))) {
    return (ben::String("Could not eject ") + ben::to_str(core_fs__grove_basename(mp)) + ben::String(": ") + ben::to_str(__ben_field_or_msg(ben::RsValue::field_or_error(r2))));
  }
  BEN_TRACE_LINE(167);
  return (ben::String("Ejected ") + ben::to_str(mp));
}

