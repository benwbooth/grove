#include "ben_common.hpp"

DirListing controller___empty_listing() {
  BEN_TRACE_FN("controller___empty_listing", "src/controller.ben", 92);
  BEN_TRACE_LINE(93);
  return DirListing{ben::String(""), ben::String(""), {}, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String("")};
}

FileInfoData controller___empty_file_info() {
  BEN_TRACE_FN("controller___empty_file_info", "src/controller.ben", 95);
  BEN_TRACE_LINE(96);
  return FileInfoData{ben::String(""), ben::String(""), ben::String(""), static_cast<int64_t>(0LL), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), static_cast<int64_t>(0LL)};
}

GitStatusInfo controller___empty_git() {
  BEN_TRACE_FN("controller___empty_git", "src/controller.ben", 102);
  BEN_TRACE_LINE(103);
  return GitStatusInfo{false, ben::String(""), static_cast<int64_t>(0LL), {}};
}

GroveController controller__grove_controller_new() {
  BEN_TRACE_FN("controller__grove_controller_new", "src/controller.ben", 105);
  BEN_TRACE_LINE(106);
  auto home = ben::or_else(env__get_env(ben::String("HOME")), ben::String("/home/ben"));
  BEN_TRACE_LINE(107);
  auto usr = ben::or_else(env__get_env(ben::String("USER")), core_fs__grove_basename(home));
  BEN_TRACE_LINE(108);
  auto st = core_settings__grove_load_settings();
  BEN_TRACE_LINE(109);
  auto is_dk = (st.theme != ben::String("light"));
  BEN_TRACE_LINE(110);
  auto init_view = st.default_view;
  BEN_TRACE_LINE(111);
  if ((init_view.empty() || env__get_env(ben::String("GROVE_VIEW")).is_none())) {
    init_view = ben::String("columns");
  }
  BEN_TRACE_LINE(113);
  auto gv = ben::or_else(env__get_env(ben::String("GROVE_VIEW")), ben::String(""));
  BEN_TRACE_LINE(114);
  if ((!gv.empty())) {
    init_view = ben::move(gv);
  }
  BEN_TRACE_LINE(116);
  auto lst = core_fs__grove_read_dir_opts(home, st.show_hidden, st.sort_key, false, st.folders_first, (init_view == ben::String("list")));
  BEN_TRACE_LINE(117);
  auto mnts = core_fs__grove_detect_mount_places();
  BEN_TRACE_LINE(118);
  auto srvs = core_settings__grove_load_servers();
  BEN_TRACE_LINE(119);
  auto smarts = core_search__grove_load_smart_folders();
  BEN_TRACE_LINE(120);
  auto tgs = core_search__grove_default_tags();
  BEN_TRACE_LINE(121);
  auto tcnt = core_fs__grove_trash_count();
  BEN_TRACE_LINE(122);
  auto t0 = TabState{home, lst.title, init_view, ben::String("")};
  BEN_TRACE_LINE(123);
  return GroveController{home, ben::move(usr), ben::move(is_dk), st, home, ben::move(lst), ben::String(""), {}, controller___empty_listing(), false, controller___empty_listing(), false, ben::String(""), {}, {}, [&]() { auto _v0 = ben::move(t0); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(0LL), false, home, controller___empty_listing(), ben::String(""), static_cast<int64_t>(0LL), ben::move(init_view), st.sort_key, false, st.folders_first, st.show_hidden, ben::String(""), st.icon_size, false, true, st.info_panel, false, st.terminal_panel, ben::String(""), [&]() { auto _v0 = (ben::String("grove terminal — cwd: ") + ben::to_str(home)); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), false, ben::String(""), false, ben::String(""), ben::String(""), false, ben::String(""), false, home, ben::move(mnts), ben::move(srvs), ben::move(smarts), ben::move(tgs), ben::move(tcnt), ben::String(""), ben::String(""), ben::String(""), ben::String(""), {}, {}, {}, controller___empty_file_info(), {}, ben::String(""), controller___empty_git(), {}, {}, ben::String(""), ben::String(""), ben::String(""), ben::String(""), {}, ben::String(""), false};
}

void controller___sync_active_tab(GroveController& ctl) {
  BEN_TRACE_FN("controller___sync_active_tab", "src/controller.ben", 196);
  BEN_TRACE_LINE(197);
  if (((ctl.active_tab >= static_cast<int64_t>(0LL)) && (ctl.active_tab < __ben_field_or_len(ctl.tabs)))) {
    auto tb = ctl.tabs[ctl.active_tab];
    tb.path = ctl.current_path;
    tb.title = ctl.listing.title;
    tb.view_mode = ctl.view_mode;
    tb.selected_path = ctl.selected_path;
    ctl.tabs.set(ctl.active_tab, tb);
  }
  BEN_TRACE_LINE(204);
  ben::Unit{};
}

void controller__grove_refresh_listing(GroveController& ctl) {
  BEN_TRACE_FN("controller__grove_refresh_listing", "src/controller.ben", 206);
  BEN_TRACE_LINE(207);
  if (ctl.search_active) {
    ctl.listing = core_search__grove_search_run(ctl.current_path, ctl.search_query, ctl.search_kind, ctl.search_content, static_cast<int64_t>(120LL));
  } else {
    if (ben::str_starts_with(ctl.current_path, ben::String("tag:"))) {
      ctl.listing = core_search__grove_items_with_tag(ben::ben_slice(ctl.current_path, static_cast<int64_t>(4LL), static_cast<int64_t>(ctl.current_path.size())));
    } else {
      auto with_stats = (((ctl.view_mode == ben::String("list")) || (ctl.sort_key == ben::String("size"))) || (ctl.sort_key == ben::String("modified")));
      auto raw_lst = core_fs__grove_read_dir_opts(ctl.current_path, ctl.show_hidden, ctl.sort_key, ctl.descending, ctl.folders_first, with_stats);
      if ((ctl.filter_open && (!ctl.filter_text.trim().empty()))) {
        ben::Array<DirEntry> filtered;
        int64_t dirs = static_cast<int64_t>(0LL);
        int64_t files = static_cast<int64_t>(0LL);
        { auto __ben_iter = raw_lst.entries;
        for (const auto& e : __ben_iter) {
          if (core_search__grove_name_matches(ctl.filter_text, e.name)) {
            filtered.push_back(e);
            if (e.is_dir) {
              dirs += static_cast<int64_t>(1LL);
            } else {
              files += static_cast<int64_t>(1LL);
            }
          }
        } }
        raw_lst.entries = ben::move(filtered);
        raw_lst.folder_count = dirs;
        raw_lst.file_count = files;
      }
      ctl.listing = ben::move(raw_lst);
    }
  }
  BEN_TRACE_LINE(229);
  ctl.trash_count = core_fs__grove_trash_count();
  BEN_TRACE_LINE(230);
  controller___sync_active_tab(ctl);
  BEN_TRACE_LINE(231);
  ben::Unit{};
}

void controller__grove_navigate_no_hist(GroveController& ctl, const ben::String& path) {
  BEN_TRACE_FN("controller__grove_navigate_no_hist", "src/controller.ben", 233);
  BEN_TRACE_LINE(234);
  auto target = path;
  BEN_TRACE_LINE(235);
  if ((target == ben::String("computer:///"))) {
    target = ben::String("/");
  }
  BEN_TRACE_LINE(237);
  auto is_special = (((target == ben::String("recent:///")) || (target == ben::String("trash:///"))) || ben::str_starts_with(target, ben::String("tag:")));
  BEN_TRACE_LINE(238);
  if ((is_special || core_fs__grove_is_dir(target))) {
    ctl.search_active = false;
    ctl.current_path = target;
    ctl.path_edit_text = ben::move(target);
    ctl.selected_path = ben::String("");
    ctl.selected_paths = {};
    ctl.has_col2 = false;
    ctl.has_col3 = false;
    ctl.col3_selected = ben::String("");
    controller__grove_refresh_listing(ctl);
  }
  BEN_TRACE_LINE(248);
  ben::Unit{};
}

void controller__grove_navigate(GroveController& ctl, const ben::String& path) {
  BEN_TRACE_FN("controller__grove_navigate", "src/controller.ben", 250);
  BEN_TRACE_LINE(251);
  auto target = path;
  BEN_TRACE_LINE(252);
  if ((target == ben::String("computer:///"))) {
    target = ben::String("/");
  }
  BEN_TRACE_LINE(254);
  auto is_special = (((target == ben::String("recent:///")) || (target == ben::String("trash:///"))) || ben::str_starts_with(target, ben::String("tag:")));
  BEN_TRACE_LINE(255);
  if ((is_special || core_fs__grove_is_dir(target))) {
    if (((!ctl.current_path.empty()) && (ctl.current_path != target))) {
      ctl.back_stack.push_back(ctl.current_path);
      ctl.fwd_stack = {};
    }
    controller__grove_navigate_no_hist(ctl, target);
  }
  BEN_TRACE_LINE(260);
  ben::Unit{};
}

void controller__grove_select_item(GroveController& ctl, const ben::String& p) {
  BEN_TRACE_FN("controller__grove_select_item", "src/controller.ben", 262);
  BEN_TRACE_LINE(263);
  ctl.selected_path = p;
  BEN_TRACE_LINE(264);
  ctl.has_col3 = false;
  BEN_TRACE_LINE(265);
  ctl.col3_selected = ben::String("");
  BEN_TRACE_LINE(266);
  if (ctl.selection_mode) {
    if (ben::contains_any(ctl.selected_paths, p)) {
      ben::Array<ben::String> kept;
      { auto __ben_iter = ctl.selected_paths;
      for (const auto& sp : __ben_iter) {
        if ((sp != p)) {
          kept.push_back(sp);
        }
      } }
      ctl.selected_paths = ben::move(kept);
    } else {
      ctl.selected_paths.push_back(p);
    }
  } else {
    ctl.selected_paths = [&]() { auto _v0 = p; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  }
  BEN_TRACE_LINE(277);
  if (core_fs__grove_is_dir(p)) {
    ctl.col2_listing = core_fs__grove_read_dir_opts(p, ctl.show_hidden, ctl.sort_key, ctl.descending, ctl.folders_first, false);
    ctl.has_col2 = true;
  } else {
    ctl.has_col2 = false;
    ctl.preview_info = core_previews__grove_inspect_file(p, false);
    if (((ctl.preview_info.preview_kind == ben::String("text")) || (ctl.preview_info.preview_kind == ben::String("markdown")))) {
      ctl.preview_lines = core_previews__grove_read_text_lines(p, static_cast<int64_t>(40LL));
    } else {
      if ((ctl.preview_info.preview_kind == ben::String("archive"))) {
        auto ar = core_archives__grove_archive_list(p);
        ctl.archive_entries = ar.entries;
      } else {
        ctl.preview_lines = {};
      }
    }
  }
  BEN_TRACE_LINE(290);
  ben::Unit{};
}

void controller__grove_select_col2_item(GroveController& ctl, const ben::String& p) {
  BEN_TRACE_FN("controller__grove_select_col2_item", "src/controller.ben", 292);
  BEN_TRACE_LINE(293);
  ctl.col3_selected = p;
  BEN_TRACE_LINE(294);
  ctl.selected_path = p;
  BEN_TRACE_LINE(295);
  ctl.selected_paths = [&]() { auto _v0 = p; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(296);
  if (core_fs__grove_is_dir(p)) {
    ctl.col3_listing = core_fs__grove_read_dir_opts(p, ctl.show_hidden, ctl.sort_key, ctl.descending, ctl.folders_first, false);
    ctl.has_col3 = true;
  } else {
    ctl.has_col3 = false;
    ctl.preview_info = core_previews__grove_inspect_file(p, false);
    if (((ctl.preview_info.preview_kind == ben::String("text")) || (ctl.preview_info.preview_kind == ben::String("markdown")))) {
      ctl.preview_lines = core_previews__grove_read_text_lines(p, static_cast<int64_t>(40LL));
    } else {
      ctl.preview_lines = {};
    }
  }
  BEN_TRACE_LINE(306);
  ben::Unit{};
}

void controller__grove_open_companion(GroveController& ctl, const ben::String& mode, const ben::String& path) {
  BEN_TRACE_FN("controller__grove_open_companion", "src/controller.ben", 308);
  BEN_TRACE_LINE(309);
  ctl.companion_mode = mode;
  BEN_TRACE_LINE(310);
  ctl.companion_path = path;
  BEN_TRACE_LINE(311);
  if ((((mode == ben::String("archiver")) && (!path.empty())) && (!core_fs__grove_is_dir(path)))) {
    auto ar = core_archives__grove_archive_list(path);
    ctl.archive_entries = ar.entries;
    if ((!ar.ok)) {
      ctl.toast_msg = __ben_field_or_msg(ar);
    }
  } else {
    if ((mode == ben::String("disk_utility"))) {
      ctl.disks = core_disks__grove_list_disks();
    } else {
      if ((mode == ben::String("disk_usage"))) {
        auto tgt = path;
        if (tgt.empty()) {
          tgt = ctl.current_path;
        }
        ctl.companion_path = tgt;
        ctl.du_items = core_disks__grove_disk_usage(tgt);
      } else {
        if (((mode == ben::String("preview")) && (!path.empty()))) {
          ctl.preview_info = core_previews__grove_inspect_file(path, true);
          ctl.preview_lines = core_previews__grove_read_text_lines(path, static_cast<int64_t>(80LL));
        } else {
          if (((mode == ben::String("player")) && (!path.empty()))) {
            ctl.preview_info = core_previews__grove_inspect_file(path, false);
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(329);
  ben::Unit{};
}

