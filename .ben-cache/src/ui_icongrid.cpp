#include "ben_common.hpp"

int64_t ui_icongrid__grove_icon_grid(UiTree& t, const GroveController& ctl, const DirListing& lst, const ben::String& sel_path, int64_t scroll_y, const GroveTheme& th) {
  BEN_TRACE_FN("ui_icongrid__grove_icon_grid", "src/ui_icongrid.ben", 7);
  BEN_TRACE_LINE(8);
  auto sv = ui__ui_scroll(t, scroll_y, static_cast<int64_t>(14LL), static_cast<int64_t>(10LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(9);
  auto flow = ui__ui_flow(t, static_cast<int64_t>(12LL), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(11);
  int64_t tile_w = static_cast<int64_t>(112LL);
  BEN_TRACE_LINE(12);
  int64_t ico_sz = static_cast<int64_t>(44LL);
  BEN_TRACE_LINE(13);
  if ((ctl.icon_size >= static_cast<int64_t>(96LL))) {
    tile_w = static_cast<int64_t>(136LL);
    ico_sz = static_cast<int64_t>(56LL);
  } else {
    if ((ctl.icon_size <= static_cast<int64_t>(48LL))) {
      tile_w = static_cast<int64_t>(96LL);
      ico_sz = static_cast<int64_t>(34LL);
    }
  }
  BEN_TRACE_LINE(20);
  int64_t idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(21);
  { auto __ben_iter = lst.entries;
  for (const auto& e : __ben_iter) {
    if ((idx >= static_cast<int64_t>(80LL))) {
      break;
    }
    auto is_sel = ((e.full_path == sel_path) || ben::contains_any(ctl.selected_paths, e.full_path));
    auto tile = ui__ui_column(t, static_cast<int64_t>(4LL), static_cast<int64_t>(8LL), tile_w, static_cast<int64_t>(0LL));
    ui__ui_set_radius(t, tile, static_cast<int64_t>(10LL));
    ui__ui_set_action(t, tile, (ben::String("sel:") + e.full_path));
    if (is_sel) {
      ui__ui_set_bg(t, tile, th.accent);
    } else {
      ui__ui_set_bg(t, tile, ui__color_none());
    }
    if (ctl.selection_mode) {
      auto chk = ui__ui_checkbox(t, ben::String(""), is_sel, (ben::String("sel:") + e.full_path));
      ui__ui_append(t, tile, chk);
    }
    auto icon_spec = ben::String("@icon:document-open-folder-symbolic");
    auto icon_fg = th.folder_blue;
    if ((!e.is_dir)) {
      icon_spec = ben::String("@icon:document-new-symbolic|document-open-symbolic");
      icon_fg = th.fg_muted;
    }
    auto ico_row = ui__ui_row(t, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ico_sz, static_cast<int64_t>(0LL));
    auto ico = ui__ui_label(t, icon_spec, ico_sz, ico_sz, static_cast<int64_t>(1LL));
    ui__ui_set_fg(t, ico, icon_fg);
    ui__ui_set_align(t, ico, static_cast<int64_t>(1LL));
    ui__ui_append(t, ico_row, ico);
    ui__ui_append(t, tile, ico_row);
    auto lbl = ui__ui_label(t, e.name, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, lbl, static_cast<int64_t>(12LL), is_sel);
    ui__ui_set_align(t, lbl, static_cast<int64_t>(1LL));
    if (is_sel) {
      ui__ui_set_fg(t, lbl, Color{static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)});
    } else {
      ui__ui_set_fg(t, lbl, th.fg);
    }
    ui__ui_append(t, tile, lbl);
    ui__ui_append(t, flow, tile);
    idx += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(60);
  ui__ui_append(t, sv, flow);
  BEN_TRACE_LINE(61);
  return sv;
}

