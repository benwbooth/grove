#include "ben_common.hpp"

ben::String core_settings__grove_config_dir() {
  BEN_TRACE_FN("core_settings__grove_config_dir", "src/core_settings.ben", 27);
  BEN_TRACE_LINE(28);
  auto xdg = ben::or_else(env__get_env(ben::String("XDG_CONFIG_HOME")), ben::String(""));
  BEN_TRACE_LINE(29);
  if ((!xdg.empty())) {
    return (ben::to_str(xdg) + ben::String("/grove"));
  }
  BEN_TRACE_LINE(31);
  auto home = ben::or_else(env__get_env(ben::String("HOME")), ben::String("/home/ben"));
  BEN_TRACE_LINE(32);
  return (ben::to_str(home) + ben::String("/.config/grove"));
}

bool core_settings__grove_hearth_is_dark() {
  BEN_TRACE_FN("core_settings__grove_hearth_is_dark", "src/core_settings.ben", 34);
  BEN_TRACE_LINE(35);
  auto forced = ben::or_else(env__get_env(ben::String("GRAFT_THEME")), ben::String(""));
  BEN_TRACE_LINE(36);
  if ((forced == ben::String("light"))) {
    return false;
  }
  BEN_TRACE_LINE(38);
  if ((forced == ben::String("dark"))) {
    return true;
  }
  BEN_TRACE_LINE(40);
  auto gh = ben::or_else(env__get_env(ben::String("GROVE_HEARTH")), ben::String(""));
  BEN_TRACE_LINE(41);
  if (ben::contains_any(gh, ben::String("light"))) {
    return false;
  }
  BEN_TRACE_LINE(43);
  if (ben::contains_any(gh, ben::String("dark"))) {
    return true;
  }
  BEN_TRACE_LINE(45);
  auto xdg = ben::or_else(env__get_env(ben::String("XDG_CONFIG_HOME")), ben::String(""));
  BEN_TRACE_LINE(46);
  auto cfg_base = ben::move(xdg);
  BEN_TRACE_LINE(47);
  if (cfg_base.empty()) {
    auto home = ben::or_else(env__get_env(ben::String("HOME")), ben::String("/home/ben"));
    cfg_base = (ben::to_str(home) + ben::String("/.config"));
  }
  BEN_TRACE_LINE(50);
  auto hp = (ben::to_str(cfg_base) + ben::String("/hearth/settings.json"));
  BEN_TRACE_LINE(51);
  if (fs__path_exists(hp)) {
    auto raw = ben::or_else(fs__read_text(hp), ben::String(""));
    if (ben::contains_any(raw, ben::String("\"light\""))) {
      return false;
    }
  }
  BEN_TRACE_LINE(55);
  return true;
}

GroveSettings core_settings__grove_settings_default() {
  BEN_TRACE_FN("core_settings__grove_settings_default", "src/core_settings.ben", 57);
  BEN_TRACE_LINE(58);
  auto th = ben::String("dark");
  BEN_TRACE_LINE(59);
  if ((!core_settings__grove_hearth_is_dark())) {
    th = ben::String("light");
  }
  BEN_TRACE_LINE(61);
  return GroveSettings{ben::move(th), false, true, ben::String("columns"), ben::String("name"), static_cast<int64_t>(64LL), true, false, false, true};
}

bool core_settings___parse_bool_field(const ben::String& raw, const ben::String& key, bool fallback) {
  BEN_TRACE_FN("core_settings___parse_bool_field", "src/core_settings.ben", 74);
  BEN_TRACE_LINE(75);
  auto v = ben::or_else(json__field(raw, key), ben::String(""));
  BEN_TRACE_LINE(76);
  if ((v == ben::String("true"))) {
    return true;
  }
  BEN_TRACE_LINE(78);
  if ((v == ben::String("false"))) {
    return false;
  }
  BEN_TRACE_LINE(80);
  return fallback;
}

