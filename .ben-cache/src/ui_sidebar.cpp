#include "ben_common.hpp"

int64_t ui_sidebar___sb_section(UiTree& t, const ben::String& title, const GroveTheme& th) {
  BEN_TRACE_FN("ui_sidebar___sb_section", "src/ui_sidebar.ben", 9);
  BEN_TRACE_LINE(10);
  auto lbl = ui__ui_label(t, title, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(11);
  ui__ui_set_font(t, lbl, static_cast<int64_t>(11LL), true);
  BEN_TRACE_LINE(12);
  ui__ui_set_fg(t, lbl, th.fg_dim);
  BEN_TRACE_LINE(13);
  auto n = t.nodes[lbl];
  BEN_TRACE_LINE(14);
  n.padding = static_cast<int64_t>(6LL);
  BEN_TRACE_LINE(15);
  t.nodes.set(lbl, n);
  BEN_TRACE_LINE(16);
  return lbl;
}

int64_t ui_sidebar___sb_place(UiTree& t, const ben::String& label, const ben::String& icon_spec, bool active, const ben::String& action, const GroveTheme& th) {
  BEN_TRACE_FN("ui_sidebar___sb_place", "src/ui_sidebar.ben", 18);
  BEN_TRACE_LINE(19);
  auto row = ui__ui_row(t, static_cast<int64_t>(7LL), static_cast<int64_t>(4LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(20);
  ui__ui_set_radius(t, row, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(21);
  ui__ui_set_action(t, row, action);
  BEN_TRACE_LINE(22);
  if (active) {
    ui__ui_set_bg(t, row, th.selected_row);
  }
  BEN_TRACE_LINE(24);
  auto ico = ui__ui_label(t, icon_spec, static_cast<int64_t>(15LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(25);
  ui__ui_set_fg(t, ico, th.folder_blue);
  BEN_TRACE_LINE(26);
  auto lbl = ui__ui_label(t, label, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(27);
  ui__ui_set_font(t, lbl, static_cast<int64_t>(12LL), false);
  BEN_TRACE_LINE(28);
  ui__ui_set_fg(t, lbl, th.fg);
  BEN_TRACE_LINE(29);
  ui__ui_append(t, row, ico);
  BEN_TRACE_LINE(30);
  ui__ui_append(t, row, lbl);
  BEN_TRACE_LINE(31);
  return row;
}

int64_t ui_sidebar___sb_disk(UiTree& t, const MountPlace& mp, bool active, const GroveTheme& th) {
  BEN_TRACE_FN("ui_sidebar___sb_disk", "src/ui_sidebar.ben", 33);
  BEN_TRACE_LINE(34);
  auto wrap = ui__ui_column(t, static_cast<int64_t>(1LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(35);
  ui__ui_set_radius(t, wrap, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(36);
  ui__ui_set_action(t, wrap, (ben::String("nav:") + mp.path));
  BEN_TRACE_LINE(37);
  if (active) {
    ui__ui_set_bg(t, wrap, th.selected_row);
  }
  BEN_TRACE_LINE(40);
  auto top = ui__ui_row(t, static_cast<int64_t>(7LL), static_cast<int64_t>(0LL), static_cast<int64_t>(19LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(41);
  auto ico = ui__ui_label(t, ben::String("@icon:drive-harddisk-symbolic|drive-removable-media-usb-symbolic"), static_cast<int64_t>(15LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(42);
  ui__ui_set_fg(t, ico, th.folder_blue);
  BEN_TRACE_LINE(43);
  auto lbl = ui__ui_label(t, mp.name, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(44);
  ui__ui_set_font(t, lbl, static_cast<int64_t>(12LL), false);
  BEN_TRACE_LINE(45);
  ui__ui_set_fg(t, lbl, th.fg);
  BEN_TRACE_LINE(46);
  ui__ui_append(t, top, ico);
  BEN_TRACE_LINE(47);
  ui__ui_append(t, top, lbl);
  BEN_TRACE_LINE(48);
  if (mp.ejectable) {
    auto ej = ui__ui_pill_button(t, ben::String("@icon:media-eject-symbolic"), static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), false, true, (ben::String("eject:") + mp.path));
    auto en = t.nodes[ej];
    en.padding = static_cast<int64_t>(3LL);
    t.nodes.set(ej, en);
    ui__ui_set_bg(t, ej, ui__color_none());
    ui__ui_set_fg(t, ej, th.fg_muted);
    ui__ui_append(t, top, ej);
  }
  BEN_TRACE_LINE(56);
  ui__ui_append(t, wrap, top);
  BEN_TRACE_LINE(58);
  if ((mp.total_bytes > static_cast<int64_t>(0LL))) {
    auto used = (mp.total_bytes - mp.free_bytes);
    auto pct = ((used * static_cast<int64_t>(100LL)) / mp.total_bytes);
    if ((pct < static_cast<int64_t>(2LL))) {
      pct = static_cast<int64_t>(2LL);
    }
    if ((pct > static_cast<int64_t>(100LL))) {
      pct = static_cast<int64_t>(100LL);
    }
    auto bar_row = ui__ui_row(t, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), static_cast<int64_t>(0LL));
    auto sp = ui__ui_label(t, ben::String(""), static_cast<int64_t>(22LL), static_cast<int64_t>(3LL), static_cast<int64_t>(0LL));
    auto bar = ui__ui_progress(t, pct, static_cast<int64_t>(2LL));
    ui__ui_set_bg(t, bar, th.divider);
    if ((pct > static_cast<int64_t>(90LL))) {
      ui__ui_set_fg(t, bar, th.danger);
    } else {
      ui__ui_set_fg(t, bar, th.fg_muted);
    }
    auto bn = t.nodes[bar];
    bn.flex = static_cast<int64_t>(1LL);
    t.nodes.set(bar, bn);
    ui__ui_append(t, bar_row, sp);
    ui__ui_append(t, bar_row, bar);
    ui__ui_append(t, wrap, bar_row);
  }
  BEN_TRACE_LINE(79);
  return wrap;
}

int64_t ui_sidebar___sb_tag(UiTree& t, const TagDef& tg, bool active, const GroveTheme& th) {
  BEN_TRACE_FN("ui_sidebar___sb_tag", "src/ui_sidebar.ben", 81);
  BEN_TRACE_LINE(82);
  auto row = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(21LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(83);
  ui__ui_set_radius(t, row, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(84);
  ui__ui_set_action(t, row, (ben::String("nav:tag:") + tg.name));
  BEN_TRACE_LINE(85);
  if (active) {
    ui__ui_set_bg(t, row, th.selected_row);
  }
  BEN_TRACE_LINE(87);
  auto dot_wrap = ui__ui_row(t, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(88);
  auto dot = ui__ui_button(t, ben::String(""), static_cast<int64_t>(9LL), static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(89);
  ui__ui_set_bg(t, dot, Color{tg.r, tg.g, tg.b, static_cast<int64_t>(255LL)});
  BEN_TRACE_LINE(90);
  ui__ui_set_radius(t, dot, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(91);
  ui__ui_append(t, dot_wrap, dot);
  BEN_TRACE_LINE(92);
  auto lbl = ui__ui_label(t, tg.name, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(93);
  ui__ui_set_font(t, lbl, static_cast<int64_t>(12LL), false);
  BEN_TRACE_LINE(94);
  ui__ui_set_fg(t, lbl, th.fg);
  BEN_TRACE_LINE(95);
  ui__ui_append(t, row, dot_wrap);
  BEN_TRACE_LINE(96);
  ui__ui_append(t, row, lbl);
  BEN_TRACE_LINE(97);
  return row;
}

int64_t ui_sidebar__qml_grove_sidebar(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_sidebar__qml_grove_sidebar", "src/ui_sidebar.ben", 99);
  BEN_TRACE_LINE(100);
  auto sb = ui__ui_column(t, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(194LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(101);
  ui__ui_set_bg(t, sb, th.sidebar_bg);
  BEN_TRACE_LINE(102);
  ui__ui_set_border(t, sb, th.sidebar_border);
  BEN_TRACE_LINE(103);
  ui__ui_set_radius(t, sb, static_cast<int64_t>(12LL));
  BEN_TRACE_LINE(105);
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(107);
  ui__ui_append(t, sv, ui_sidebar___sb_section(t, ben::String("Favourites"), th));
  BEN_TRACE_LINE(108);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Recents"), ben::String("@icon:document-open-recent-symbolic"), (ctl.current_path == ben::String("recent:///")), ben::String("nav:recent:///"), th));
  BEN_TRACE_LINE(109);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ctl.user_name, ben::String("@icon:go-home-symbolic"), (ctl.current_path == ctl.home), (ben::String("nav:") + ctl.home), th));
  BEN_TRACE_LINE(110);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Desktop"), ben::String("@icon:document-open-folder-symbolic"), (ctl.current_path == (ctl.home + ben::String("/Desktop"))), ((ben::String("nav:") + ctl.home) + ben::String("/Desktop")), th));
  BEN_TRACE_LINE(111);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Documents"), ben::String("@icon:document-open-folder-symbolic"), (ctl.current_path == (ctl.home + ben::String("/Documents"))), ((ben::String("nav:") + ctl.home) + ben::String("/Documents")), th));
  BEN_TRACE_LINE(112);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Downloads"), ben::String("@icon:document-open-folder-symbolic"), (ctl.current_path == (ctl.home + ben::String("/Downloads"))), ((ben::String("nav:") + ctl.home) + ben::String("/Downloads")), th));
  BEN_TRACE_LINE(113);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Pictures"), ben::String("@icon:document-open-folder-symbolic"), (ctl.current_path == (ctl.home + ben::String("/Pictures"))), ((ben::String("nav:") + ctl.home) + ben::String("/Pictures")), th));
  BEN_TRACE_LINE(114);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Music"), ben::String("@icon:document-open-folder-symbolic"), (ctl.current_path == (ctl.home + ben::String("/Music"))), ((ben::String("nav:") + ctl.home) + ben::String("/Music")), th));
  BEN_TRACE_LINE(115);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Videos"), ben::String("@icon:document-open-folder-symbolic"), (ctl.current_path == (ctl.home + ben::String("/Videos"))), ((ben::String("nav:") + ctl.home) + ben::String("/Videos")), th));
  BEN_TRACE_LINE(117);
  ui__ui_append(t, sv, ui_sidebar___sb_section(t, ben::String("Locations"), th));
  BEN_TRACE_LINE(118);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Computer"), ben::String("@icon:drive-harddisk-symbolic"), (ctl.current_path == ben::String("/")), ben::String("nav:/"), th));
  BEN_TRACE_LINE(119);
  int64_t shown_disks = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(120);
  { auto __ben_iter = ctl.mounts;
  for (const auto& mp : __ben_iter) {
    if ((shown_disks >= static_cast<int64_t>(5LL))) {
      break;
    }
    ui__ui_append(t, sv, ui_sidebar___sb_disk(t, mp, (ctl.current_path == mp.path), th));
    shown_disks += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(125);
  auto trash_lbl = ben::String("Trash");
  BEN_TRACE_LINE(126);
  if ((ctl.trash_count > static_cast<int64_t>(0LL))) {
    trash_lbl = (ben::String("Trash (") + ben::to_str(ctl.trash_count) + ben::String(")"));
  }
  BEN_TRACE_LINE(128);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, trash_lbl, ben::String("@icon:albumfolder-user-trash-symbolic"), (ctl.current_path == ben::String("trash:///")), ben::String("nav:trash:///"), th));
  BEN_TRACE_LINE(130);
  ui__ui_append(t, sv, ui_sidebar___sb_section(t, ben::String("Network"), th));
  BEN_TRACE_LINE(131);
  { auto __ben_iter = ctl.servers;
  for (const auto& srv : __ben_iter) {
    ui__ui_append(t, sv, ui_sidebar___sb_place(t, srv.name, ben::String("@icon:network-connect-symbolic"), false, ben::String("sheet:connect"), th));
  } }
  BEN_TRACE_LINE(133);
  ui__ui_append(t, sv, ui_sidebar___sb_place(t, ben::String("Connect to Server…"), ben::String("@icon:network-connect-symbolic"), false, ben::String("sheet:connect"), th));
  BEN_TRACE_LINE(135);
  ui__ui_append(t, sv, ui_sidebar___sb_section(t, ben::String("Tags"), th));
  BEN_TRACE_LINE(136);
  { auto __ben_iter = ctl.tags;
  for (const auto& tg : __ben_iter) {
    ui__ui_append(t, sv, ui_sidebar___sb_tag(t, tg, (ctl.current_path == (ben::String("tag:") + tg.name)), th));
  } }
  BEN_TRACE_LINE(139);
  if ((!ctl.smart_folders.empty())) {
    ui__ui_append(t, sv, ui_sidebar___sb_section(t, ben::String("Smart Folders"), th));
    int64_t si = static_cast<int64_t>(0LL);
    { auto __ben_iter = ctl.smart_folders;
    for (const auto& sf : __ben_iter) {
      if ((si >= static_cast<int64_t>(3LL))) {
        break;
      }
      ui__ui_append(t, sv, ui_sidebar___sb_place(t, sf.name, ben::String("@icon:edit-find-symbolic"), false, (ben::String("smart:") + ben::to_str(si)), th));
      si += static_cast<int64_t>(1LL);
    } }
  }
  BEN_TRACE_LINE(148);
  ui__ui_append(t, sb, sv);
  BEN_TRACE_LINE(149);
  return sb;
}

