#include "ben_common.hpp"

ben::Array<ben::String> bridge___target_paths(const GroveController& ctl) {
  BEN_TRACE_FN("bridge___target_paths", "src/bridge.ben", 17);
  BEN_TRACE_LINE(18);
  if ((!ctl.selected_paths.empty())) {
    return ctl.selected_paths;
  }
  BEN_TRACE_LINE(20);
  if ((!ctl.selected_path.empty())) {
    return [&]() { auto _v0 = ctl.selected_path; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  }
  BEN_TRACE_LINE(22);
  return {};
}

ben::String bridge___target_one(const GroveController& ctl) {
  BEN_TRACE_FN("bridge___target_one", "src/bridge.ben", 24);
  BEN_TRACE_LINE(25);
  if ((!ctl.selected_path.empty())) {
    return ctl.selected_path;
  }
  BEN_TRACE_LINE(27);
  if ((__ben_field_or_len(ctl.listing.entries) > static_cast<int64_t>(0LL))) {
    return ben::get_idx<0>(ctl.listing.entries).full_path;
  }
  BEN_TRACE_LINE(29);
  return ctl.current_path;
}

void bridge__grove_bridge_dispatch(GroveController& ctl, const ben::String& act) {
  BEN_TRACE_FN("bridge__grove_bridge_dispatch", "src/bridge.ben", 31);
  BEN_TRACE_LINE(32);
  if (act.empty()) {
    return;
  }
  BEN_TRACE_LINE(34);
  if (((act == ben::String("popup:close")) || (act == ben::String("menu:close")))) {
    ctl.open_menu = ben::String("");
    return;
  }
  BEN_TRACE_LINE(37);
  if ((act == ben::String("sheet:close"))) {
    ctl.active_sheet = ben::String("");
    return;
  }
  BEN_TRACE_LINE(40);
  if ((act == ben::String("window:close"))) {
    ctl.should_quit = true;
    return;
  }
  BEN_TRACE_LINE(43);
  if ((act == ben::String("window:minimize"))) {
    ui__ui_window_minimize();
    return;
  }
  BEN_TRACE_LINE(46);
  if ((act == ben::String("window:maximize"))) {
    ui__ui_window_toggle_maximize();
    return;
  }
  BEN_TRACE_LINE(49);
  if ((act == ben::String("window:drag"))) {
    ui__ui_window_start_move();
    return;
  }
  BEN_TRACE_LINE(54);
  if ((!ben::str_starts_with(act, ben::String("menu:")))) {
    ctl.open_menu = ben::String("");
  }
  BEN_TRACE_LINE(57);
  if ((act == ben::String("sidebar:toggle"))) {
    ctl.sidebar_open = (!ctl.sidebar_open);
    return;
  }
  BEN_TRACE_LINE(60);
  if ((act == ben::String("nav:back"))) {
    if ((__ben_field_or_len(ctl.back_stack) > static_cast<int64_t>(0LL))) {
      auto prev = ctl.back_stack[(__ben_field_or_len(ctl.back_stack) - static_cast<int64_t>(1LL))];
      ben::RsValue::field_or_pop(ctl.back_stack);
      ctl.fwd_stack.push_back(ctl.current_path);
      controller__grove_navigate_no_hist(ctl, prev);
    }
    return;
  }
  BEN_TRACE_LINE(67);
  if ((act == ben::String("nav:forward"))) {
    if ((__ben_field_or_len(ctl.fwd_stack) > static_cast<int64_t>(0LL))) {
      auto nxt = ctl.fwd_stack[(__ben_field_or_len(ctl.fwd_stack) - static_cast<int64_t>(1LL))];
      ben::RsValue::field_or_pop(ctl.fwd_stack);
      ctl.back_stack.push_back(ctl.current_path);
      controller__grove_navigate_no_hist(ctl, nxt);
    }
    return;
  }
  BEN_TRACE_LINE(74);
  if ((act == ben::String("nav:up"))) {
    auto par = core_fs__grove_parent_dir(ctl.current_path);
    if ((!par.empty())) {
      controller__grove_navigate(ctl, par);
    }
    return;
  }
  BEN_TRACE_LINE(79);
  if (ben::str_starts_with(act, ben::String("nav:"))) {
    controller__grove_navigate(ctl, ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size())));
    return;
  }
  BEN_TRACE_LINE(83);
  if (ben::str_starts_with(act, ben::String("sel:"))) {
    controller__grove_select_item(ctl, ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size())));
    return;
  }
  BEN_TRACE_LINE(86);
  if (ben::str_starts_with(act, ben::String("sel2:"))) {
    controller__grove_select_col2_item(ctl, ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size())));
    return;
  }
  BEN_TRACE_LINE(89);
  if (ben::str_starts_with(act, ben::String("open:"))) {
    auto p = ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size()));
    if (core_fs__grove_is_dir(p)) {
      controller__grove_navigate(ctl, p);
    } else {
      if (core_archives__grove_is_archive_path(p)) {
        controller__grove_open_companion(ctl, ben::String("archiver"), p);
      } else {
        controller__grove_select_item(ctl, p);
        ctl.active_sheet = ben::String("quicklook");
        ctl.preview_info = core_previews__grove_inspect_file(p, true);
        ctl.preview_lines = core_previews__grove_read_text_lines(p, static_cast<int64_t>(80LL));
      }
    }
    return;
  }
  BEN_TRACE_LINE(102);
  if (ben::str_starts_with(act, ben::String("view:"))) {
    auto vm = ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size()));
    ctl.view_mode = ben::move(vm);
    ctl.companion_mode = ben::String("");
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(109);
  if (ben::str_starts_with(act, ben::String("menu:"))) {
    auto m = ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size()));
    if ((ctl.open_menu == m)) {
      ctl.open_menu = ben::String("");
    } else {
      ctl.open_menu = ben::move(m);
    }
    return;
  }
  BEN_TRACE_LINE(117);
  if (ben::str_starts_with(act, ben::String("sort:"))) {
    auto sk = ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size()));
    if ((sk == ben::String("desc"))) {
      ctl.descending = (!ctl.descending);
    } else {
      if ((sk == ben::String("folders_first"))) {
        ctl.folders_first = (!ctl.folders_first);
      } else {
        ctl.sort_key = ben::move(sk);
      }
    }
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(128);
  if (ben::str_starts_with(act, ben::String("group:"))) {
    ctl.group_by = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    return;
  }
  BEN_TRACE_LINE(132);
  if ((act == ben::String("split:toggle"))) {
    ctl.split_open = (!ctl.split_open);
    if (ctl.split_open) {
      ctl.split_path = ctl.current_path;
      ctl.split_listing = core_fs__grove_read_dir_opts(ctl.split_path, ctl.show_hidden, ctl.sort_key, ctl.descending, ctl.folders_first, false);
    }
    return;
  }
  BEN_TRACE_LINE(139);
  if ((act == ben::String("selection:toggle"))) {
    ctl.selection_mode = (!ctl.selection_mode);
    if ((!ctl.selection_mode)) {
      ctl.selected_paths = {};
    }
    return;
  }
  BEN_TRACE_LINE(145);
  if ((act == ben::String("hidden:toggle"))) {
    ctl.show_hidden = (!ctl.show_hidden);
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(150);
  if ((act == ben::String("filter:toggle"))) {
    ctl.filter_open = (!ctl.filter_open);
    if (ctl.filter_open) {
      ctl.text_focus = ben::String("filter");
    } else {
      ctl.filter_text = ben::String("");
      ctl.text_focus = ben::String("");
    }
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(160);
  if ((act == ben::String("focus:search"))) {
    ctl.text_focus = ben::String("search");
    return;
  }
  BEN_TRACE_LINE(163);
  if ((act == ben::String("focus:filter"))) {
    ctl.text_focus = ben::String("filter");
    return;
  }
  BEN_TRACE_LINE(166);
  if ((act == ben::String("focus:path"))) {
    ctl.path_editing = (!ctl.path_editing);
    if (ctl.path_editing) {
      ctl.path_edit_text = ctl.current_path;
      ctl.text_focus = ben::String("path");
    } else {
      ctl.text_focus = ben::String("");
    }
    return;
  }
  BEN_TRACE_LINE(174);
  if ((act == ben::String("search:clear"))) {
    ctl.search_query = ben::String("");
    ctl.search_active = false;
    ctl.search_kind = ben::String("");
    ctl.text_focus = ben::String("");
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(181);
  if (ben::str_starts_with(act, ben::String("search_kind:"))) {
    auto k = ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()));
    if ((ctl.search_kind == k)) {
      ctl.search_kind = ben::String("");
    } else {
      ctl.search_kind = ben::move(k);
    }
    ctl.search_active = true;
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(190);
  if ((act == ben::String("search:toggle_content"))) {
    ctl.search_content = (!ctl.search_content);
    if (ctl.search_active) {
      controller__grove_refresh_listing(ctl);
    }
    return;
  }
  BEN_TRACE_LINE(195);
  if (ben::str_starts_with(act, ben::String("smart:"))) {
    auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(ctl.smart_folders)))) {
      auto sf = ctl.smart_folders[idx];
      ctl.current_path = sf.root;
      ctl.search_query = sf.query;
      ctl.search_kind = sf.kind;
      ctl.search_content = sf.content_mode;
      ctl.search_active = true;
      controller__grove_refresh_listing(ctl);
    }
    return;
  }
  BEN_TRACE_LINE(207);
  if ((act == ben::String("tab:new"))) {
    auto t = TabState{ctl.current_path, ctl.listing.title, ctl.view_mode, ben::String("")};
    ctl.tabs.push_back(ben::move(t));
    ctl.active_tab = (__ben_field_or_len(ctl.tabs) - static_cast<int64_t>(1LL));
    return;
  }
  BEN_TRACE_LINE(212);
  if (ben::str_starts_with(act, ben::String("tab:select:"))) {
    auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(ctl.tabs)))) {
      ctl.active_tab = idx;
      auto tb = ctl.tabs[idx];
      ctl.view_mode = tb.view_mode;
      controller__grove_navigate_no_hist(ctl, tb.path);
    }
    return;
  }
  BEN_TRACE_LINE(220);
  if (ben::str_starts_with(act, ben::String("tab:close:"))) {
    if ((__ben_field_or_len(ctl.tabs) > static_cast<int64_t>(1LL))) {
      auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
      ben::Array<TabState> kept;
      int64_t i = static_cast<int64_t>(0LL);
      while ((i < __ben_field_or_len(ctl.tabs))) {
        if ((i != idx)) {
          kept.push_back(ctl.tabs[i]);
        }
        i += static_cast<int64_t>(1LL);
      }
      ctl.tabs = ben::move(kept);
      if ((ctl.active_tab >= __ben_field_or_len(ctl.tabs))) {
        ctl.active_tab = (__ben_field_or_len(ctl.tabs) - static_cast<int64_t>(1LL));
      }
      auto tb = ctl.tabs[ctl.active_tab];
      controller__grove_navigate_no_hist(ctl, tb.path);
    }
    return;
  }
  BEN_TRACE_LINE(236);
  if ((act == ben::String("panel:info"))) {
    ctl.info_panel_open = (!ctl.info_panel_open);
    if (ctl.info_panel_open) {
      auto tgt = bridge___target_one(ctl);
      ctl.preview_info = core_previews__grove_inspect_file(tgt, true);
      ctl.preview_lines = core_previews__grove_read_text_lines(tgt, static_cast<int64_t>(50LL));
    }
    return;
  }
  BEN_TRACE_LINE(243);
  if ((act == ben::String("panel:bottom_preview"))) {
    ctl.bottom_preview_open = (!ctl.bottom_preview_open);
    return;
  }
  BEN_TRACE_LINE(246);
  if ((act == ben::String("panel:terminal"))) {
    ctl.terminal_panel_open = (!ctl.terminal_panel_open);
    if (ctl.terminal_panel_open) {
      ctl.text_focus = ben::String("terminal");
    }
    return;
  }
  BEN_TRACE_LINE(252);
  if ((act == ben::String("zoom:in"))) {
    if ((ctl.icon_size < static_cast<int64_t>(128LL))) {
      ctl.icon_size = (ctl.icon_size + static_cast<int64_t>(16LL));
    }
    return;
  }
  BEN_TRACE_LINE(256);
  if ((act == ben::String("zoom:out"))) {
    if ((ctl.icon_size > static_cast<int64_t>(32LL))) {
      ctl.icon_size = (ctl.icon_size - static_cast<int64_t>(16LL));
    }
    return;
  }
  BEN_TRACE_LINE(261);
  if (ben::str_starts_with(act, ben::String("eject:"))) {
    auto mp = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    ctl.toast_msg = core_disks__grove_eject_path(mp);
    ctl.mounts = core_fs__grove_detect_mount_places();
    return;
  }
  BEN_TRACE_LINE(267);
  if ((act == ben::String("op:new_folder"))) {
    auto err = core_ops__grove_mkdir(ctl.current_path, ben::String("New Folder"));
    if (err.empty()) {
      ctl.toast_msg = ben::String("Created New Folder");
      controller__grove_refresh_listing(ctl);
    } else {
      ctl.toast_msg = ben::move(err);
    }
    return;
  }
  BEN_TRACE_LINE(275);
  if ((act == ben::String("op:new_file"))) {
    auto err = core_ops__grove_new_file(ctl.current_path, ben::String("untitled.txt"));
    if (err.empty()) {
      ctl.toast_msg = ben::String("Created untitled.txt");
      controller__grove_refresh_listing(ctl);
    } else {
      ctl.toast_msg = ben::move(err);
    }
    return;
  }
  BEN_TRACE_LINE(283);
  if ((act == ben::String("op:duplicate"))) {
    auto tgt = bridge___target_one(ctl);
    if (((!tgt.empty()) && (tgt != ctl.current_path))) {
      auto err = core_ops__grove_duplicate_item(tgt);
      if (err.empty()) {
        ctl.toast_msg = (ben::String("Duplicated ") + ben::to_str(core_fs__grove_basename(tgt)));
        controller__grove_refresh_listing(ctl);
      } else {
        ctl.toast_msg = ben::move(err);
      }
    }
    return;
  }
  BEN_TRACE_LINE(293);
  if ((act == ben::String("op:trash"))) {
    auto ps = bridge___target_paths(ctl);
    if ((!ps.empty())) {
      { auto __ben_iter = ps;
      for (const auto& p : __ben_iter) {
        (void)(core_ops__grove_trash_item(p));
      } }
      ctl.toast_msg = (ben::String("Moved ") + ben::to_str(__ben_field_or_len(ps)) + ben::String(" item(s) to Trash"));
      ctl.selected_path = ben::String("");
      ctl.selected_paths = {};
      controller__grove_refresh_listing(ctl);
    }
    return;
  }
  BEN_TRACE_LINE(303);
  if ((act == ben::String("op:empty_trash"))) {
    (void)(core_ops__grove_empty_trash());
    ctl.toast_msg = ben::String("Trash emptied");
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(309);
  if (ben::str_starts_with(act, ben::String("sheet:"))) {
    auto sh = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    ctl.active_sheet = sh;
    auto tgt = bridge___target_one(ctl);
    if ((((sh == ben::String("quicklook")) || (sh == ben::String("info"))) || (sh == ben::String("markup")))) {
      ctl.preview_info = core_previews__grove_inspect_file(tgt, true);
      ctl.preview_lines = core_previews__grove_read_text_lines(tgt, static_cast<int64_t>(80LL));
    } else {
      if ((sh == ben::String("open_with"))) {
        ctl.apps_list = core_ops__grove_apps_for_file(tgt);
      } else {
        if ((sh == ben::String("git"))) {
          ctl.git_info = core_ops__grove_git_info(ctl.current_path);
        } else {
          if (((sh == ben::String("subvolume")) || (sh == ben::String("versions")))) {
            ctl.subvols = core_ops__grove_btrfs_subvols(ctl.current_path);
          } else {
            if ((sh == ben::String("diff"))) {
              auto ps = bridge___target_paths(ctl);
              if ((__ben_field_or_len(ps) >= static_cast<int64_t>(2LL))) {
                ctl.diff_text = core_ops__grove_diff_files(ben::get_idx<0>(ps), ben::get_idx<1>(ps));
              } else {
                ctl.diff_text = ben::String("Select 2 files in Selection Mode to compare with diff -u.");
              }
            }
          }
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(330);
  if ((act == ben::String("git:stage"))) {
    ctl.toast_msg = core_ops__grove_git_action(ctl.current_path, ben::String("add"), ben::String(""));
    ctl.git_info = core_ops__grove_git_info(ctl.current_path);
    return;
  }
  BEN_TRACE_LINE(334);
  if ((act == ben::String("git:pull"))) {
    ctl.toast_msg = core_ops__grove_git_action(ctl.current_path, ben::String("pull"), ben::String(""));
    ctl.git_info = core_ops__grove_git_info(ctl.current_path);
    return;
  }
  BEN_TRACE_LINE(339);
  if (ben::str_starts_with(act, ben::String("player:"))) {
    auto pa = ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size()));
    if (ctl.companion_path.empty()) {
      ctl.toast_msg = ben::String("Grove Player: no media file selected");
      return;
    }
    auto mpv_i = media__mpv_probe();
    if ((pa == ben::String("toggle"))) {
      if (mpv_i.available) {
        auto pl = media__mpv_open();
        if (pl.ready) {
          (void)(media__mpv_command(pl, (ben::String("loadfile \"") + ben::to_str(ctl.companion_path) + ben::String("\""))));
          media__mpv_close(pl);
          ctl.toast_msg = (ben::String("Grove Player: loaded via libmpv (") + ben::to_str(core_fs__grove_basename(ctl.companion_path)) + ben::String(")"));
        } else {
          ctl.toast_msg = (ben::String("Grove Player: libmpv init ready (") + ben::to_str(core_fs__grove_basename(ctl.companion_path)) + ben::String(")"));
        }
      } else {
        ctl.toast_msg = (ben::String("Grove Player: toggling playback (") + ben::to_str(core_fs__grove_basename(ctl.companion_path)) + ben::String(")"));
      }
    } else {
      if ((pa == ben::String("back15"))) {
        ctl.toast_msg = ben::String("Grove Player: seek -15s");
      } else {
        if ((pa == ben::String("fwd15"))) {
          ctl.toast_msg = ben::String("Grove Player: seek +15s");
        } else {
          if ((pa == ben::String("trim"))) {
            ctl.toast_msg = (ben::String("Grove Player: Trim clip (") + ben::to_str(core_fs__grove_basename(ctl.companion_path)) + ben::String(")"));
          }
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(364);
  if (ben::str_starts_with(act, ben::String("archive:"))) {
    auto aa = ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size()));
    if ((aa == ben::String("extract"))) {
      if (ctl.companion_path.empty()) {
        ctl.toast_msg = ben::String("Grove Archiver: no archive opened");
      } else {
        auto dest = core_fs__grove_parent_dir(ctl.companion_path);
        auto ar = core_archives__grove_archive_extract(ctl.companion_path, dest);
        ctl.toast_msg = __ben_field_or_msg(ar);
        controller__grove_refresh_listing(ctl);
      }
    } else {
      if ((aa == ben::String("test"))) {
        if (ctl.companion_path.empty()) {
          ctl.toast_msg = ben::String("Grove Archiver: no archive opened");
        } else {
          auto ar = core_archives__grove_archive_test(ctl.companion_path);
          ctl.toast_msg = __ben_field_or_msg(ar);
        }
      } else {
        if ((aa == ben::String("compress"))) {
          auto srcs = bridge___target_paths(ctl);
          if (srcs.empty()) {
            ctl.toast_msg = ben::String("Grove Archiver: select files to compress");
          } else {
            auto out_zip = (ben::to_str(ctl.current_path) + ben::String("/") + ben::to_str(core_fs__grove_basename(ben::get_idx<0>(srcs))) + ben::String(".zip"));
            auto ar = core_archives__grove_archive_compress(srcs, out_zip);
            ctl.toast_msg = __ben_field_or_msg(ar);
            controller__grove_refresh_listing(ctl);
          }
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(391);
  if (ben::str_starts_with(act, ben::String("companion:"))) {
    auto cm = ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size()));
    if ((cm == ben::String("close"))) {
      ctl.companion_mode = ben::String("");
    } else {
      controller__grove_open_companion(ctl, cm, bridge___target_one(ctl));
    }
    return;
  }
  BEN_TRACE_LINE(399);
  if ((act == ben::String("theme:toggle"))) {
    ctl.is_dark = (!ctl.is_dark);
    if (ctl.is_dark) {
      ctl.settings.theme = ben::String("dark");
    } else {
      ctl.settings.theme = ben::String("light");
    }
    (void)(core_settings__grove_save_settings(ctl.settings));
    return;
  }
  BEN_TRACE_LINE(407);
  if ((act == ben::String("setting:folders_first"))) {
    ctl.folders_first = (!ctl.folders_first);
    ctl.settings.folders_first = ctl.folders_first;
    (void)(core_settings__grove_save_settings(ctl.settings));
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(413);
  if ((act == ben::String("setting:show_hidden"))) {
    ctl.show_hidden = (!ctl.show_hidden);
    ctl.settings.show_hidden = ctl.show_hidden;
    (void)(core_settings__grove_save_settings(ctl.settings));
    controller__grove_refresh_listing(ctl);
    return;
  }
  BEN_TRACE_LINE(420);
  if ((act == ben::String("batch_rename:apply"))) {
    auto ps = bridge___target_paths(ctl);
    auto previews = core_ops__grove_batch_rename_preview(ps, ctl.rename_find, ctl.rename_replace, ben::String(""), ben::String(""), ctl.rename_case);
    auto err = core_ops__grove_batch_rename_apply(previews);
    if (err.empty()) {
      ctl.toast_msg = (ben::String("Renamed ") + ben::to_str(__ben_field_or_len(previews)) + ben::String(" item(s)"));
      ctl.active_sheet = ben::String("");
      controller__grove_refresh_listing(ctl);
    } else {
      ctl.toast_msg = ben::move(err);
    }
    return;
  }
  BEN_TRACE_LINE(432);
  if ((act == ben::String("batch_rename:case_lower"))) {
    ctl.rename_case = ben::String("lower");
    return;
  }
  BEN_TRACE_LINE(435);
  if ((act == ben::String("batch_rename:case_upper"))) {
    ctl.rename_case = ben::String("upper");
    return;
  }
  BEN_TRACE_LINE(438);
  if ((act == ben::String("batch_rename:case_number"))) {
    ctl.rename_case = ben::String("number");
    return;
  }
  BEN_TRACE_LINE(441);
  if ((act == ben::String("batch_rename:case_none"))) {
    ctl.rename_case = ben::String("");
    return;
  }
  BEN_TRACE_LINE(445);
  if ((act == ben::String("toast:clear"))) {
    ctl.toast_msg = ben::String("");
    return;
  }
  BEN_TRACE_LINE(448);
  ben::Unit{};
}

bool bridge__grove_handle_key(GroveController& ctl, int64_t kc, const ben::String& ch) {
  BEN_TRACE_FN("bridge__grove_handle_key", "src/bridge.ben", 450);
  BEN_TRACE_LINE(452);
  if ((kc == static_cast<int64_t>(1LL))) {
    if ((!ctl.open_menu.empty())) {
      ctl.open_menu = ben::String("");
      return true;
    }
    if ((!ctl.active_sheet.empty())) {
      ctl.active_sheet = ben::String("");
      return true;
    }
    if ((!ctl.companion_mode.empty())) {
      ctl.companion_mode = ben::String("");
      return true;
    }
    if (ctl.selection_mode) {
      ctl.selection_mode = false;
      ctl.selected_paths = {};
      return true;
    }
    if (ctl.path_editing) {
      ctl.path_editing = false;
      ctl.text_focus = ben::String("");
      return true;
    }
    return false;
  }
  BEN_TRACE_LINE(473);
  if ((!ctl.text_focus.empty())) {
    if ((kc == static_cast<int64_t>(28LL))) {
      if ((ctl.text_focus == ben::String("search"))) {
        ctl.search_active = (!ctl.search_query.trim().empty());
        controller__grove_refresh_listing(ctl);
      } else {
        if ((ctl.text_focus == ben::String("filter"))) {
          controller__grove_refresh_listing(ctl);
        } else {
          if ((ctl.text_focus == ben::String("path"))) {
            ctl.path_editing = false;
            ctl.text_focus = ben::String("");
            controller__grove_navigate(ctl, ctl.path_edit_text);
          } else {
            if ((ctl.text_focus == ben::String("terminal"))) {
              auto cmd = ctl.terminal_input.trim();
              ctl.terminal_input = ben::String("");
              if ((!cmd.empty())) {
                auto r = process__run_sh((ben::String("cd '") + ben::to_str(string__replace_all(ctl.current_path, ben::make_arr_or_tup(ben::String("'"), ben::String("'\\''")))) + ben::String("' && ") + ben::to_str(cmd) + ben::String(" 2>&1")));
                ctl.terminal_output.push_back((ben::String("$ ") + ben::to_str(cmd)));
                if ((!static_cast<bool>(r))) {
                  ctl.terminal_output.push_back(__ben_field_or_msg(ben::RsValue::field_or_error(r)));
                } else {
                  { auto __ben_iter = ben::RsValue::field_or_lines(ben::or_else(r, ben::String("")));
                  for (const auto& ln : __ben_iter) {
                    ctl.terminal_output.push_back(ln);
                  } }
                }
              }
            }
          }
        }
      }
      return true;
    }
    if ((ctl.text_focus == ben::String("search"))) {
      ctl.search_query = ui__ui_key_edit(ctl.search_query, kc, ch);
      ctl.search_active = (!ctl.search_query.trim().empty());
      controller__grove_refresh_listing(ctl);
      return true;
    }
    if ((ctl.text_focus == ben::String("filter"))) {
      ctl.filter_text = ui__ui_key_edit(ctl.filter_text, kc, ch);
      controller__grove_refresh_listing(ctl);
      return true;
    }
    if ((ctl.text_focus == ben::String("path"))) {
      ctl.path_edit_text = ui__ui_key_edit(ctl.path_edit_text, kc, ch);
      return true;
    }
    if ((ctl.text_focus == ben::String("terminal"))) {
      ctl.terminal_input = ui__ui_key_edit(ctl.terminal_input, kc, ch);
      return true;
    }
  }
  BEN_TRACE_LINE(514);
  if ((kc == static_cast<int64_t>(59LL))) {
    bridge__grove_bridge_dispatch(ctl, ben::String("sheet:help"));
    return true;
  }
  BEN_TRACE_LINE(517);
  if ((kc == static_cast<int64_t>(61LL))) {
    bridge__grove_bridge_dispatch(ctl, ben::String("split:toggle"));
    return true;
  }
  BEN_TRACE_LINE(520);
  if ((kc == static_cast<int64_t>(62LL))) {
    bridge__grove_bridge_dispatch(ctl, ben::String("panel:terminal"));
    return true;
  }
  BEN_TRACE_LINE(523);
  if ((kc == static_cast<int64_t>(87LL))) {
    bridge__grove_bridge_dispatch(ctl, ben::String("panel:info"));
    return true;
  }
  BEN_TRACE_LINE(526);
  if (((kc == static_cast<int64_t>(57LL)) && (!ctl.selected_path.empty()))) {
    bridge__grove_bridge_dispatch(ctl, ben::String("sheet:quicklook"));
    return true;
  }
  BEN_TRACE_LINE(529);
  return false;
}

