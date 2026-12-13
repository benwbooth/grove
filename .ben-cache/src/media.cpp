#include "ben_common.hpp"

int64_t media___open_any(const ben::Array<ben::String>& names) {
  BEN_TRACE_FN("media___open_any", "/home/ben/src/benos/benlang/stdlib/media.ben", 28);
  BEN_TRACE_LINE(29);
  {
    { auto __ben_iter = names;
    for (const auto& nm : __ben_iter) {
      auto h = ben::ffi_dlopen(nm);
      if ((h != static_cast<int64_t>(0LL))) {
        return h;
      }
    } }
  }
  BEN_TRACE_LINE(34);
  return static_cast<int64_t>(0LL);
}

MpvInfo media__mpv_probe() {
  BEN_TRACE_FN("media__mpv_probe", "/home/ben/src/benos/benlang/stdlib/media.ben", 37);
  BEN_TRACE_LINE(38);
  int64_t h = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(39);
  int64_t ver = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(40);
  auto ok = false;
  BEN_TRACE_LINE(41);
  {
    h = media___open_any(ben::make_arr_or_tup(ben::String("libmpv.so.2"), ben::String("libmpv.so.1"), ben::String("libmpv.so")));
    if ((h != static_cast<int64_t>(0LL))) {
      auto fn_ver = ben::ffi_dlsym(h, ben::String("mpv_client_api_version"));
      auto fn_create = ben::ffi_dlsym(h, ben::String("mpv_create"));
      if (((fn_ver != static_cast<int64_t>(0LL)) && (fn_create != static_cast<int64_t>(0LL)))) {
        ver = ben::ffi_call0(fn_ver);
        ok = true;
      }
    }
  }
  BEN_TRACE_LINE(49);
  auto lp = ben::String("");
  BEN_TRACE_LINE(50);
  if (ok) {
    lp = ben::String("libmpv.so");
  }
  BEN_TRACE_LINE(52);
  return MpvInfo{ok, ben::move(lp), ver, h};
}

MpvPlayer media__mpv_open() {
  BEN_TRACE_FN("media__mpv_open", "/home/ben/src/benos/benlang/stdlib/media.ben", 59);
  BEN_TRACE_LINE(60);
  auto info = media__mpv_probe();
  BEN_TRACE_LINE(61);
  if ((!info.available)) {
    return MpvPlayer{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false};
  }
  BEN_TRACE_LINE(63);
  int64_t ctx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(64);
  auto ready = false;
  BEN_TRACE_LINE(65);
  {
    auto fn_create = ben::ffi_dlsym(info.handle, ben::String("mpv_create"));
    auto fn_init = ben::ffi_dlsym(info.handle, ben::String("mpv_initialize"));
    if (((fn_create != static_cast<int64_t>(0LL)) && (fn_init != static_cast<int64_t>(0LL)))) {
      ctx = ben::ffi_call0(fn_create);
      if ((ctx != static_cast<int64_t>(0LL))) {
        auto rc = ben::ffi_call1(fn_init, ctx);
        ready = (rc == static_cast<int64_t>(0LL));
      }
    }
  }
  BEN_TRACE_LINE(73);
  return MpvPlayer{info.handle, ctx, ready};
}

