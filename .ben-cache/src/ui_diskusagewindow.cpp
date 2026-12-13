#include "ben_common.hpp"

int64_t ui_diskusagewindow__grove_disk_usage_window(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_diskusagewindow__grove_disk_usage_window", "src/ui_diskusagewindow.ben", 6);
  BEN_TRACE_LINE(7);
  auto wrap = ui__ui_column(t, static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(8);
  ui__ui_set_bg(t, wrap, th.bg);
  BEN_TRACE_LINE(10);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(11);
  ui__ui_set_bg(t, hdr, th.header_bg);
  BEN_TRACE_LINE(12);
  ui__ui_set_radius(t, hdr, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(13);
  auto ttl = ui__ui_label(t, (ben::String("Disk Usage — ") + ben::to_str(ctl.companion_path)), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(14);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(14LL), true);
  BEN_TRACE_LINE(15);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(16);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(17);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Disk Utility"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("companion:disk_utility")));
  BEN_TRACE_LINE(18);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Back to Files"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), true, true, ben::String("companion:close")));
  BEN_TRACE_LINE(19);
  ui__ui_append(t, wrap, hdr);
  BEN_TRACE_LINE(21);
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(22);
  ui__ui_set_bg(t, sv, th.card_bg);
  BEN_TRACE_LINE(23);
  ui__ui_set_border(t, sv, th.card_border);
  BEN_TRACE_LINE(24);
  ui__ui_set_radius(t, sv, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(25);
  { auto __ben_iter = ctl.du_items;
  for (const auto& it : __ben_iter) {
    auto row = ui__ui_row(t, static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL));
    auto nm = ui__ui_label(t, it.name, static_cast<int64_t>(220LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL));
    ui__ui_set_fg(t, nm, th.fg);
    auto bar = ui__ui_progress(t, it.pct, static_cast<int64_t>(8LL));
    ui__ui_set_bg(t, bar, th.divider);
    ui__ui_set_fg(t, bar, th.accent);
    auto bn = t.nodes[bar];
    bn.flex = static_cast<int64_t>(1LL);
    t.nodes.set(bar, bn);
    auto sz = ui__ui_label(t, it.size_str, static_cast<int64_t>(90LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL));
    ui__ui_set_align(t, sz, static_cast<int64_t>(2LL));
    ui__ui_set_fg(t, sz, th.fg_muted);
    ui__ui_append(t, row, nm);
    ui__ui_append(t, row, bar);
    ui__ui_append(t, row, sz);
    ui__ui_append(t, sv, row);
  } }
  BEN_TRACE_LINE(42);
  ui__ui_append(t, wrap, sv);
  BEN_TRACE_LINE(43);
  return wrap;
}

