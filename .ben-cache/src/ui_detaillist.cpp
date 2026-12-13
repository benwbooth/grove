#include "ben_common.hpp"

int64_t ui_detaillist__grove_detail_list(UiTree& t, const GroveController& ctl, const DirListing& lst, const ben::String& sel_path, int64_t scroll_y, const GroveTheme& th) {
  BEN_TRACE_FN("ui_detaillist__grove_detail_list", "src/ui_detaillist.ben", 7);
  BEN_TRACE_LINE(8);
  auto wrap = ui__ui_column(t, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(10);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(11);
  ui__ui_set_bg(t, hdr, th.header_bg);
  BEN_TRACE_LINE(12);
  if (ctl.selection_mode) {
    ui__ui_append(t, hdr, ui__ui_label(t, ben::String(""), static_cast<int64_t>(24LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL)));
  }
  BEN_TRACE_LINE(14);
  auto h_name = ui__ui_pill_button(t, ben::String("Name"), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), (ctl.sort_key == ben::String("name")), true, ben::String("sort:name"));
  BEN_TRACE_LINE(15);
  ui__ui_set_bg(t, h_name, ui__color_none());
  BEN_TRACE_LINE(16);
  ui__ui_set_align(t, h_name, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(17);
  auto hn = t.nodes[h_name];
  BEN_TRACE_LINE(18);
  hn.flex = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(19);
  t.nodes.set(h_name, hn);
  BEN_TRACE_LINE(20);
  auto h_size = ui__ui_pill_button(t, ben::String("Size"), static_cast<int64_t>(90LL), static_cast<int64_t>(22LL), (ctl.sort_key == ben::String("size")), true, ben::String("sort:size"));
  BEN_TRACE_LINE(21);
  ui__ui_set_bg(t, h_size, ui__color_none());
  BEN_TRACE_LINE(22);
  ui__ui_set_align(t, h_size, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(23);
  auto h_kind = ui__ui_pill_button(t, ben::String("Kind"), static_cast<int64_t>(130LL), static_cast<int64_t>(22LL), (ctl.sort_key == ben::String("kind")), true, ben::String("sort:kind"));
  BEN_TRACE_LINE(24);
  ui__ui_set_bg(t, h_kind, ui__color_none());
  BEN_TRACE_LINE(25);
  ui__ui_set_align(t, h_kind, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(26);
  ui__ui_append(t, hdr, h_name);
  BEN_TRACE_LINE(27);
  ui__ui_append(t, hdr, h_size);
  BEN_TRACE_LINE(28);
  ui__ui_append(t, hdr, h_kind);
  BEN_TRACE_LINE(29);
  ui__ui_append(t, wrap, hdr);
  BEN_TRACE_LINE(30);
  auto hdiv = ui__ui_divider(t, false);
  BEN_TRACE_LINE(31);
  ui__ui_set_bg(t, hdiv, th.divider);
  BEN_TRACE_LINE(32);
  ui__ui_append(t, wrap, hdiv);
  BEN_TRACE_LINE(34);
  auto sv = ui__ui_scroll(t, scroll_y, static_cast<int64_t>(4LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(35);
  int64_t idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(36);
  { auto __ben_iter = lst.entries;
  for (const auto& e : __ben_iter) {
    if ((idx >= static_cast<int64_t>(120LL))) {
      break;
    }
    auto is_sel = ((e.full_path == sel_path) || ben::contains_any(ctl.selected_paths, e.full_path));
    auto row = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
    ui__ui_set_radius(t, row, static_cast<int64_t>(6LL));
    ui__ui_set_action(t, row, (ben::String("sel:") + e.full_path));
    if (is_sel) {
      ui__ui_set_bg(t, row, th.accent);
    } else {
      if (((idx % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL))) {
        ui__ui_set_bg(t, row, Color{static_cast<int64_t>(33LL), static_cast<int64_t>(34LL), static_cast<int64_t>(37LL), static_cast<int64_t>(255LL)});
      }
    }
    if (ctl.selection_mode) {
      auto chk = ui__ui_checkbox(t, ben::String(""), is_sel, (ben::String("sel:") + e.full_path));
      ui__ui_append(t, row, chk);
    }
    auto ico_spec = ben::String("@icon:document-open-folder-symbolic");
    auto ico_fg = th.folder_blue;
    if ((!e.is_dir)) {
      ico_spec = ben::String("@icon:document-open-symbolic");
      ico_fg = th.fg_muted;
    }
    auto ico = ui__ui_label(t, ico_spec, static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
    ui__ui_set_fg(t, ico, ico_fg);
    ui__ui_append(t, row, ico);
    auto nm = ui__ui_label(t, e.name, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
    ui__ui_set_font(t, nm, static_cast<int64_t>(13LL), false);
    if (is_sel) {
      ui__ui_set_fg(t, nm, Color{static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)});
    } else {
      ui__ui_set_fg(t, nm, th.fg);
    }
    ui__ui_append(t, row, nm);
    auto sz_txt = ben::String("--");
    if (((!e.is_dir) && (e.size > static_cast<int64_t>(0LL)))) {
      sz_txt = core_fs__grove_format_size(e.size);
    }
    auto sz_lbl = ui__ui_label(t, sz_txt, static_cast<int64_t>(90LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, sz_lbl, static_cast<int64_t>(12LL), false);
    ui__ui_set_align(t, sz_lbl, static_cast<int64_t>(2LL));
    if (is_sel) {
      ui__ui_set_fg(t, sz_lbl, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(245LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)});
    } else {
      ui__ui_set_fg(t, sz_lbl, th.fg_muted);
    }
    ui__ui_append(t, row, sz_lbl);
    auto k_lbl = ui__ui_label(t, e.kind, static_cast<int64_t>(130LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, k_lbl, static_cast<int64_t>(12LL), false);
    if (is_sel) {
      ui__ui_set_fg(t, k_lbl, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(245LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)});
    } else {
      ui__ui_set_fg(t, k_lbl, th.fg_muted);
    }
    ui__ui_append(t, row, k_lbl);
    ui__ui_append(t, sv, row);
    idx += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(92);
  ui__ui_append(t, wrap, sv);
  BEN_TRACE_LINE(93);
  return wrap;
}

