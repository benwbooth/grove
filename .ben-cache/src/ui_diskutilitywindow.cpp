#include "ben_common.hpp"

int64_t ui_diskutilitywindow__grove_disk_utility_window(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_diskutilitywindow__grove_disk_utility_window", "src/ui_diskutilitywindow.ben", 6);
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
  auto ttl = ui__ui_label(t, (ben::String("Grove Disk Utility — ") + ben::to_str(__ben_field_or_len(ctl.disks)) + ben::String(" Disk(s)")), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(14);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(14LL), true);
  BEN_TRACE_LINE(15);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(16);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(17);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Refresh"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("companion:disk_utility")));
  BEN_TRACE_LINE(18);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Disk Usage"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("companion:disk_usage")));
  BEN_TRACE_LINE(19);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Back to Files"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), true, true, ben::String("companion:close")));
  BEN_TRACE_LINE(20);
  ui__ui_append(t, wrap, hdr);
  BEN_TRACE_LINE(22);
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(10LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(23);
  { auto __ben_iter = ctl.disks;
  for (const auto& d : __ben_iter) {
    auto card = ui__ui_card(t, static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL));
    ui__ui_set_bg(t, card, th.card_bg);
    ui__ui_set_border(t, card, th.card_border);
    auto dh = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
    auto dm = ui__ui_label(t, (ben::to_str(d.model) + ben::String(" (") + ben::to_str(d.dev) + ben::String(")")), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
    ui__ui_set_font(t, dm, static_cast<int64_t>(13LL), true);
    ui__ui_set_fg(t, dm, th.fg);
    auto ds = ui__ui_label(t, (ben::to_str(d.size_str) + ben::String(" • ") + ben::to_str(d.table_type)), static_cast<int64_t>(150LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL));
    ui__ui_set_align(t, ds, static_cast<int64_t>(2LL));
    ui__ui_set_fg(t, ds, th.fg_muted);
    ui__ui_append(t, dh, dm);
    ui__ui_append(t, dh, ds);
    ui__ui_append(t, card, dh);
    auto meter_spec = ben::String("");
    int64_t pi = static_cast<int64_t>(0LL);
    { auto __ben_iter = d.parts;
    for (const auto& p : __ben_iter) {
      auto rgb = ben::String("10,132,255");
      if (((pi % static_cast<int64_t>(3LL)) == static_cast<int64_t>(1LL))) {
        rgb = ben::String("48,209,88");
      } else {
        if (((pi % static_cast<int64_t>(3LL)) == static_cast<int64_t>(2LL))) {
          rgb = ben::String("191,90,242");
        }
      }
      if ((!meter_spec.empty())) {
        meter_spec = (meter_spec + ben::String(";"));
      }
      meter_spec = (meter_spec + (ben::to_str(p.pct) + ben::String(":") + ben::to_str(rgb)));
      pi += static_cast<int64_t>(1LL);
    } }
    if (meter_spec.empty()) {
      meter_spec = ben::String("100:80,84,92");
    }
    meter_spec = (meter_spec + (ben::String("|") + ben::to_str(__ben_field_or_len(d.parts)) + ben::String(" part(s)")));
    auto m_id = ui__ui_mount(t, ui__ui_MeterBar(meter_spec, static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), Color{static_cast<int64_t>(42LL), static_cast<int64_t>(45LL), static_cast<int64_t>(50LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}));
    ui__ui_append(t, card, m_id);
    { auto __ben_iter = d.parts;
    for (const auto& p : __ben_iter) {
      auto prow = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(2LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL));
      auto pl = ui__ui_label(t, (ben::to_str(p.dev) + ben::String("  ") + ben::to_str(p.fs_type) + ben::String("  ") + ben::to_str(p.label)), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
      ui__ui_set_font(t, pl, static_cast<int64_t>(12LL), false);
      ui__ui_set_fg(t, pl, th.fg);
      auto pm = ui__ui_label(t, p.mount, static_cast<int64_t>(180LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
      ui__ui_set_font(t, pm, static_cast<int64_t>(11LL), false);
      ui__ui_set_fg(t, pm, th.fg_muted);
      auto ps = ui__ui_label(t, p.size_str, static_cast<int64_t>(90LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
      ui__ui_set_align(t, ps, static_cast<int64_t>(2LL));
      ui__ui_set_fg(t, ps, th.fg_muted);
      ui__ui_append(t, prow, pl);
      ui__ui_append(t, prow, pm);
      ui__ui_append(t, prow, ps);
      ui__ui_append(t, card, prow);
    } }
    ui__ui_append(t, sv, card);
  } }
  BEN_TRACE_LINE(72);
  ui__ui_append(t, wrap, sv);
  BEN_TRACE_LINE(73);
  return wrap;
}

