#include "ben_common.hpp"

int64_t ui_archivewindow__grove_archive_window(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_archivewindow__grove_archive_window", "src/ui_archivewindow.ben", 7);
  BEN_TRACE_LINE(8);
  auto wrap = ui__ui_column(t, static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(9);
  ui__ui_set_bg(t, wrap, th.bg);
  BEN_TRACE_LINE(11);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(12);
  ui__ui_set_bg(t, hdr, th.header_bg);
  BEN_TRACE_LINE(13);
  ui__ui_set_radius(t, hdr, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(14);
  auto title = ben::String("Grove Archiver");
  BEN_TRACE_LINE(15);
  if ((!ctl.companion_path.empty())) {
    title = (ben::String("Grove Archiver — ") + ben::to_str(core_fs__grove_basename(ctl.companion_path)));
  }
  BEN_TRACE_LINE(17);
  auto ttl = ui__ui_label(t, title, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(18);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(14LL), true);
  BEN_TRACE_LINE(19);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(20);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(21);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Extract"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), true, true, ben::String("archive:extract")));
  BEN_TRACE_LINE(22);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Test"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("archive:test")));
  BEN_TRACE_LINE(23);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Compress"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("archive:compress")));
  BEN_TRACE_LINE(24);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Back to Files"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("companion:close")));
  BEN_TRACE_LINE(25);
  ui__ui_append(t, wrap, hdr);
  BEN_TRACE_LINE(27);
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(28);
  ui__ui_set_bg(t, sv, th.card_bg);
  BEN_TRACE_LINE(29);
  ui__ui_set_border(t, sv, th.card_border);
  BEN_TRACE_LINE(30);
  ui__ui_set_radius(t, sv, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(31);
  if (ctl.archive_entries.empty()) {
    ui__ui_append(t, sv, ui__ui_label(t, ben::String("Open an archive (.zip, .tar.*, .7z, .rar, .iso) to browse its entries."), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL)));
  } else {
    int64_t i = static_cast<int64_t>(0LL);
    { auto __ben_iter = ctl.archive_entries;
    for (const auto& ae : __ben_iter) {
      if ((i >= static_cast<int64_t>(80LL))) {
        break;
      }
      auto row = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL));
      auto nm = ui__ui_label(t, ae.name, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
      ui__ui_set_fg(t, nm, th.fg);
      auto kd = ui__ui_label(t, ae.kind, static_cast<int64_t>(120LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
      ui__ui_set_fg(t, kd, th.fg_muted);
      auto sz = ui__ui_label(t, core_fs__grove_format_size(ae.size), static_cast<int64_t>(90LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
      ui__ui_set_align(t, sz, static_cast<int64_t>(2LL));
      ui__ui_set_fg(t, sz, th.fg_muted);
      ui__ui_append(t, row, nm);
      ui__ui_append(t, row, kd);
      ui__ui_append(t, row, sz);
      ui__ui_append(t, sv, row);
      i += static_cast<int64_t>(1LL);
    } }
  }
  BEN_TRACE_LINE(51);
  ui__ui_append(t, wrap, sv);
  BEN_TRACE_LINE(52);
  return wrap;
}