GroveSettings core_settings__grove_load_settings() {
  BEN_TRACE_FN("core_settings__grove_load_settings", "src/core_settings.ben", 82);
  BEN_TRACE_LINE(83);
  auto st = core_settings__grove_settings_default();
  BEN_TRACE_LINE(84);
  auto p = (ben::to_str(core_settings__grove_config_dir()) + ben::String("/settings.json"));
  BEN_TRACE_LINE(85);
  if ((!fs__path_exists(p))) {
    return st;
  }
  BEN_TRACE_LINE(87);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(88);
  if (raw.empty()) {
    return st;
  }
  BEN_TRACE_LINE(90);
  auto th = ben::or_else(json__field(raw, ben::String("theme")), ben::String(""));
  BEN_TRACE_LINE(91);
  if (((th == ben::String("light")) || (th == ben::String("dark")))) {
    st.theme = ben::move(th);
  }
  BEN_TRACE_LINE(93);
  st.show_hidden = core_settings___parse_bool_field(raw, ben::String("show_hidden"), st.show_hidden);
  BEN_TRACE_LINE(94);
  st.folders_first = core_settings___parse_bool_field(raw, ben::String("folders_first"), st.folders_first);
  BEN_TRACE_LINE(95);
  auto dv = ben::or_else(json__field(raw, ben::String("default_view")), ben::String(""));
  BEN_TRACE_LINE(96);
  if (((((dv == ben::String("icons")) || (dv == ben::String("list"))) || (dv == ben::String("columns"))) || (dv == ben::String("gallery")))) {
    st.default_view = ben::move(dv);
  }
  BEN_TRACE_LINE(98);
  auto sk = ben::or_else(json__field(raw, ben::String("sort_key")), ben::String(""));
  BEN_TRACE_LINE(99);
  if ((!sk.empty())) {
    st.sort_key = ben::move(sk);
  }
  BEN_TRACE_LINE(101);
  auto isz = ben::or_else(json__field(raw, ben::String("icon_size")), ben::String(""));
  BEN_TRACE_LINE(102);
  if ((!isz.empty())) {
    auto v = string__parse_i64(isz, static_cast<int64_t>(64LL));
    if (((v >= static_cast<int64_t>(16LL)) && (v <= static_cast<int64_t>(256LL)))) {
      st.icon_size = ben::move(v);
    }
  }
  BEN_TRACE_LINE(106);
  st.show_status_bar = core_settings___parse_bool_field(raw, ben::String("show_status_bar"), st.show_status_bar);
  BEN_TRACE_LINE(107);
  st.info_panel = core_settings___parse_bool_field(raw, ben::String("info_panel"), st.info_panel);
  BEN_TRACE_LINE(108);
  st.confirm_empty_trash = core_settings___parse_bool_field(raw, ben::String("confirm_empty_trash"), st.confirm_empty_trash);
  BEN_TRACE_LINE(109);
  return st;
}

bool core_settings__grove_save_settings(const GroveSettings& st) {
  BEN_TRACE_FN("core_settings__grove_save_settings", "src/core_settings.ben", 111);
  BEN_TRACE_LINE(112);
  auto dir = core_settings__grove_config_dir();
  BEN_TRACE_LINE(113);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(114);
  auto body = json__obj(ben::make_arr_or_tup(json__kv(ben::String("theme"), st.theme), json__kv_bool(ben::String("show_hidden"), st.show_hidden), json__kv_bool(ben::String("folders_first"), st.folders_first), json__kv(ben::String("default_view"), st.default_view), json__kv(ben::String("sort_key"), st.sort_key), json__kv_int(ben::String("icon_size"), st.icon_size), json__kv_bool(ben::String("show_status_bar"), st.show_status_bar), json__kv_bool(ben::String("info_panel"), st.info_panel), json__kv_bool(ben::String("confirm_empty_trash"), st.confirm_empty_trash)));
  BEN_TRACE_LINE(125);
  auto r = fs__write_text((ben::to_str(dir) + ben::String("/settings.json")), body);
  BEN_TRACE_LINE(126);
  return (!(!static_cast<bool>(r)));
}

ben::Array<SavedServer> core_settings__grove_load_servers() {
  BEN_TRACE_FN("core_settings__grove_load_servers", "src/core_settings.ben", 128);
  BEN_TRACE_LINE(129);
  ben::Array<SavedServer> out;
  BEN_TRACE_LINE(130);
  auto p = (ben::to_str(core_settings__grove_config_dir()) + ben::String("/servers.tsv"));
  BEN_TRACE_LINE(131);
  if ((!fs__path_exists(p))) {
    return out;
  }
  BEN_TRACE_LINE(133);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(134);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& ln : __ben_iter) {
    auto t = ln.trim();
    if ((t.empty() || ben::str_starts_with(t, ben::String("#")))) {
      continue;
    }
    auto parts = ben::str_split(t, ben::String("\t"));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
      auto usr = ben::String("");
      if ((__ben_field_or_len(parts) >= static_cast<int64_t>(4LL))) {
        usr = ben::get_idx<3>(parts);
      }
      out.push_back(SavedServer{ben::get_idx<0>(parts), ben::get_idx<1>(parts), ben::get_idx<2>(parts), usr, false, ben::String("")});
    }
  } }
  BEN_TRACE_LINE(144);
  return out;
}

bool core_settings__grove_save_server(const ben::String& name, const ben::String& kind, const ben::String& url, const ben::String& user) {
  BEN_TRACE_FN("core_settings__grove_save_server", "src/core_settings.ben", 146);
  BEN_TRACE_LINE(147);
  auto dir = core_settings__grove_config_dir();
  BEN_TRACE_LINE(148);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(149);
  auto p = (ben::to_str(dir) + ben::String("/servers.tsv"));
  BEN_TRACE_LINE(150);
  auto existing = ben::String("");
  BEN_TRACE_LINE(151);
  if (fs__path_exists(p)) {
    existing = ben::or_else(fs__read_text(p), ben::String(""));
  }
  BEN_TRACE_LINE(153);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(154);
  { auto __ben_iter = ben::RsValue::field_or_lines(existing);
  for (const auto& ln : __ben_iter) {
    if ((!ln.trim().empty())) {
      lines.push_back(ln.trim());
    }
  } }
  BEN_TRACE_LINE(157);
  lines.push_back((ben::to_str(name) + ben::String("\t") + ben::to_str(kind) + ben::String("\t") + ben::to_str(url) + ben::String("\t") + ben::to_str(user)));
  BEN_TRACE_LINE(158);
  auto r = fs__write_text(p, (ben::str_join(lines, ben::String("\n")) + ben::String("\n")));
  BEN_TRACE_LINE(159);
  return (!(!static_cast<bool>(r)));
}