int64_t media__mpv_command(const MpvPlayer& p, const ben::String& cmd) {
  BEN_TRACE_FN("media__mpv_command", "/home/ben/src/benos/benlang/stdlib/media.ben", 75);
  BEN_TRACE_LINE(76);
  if (((!p.ready) || (p.ctx == static_cast<int64_t>(0LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(78);
  auto fn_cmd = ben::ffi_dlsym(p.lib_handle, ben::String("mpv_command_string"));
  if ((fn_cmd == static_cast<int64_t>(0LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  return ben::ffi_call2(fn_cmd, p.ctx, ben::ffi_cstr(cmd));
}

int64_t media__mpv_set_prop(const MpvPlayer& p, const ben::String& name, const ben::String& val) {
  BEN_TRACE_FN("media__mpv_set_prop", "/home/ben/src/benos/benlang/stdlib/media.ben", 84);
  BEN_TRACE_LINE(85);
  if (((!p.ready) || (p.ctx == static_cast<int64_t>(0LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(87);
  auto fn_set = ben::ffi_dlsym(p.lib_handle, ben::String("mpv_set_property_string"));
  if ((fn_set == static_cast<int64_t>(0LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  return ben::ffi_call3(fn_set, p.ctx, ben::ffi_cstr(name), ben::ffi_cstr(val));
}

void media__mpv_close(MpvPlayer& p) {
  BEN_TRACE_FN("media__mpv_close", "/home/ben/src/benos/benlang/stdlib/media.ben", 93);
  BEN_TRACE_LINE(94);
  if (((p.ctx != static_cast<int64_t>(0LL)) && (p.lib_handle != static_cast<int64_t>(0LL)))) {
    {
      auto fn_destroy = ben::ffi_dlsym(p.lib_handle, ben::String("mpv_terminate_destroy"));
      if ((fn_destroy != static_cast<int64_t>(0LL))) {
        (void)(ben::ffi_call1(fn_destroy, p.ctx));
      }
    }
  }
  BEN_TRACE_LINE(99);
  p.ctx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(100);
  p.ready = false;
}

FfmpegInfo media__ffmpeg_probe() {
  BEN_TRACE_FN("media__ffmpeg_probe", "/home/ben/src/benos/benlang/stdlib/media.ben", 103);
  BEN_TRACE_LINE(104);
  int64_t fmt_v = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(105);
  int64_t cod_v = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(106);
  {
    auto hf = media___open_any(ben::make_arr_or_tup(ben::String("libavformat.so.61"), ben::String("libavformat.so.60"), ben::String("libavformat.so.59"), ben::String("libavformat.so")));
    if ((hf != static_cast<int64_t>(0LL))) {
      auto fn_fv = ben::ffi_dlsym(hf, ben::String("avformat_version"));
      if ((fn_fv != static_cast<int64_t>(0LL))) {
        fmt_v = ben::ffi_call0(fn_fv);
      }
    }
    auto hc = media___open_any(ben::make_arr_or_tup(ben::String("libavcodec.so.61"), ben::String("libavcodec.so.60"), ben::String("libavcodec.so.59"), ben::String("libavcodec.so")));
    if ((hc != static_cast<int64_t>(0LL))) {
      auto fn_cv = ben::ffi_dlsym(hc, ben::String("avcodec_version"));
      if ((fn_cv != static_cast<int64_t>(0LL))) {
        cod_v = ben::ffi_call0(fn_cv);
      }
    }
  }
  BEN_TRACE_LINE(117);
  return FfmpegInfo{((fmt_v > static_cast<int64_t>(0LL)) && (cod_v > static_cast<int64_t>(0LL))), fmt_v, cod_v};
}

TesseractInfo media__tesseract_probe() {
  BEN_TRACE_FN("media__tesseract_probe", "/home/ben/src/benos/benlang/stdlib/media.ben", 124);
  BEN_TRACE_LINE(125);
  int64_t h = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(126);
  auto ok = false;
  BEN_TRACE_LINE(127);
  {
    h = media___open_any(ben::make_arr_or_tup(ben::String("libtesseract.so.5"), ben::String("libtesseract.so.4"), ben::String("libtesseract.so")));
    if ((h != static_cast<int64_t>(0LL))) {
      auto fn_cr = ben::ffi_dlsym(h, ben::String("TessBaseAPICreate"));
      ok = (fn_cr != static_cast<int64_t>(0LL));
    }
  }
  BEN_TRACE_LINE(132);
  auto lp = ben::String("");
  BEN_TRACE_LINE(133);
  if (ok) {
    lp = ben::String("libtesseract.so");
  }
  BEN_TRACE_LINE(135);
  return TesseractInfo{ok, ben::move(lp), h};
}

