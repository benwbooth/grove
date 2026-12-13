#include "ben_common.hpp"

int64_t ui_gallery__grove_gallery_view(UiTree& t, const GroveController& ctl, const DirListing& lst, const ben::String& sel_path, const GroveTheme& th) {
  BEN_TRACE_FN("ui_gallery__grove_gallery_view", "src/ui_gallery.ben", 7);
  BEN_TRACE_LINE(8);
  auto wrap = ui__ui_column(t, static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(10);
  auto hero = ui__ui_card(t, static_cast<int64_t>(18LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(12LL));
  BEN_TRACE_LINE(11);
  ui__ui_set_bg(t, hero, th.card_bg);
  BEN_TRACE_LINE(12);
  ui__ui_set_border(t, hero, th.card_border);
  BEN_TRACE_LINE(13);
  auto target_name = ctl.listing.title;
  BEN_TRACE_LINE(14);
  auto target_kind = (ben::to_str(lst.folder_count) + ben::String(" folders, ") + ben::to_str(lst.file_count) + ben::String(" files"));
  BEN_TRACE_LINE(15);
  auto target_path = ctl.current_path;
  BEN_TRACE_LINE(16);
  if ((!sel_path.empty())) {
    target_name = core_fs__grove_basename(sel_path);
    target_path = sel_path;
    target_kind = ctl.preview_info.kind;
  }
  BEN_TRACE_LINE(20);
  auto hero_top = ui__ui_row(t, static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(21);
  auto ttl = ui__ui_label(t, target_name, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(22);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(18LL), true);
  BEN_TRACE_LINE(23);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(24);
  auto sub = ui__ui_label(t, target_kind, static_cast<int64_t>(180LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(25);
  ui__ui_set_font(t, sub, static_cast<int64_t>(12LL), false);
  BEN_TRACE_LINE(26);
  ui__ui_set_fg(t, sub, th.fg_muted);
  BEN_TRACE_LINE(27);
  ui__ui_set_align(t, sub, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(28);
  ui__ui_append(t, hero_top, ttl);
  BEN_TRACE_LINE(29);
  ui__ui_append(t, hero_top, sub);
  BEN_TRACE_LINE(30);
  ui__ui_append(t, hero, hero_top);
  BEN_TRACE_LINE(31);
  ui__ui_append(t, hero, ui__ui_divider(t, false));
  BEN_TRACE_LINE(33);
  if ((!ctl.preview_lines.empty())) {
    int64_t li = static_cast<int64_t>(0LL);
    { auto __ben_iter = ctl.preview_lines;
    for (const auto& ln : __ben_iter) {
      if ((li >= static_cast<int64_t>(12LL))) {
        break;
      }
      auto ll = ui__ui_label(t, ln, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
      ui__ui_set_font(t, ll, static_cast<int64_t>(12LL), false);
      ui__ui_set_fg(t, ll, th.fg_muted);
      ui__ui_append(t, hero, ll);
      li += static_cast<int64_t>(1LL);
    } }
  } else {
    auto center_lbl = ui__ui_label(t, target_path, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
    ui__ui_set_align(t, center_lbl, static_cast<int64_t>(1LL));
    ui__ui_set_fg(t, center_lbl, th.fg_muted);
    ui__ui_append(t, hero, center_lbl);
  }
  BEN_TRACE_LINE(49);
  auto act_row = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(50);
  ui__ui_append(t, act_row, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(51);
  auto ql_btn = ui__ui_pill_button(t, ben::String("Quick Look"), static_cast<int64_t>(104LL), static_cast<int64_t>(28LL), true, true, ben::String("sheet:quicklook"));
  BEN_TRACE_LINE(52);
  auto info_btn = ui__ui_pill_button(t, ben::String("Get Info"), static_cast<int64_t>(90LL), static_cast<int64_t>(28LL), false, true, ben::String("sheet:info"));
  BEN_TRACE_LINE(53);
  ui__ui_append(t, act_row, ql_btn);
  BEN_TRACE_LINE(54);
  ui__ui_append(t, act_row, info_btn);
  BEN_TRACE_LINE(55);
  ui__ui_append(t, hero, act_row);
  BEN_TRACE_LINE(56);
  ui__ui_append(t, wrap, hero);
  BEN_TRACE_LINE(58);
  auto strip = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(76LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(59);
  ui__ui_set_bg(t, strip, th.header_bg);
  BEN_TRACE_LINE(60);
  ui__ui_set_radius(t, strip, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(61);
  int64_t fi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(62);
  { auto __ben_iter = lst.entries;
  for (const auto& e : __ben_iter) {
    if ((fi >= static_cast<int64_t>(8LL))) {
      break;
    }
    auto is_sel = (e.full_path == sel_path);
    auto cell = ui__ui_column(t, static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(96LL), static_cast<int64_t>(0LL));
    ui__ui_set_radius(t, cell, static_cast<int64_t>(8LL));
    ui__ui_set_action(t, cell, (ben::String("sel:") + e.full_path));
    if (is_sel) {
      ui__ui_set_bg(t, cell, th.accent);
    } else {
      ui__ui_set_bg(t, cell, th.pill_bg);
    }
    auto ispec = ben::String("@icon:document-open-folder-symbolic");
    if ((!e.is_dir)) {
      ispec = ben::String("@icon:document-open-symbolic");
    }
    auto ico = ui__ui_label(t, ispec, static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
    ui__ui_set_align(t, ico, static_cast<int64_t>(1LL));
    ui__ui_set_fg(t, ico, th.fg);
    auto nm = ui__ui_label(t, e.name, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, nm, static_cast<int64_t>(11LL), is_sel);
    ui__ui_set_align(t, nm, static_cast<int64_t>(1LL));
    ui__ui_set_fg(t, nm, th.fg);
    ui__ui_append(t, cell, ico);
    ui__ui_append(t, cell, nm);
    ui__ui_append(t, strip, cell);
    fi += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(87);
  ui__ui_append(t, wrap, strip);
  BEN_TRACE_LINE(88);
  return wrap;
}

