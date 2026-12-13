#include "ben_common.hpp"

int64_t run_grove() {
  BEN_TRACE_FN("run_grove", "src/main.ben", 9);
  BEN_TRACE_LINE(10);
  auto parsed = cli__grove_parse_cli(ben::cli_args());
  BEN_TRACE_LINE(11);
  if (parsed.handled_and_exit) {
    return parsed.exit_code;
  }
  BEN_TRACE_LINE(14);
  auto ctl = controller__grove_controller_new();
  BEN_TRACE_LINE(15);
  cli__grove_apply_cli(ctl, parsed);
  BEN_TRACE_LINE(17);
  int64_t win_w = static_cast<int64_t>(1200LL);
  BEN_TRACE_LINE(18);
  int64_t win_h = static_cast<int64_t>(740LL);
  BEN_TRACE_LINE(19);
  int64_t scroll_y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(21);
  if (ui__ui_window_open_app(ben::String("Grove"), ben::String("grove"), true)) {
    auto init_w = ui__ui_window_width();
    auto init_h = ui__ui_window_height();
    if (((init_w >= static_cast<int64_t>(640LL)) && (init_h >= static_cast<int64_t>(480LL)))) {
      win_w = ben::move(init_w);
      win_h = ben::move(init_h);
    }
    auto canvas = ui__ui_canvas_new(win_w, win_h);
    while ((!ctl.should_quit)) {
      auto ids = ui_main_window__qml_grove_window(ctl, win_w, win_h, scroll_y);
      if (((ids.scroll_id >= static_cast<int64_t>(0LL)) && (ids.scroll_id < __ben_field_or_len(ids.tree.nodes)))) {
        scroll_y = ids.tree.nodes[ids.scroll_id].value;
      }
      ui__ui_render_tree_hovered(canvas, ids.tree, ctl.hovered_action);
      (void)(ui__ui_window_present(canvas));
      auto ev = ui__ui_window_wait_event();
      if ((ev < static_cast<int64_t>(0LL))) {
        ctl.should_quit = true;
      } else {
        if ((ev == static_cast<int64_t>(1LL))) {
          auto act = ui__ui_hit_test(ids.tree, ui__ui_mouse_x(), ui__ui_mouse_y());
          bridge__grove_bridge_dispatch(ctl, act);
        } else {
          if ((ev == static_cast<int64_t>(2LL))) {
            auto nw = ui__ui_window_width();
            auto nh = ui__ui_window_height();
            if (((nw >= static_cast<int64_t>(640LL)) && (nh >= static_cast<int64_t>(480LL)))) {
              win_w = nw;
              win_h = nh;
              ui__ui_canvas_resize(canvas, win_w, win_h);
            }
          } else {
            if ((ev == static_cast<int64_t>(3LL))) {
              scroll_y = (scroll_y + ui__ui_scroll_dy());
              if ((scroll_y < static_cast<int64_t>(0LL))) {
                scroll_y = static_cast<int64_t>(0LL);
              }
            } else {
              if ((ev == static_cast<int64_t>(4LL))) {
                (void)(bridge__grove_handle_key(ctl, ui__ui_key_code(), ui__ui_key_char()));
              } else {
                if ((ev == static_cast<int64_t>(5LL))) {
                  ctl.hovered_action = ui__ui_hit_test(ids.tree, ui__ui_mouse_x(), ui__ui_mouse_y());
                }
              }
            }
          }
        }
      }
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(57);
  return cli__grove_run_headless(ctl, parsed);
}

