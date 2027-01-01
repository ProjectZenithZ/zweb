#include <stdint.h>
#include <stdio.h>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>

void zweb_dom_init_root(void) { EM_ASM({ if (window.__zwebCore) window.__zwebCore.initRoot(); }); }
void zweb_dom_set_bg(const char *c) { EM_ASM({ document.body.style.background = UTF8ToString($0); }, c); }
void zweb_dom_set_title(const char *t) { EM_ASM({ document.title = UTF8ToString($0); }, t); }
void zweb_dom_create(int64_t id, int64_t p, const char *t) {
    EM_ASM({ if (window.__zwebCore) window.__zwebCore.create($0, $1, UTF8ToString($2)); }, (int)id, (int)p, t);
}
void zweb_dom_create_text(int64_t id, int64_t p, const char *t) {
    EM_ASM({ if (window.__zwebCore) window.__zwebCore.createText($0, $1, UTF8ToString($2)); }, (int)id, (int)p, t);
}
void zweb_dom_set_text(int64_t id, const char *t) {
    EM_ASM({ if (window.__zwebCore) window.__zwebCore.setText($0, UTF8ToString($1)); }, (int)id, t);
}
void zweb_dom_set_attr(int64_t id, const char *k, const char *v) {
    EM_ASM({ if (window.__zwebCore) window.__zwebCore.setAttr($0, UTF8ToString($1), UTF8ToString($2)); }, (int)id, k, v);
}
void zweb_dom_remove_attr(int64_t id, const char *k) {
    EM_ASM({ if (window.__zwebCore) window.__zwebCore.removeAttr($0, UTF8ToString($1)); }, (int)id, k);
}
void zweb_dom_remove(int64_t id) {
    EM_ASM({ if (window.__zwebCore) window.__zwebCore.remove($0); }, (int)id);
}
void zweb_dom_bind_event(int64_t id, const char *ev, int64_t hid) {
    EM_ASM({ if (window.__zwebCore) window.__zwebCore.bindEvent($0, UTF8ToString($1), $2); }, (int)id, ev, (int)hid);
}
int64_t zweb_dom_poll_event_target(void) {
    return (int64_t)EM_ASM_INT({ return window.__zwebCore ? window.__zwebCore.pollEventTarget() : -1; });
}
int64_t zweb_dom_last_event_kind(void) {
    return (int64_t)EM_ASM_INT({ return window.__zwebCore ? window.__zwebCore.lastEv.kind : 0; });
}
double zweb_dom_last_event_rel_x(void) {
    return EM_ASM_DOUBLE({ return window.__zwebCore ? window.__zwebCore.lastEv.relX : 0; });
}
double zweb_dom_last_event_rel_y(void) {
    return EM_ASM_DOUBLE({ return window.__zwebCore ? window.__zwebCore.lastEv.relY : 0; });
}
int64_t zweb_dom_last_event_int_val(void) {
    return (int64_t)EM_ASM_INT({ return window.__zwebCore ? window.__zwebCore.lastEv.intVal : 0; });
}
static char zweb_ev_str_buf[4096];
const char *zweb_dom_last_event_str_val(void) {
    int ok = EM_ASM_INT({
        if (!window.__zwebCore || !window.__zwebCore.lastEv || !window.__zwebCore.lastEv.strVal) return 0;
        stringToUTF8(window.__zwebCore.lastEv.strVal, $0, $1);
        return 1;
    }, zweb_ev_str_buf, (int)sizeof(zweb_ev_str_buf));
    return ok ? zweb_ev_str_buf : "";
}
void zweb_io_open_file_picker(const char *accept) {
    EM_ASM({ if (window.__zwebCore) window.__zwebCore.openFilePicker(UTF8ToString($0)); }, accept);
}
void zweb_io_download_bytes(const char *name, int64_t ptr, int64_t len, const char *mime) {
    EM_ASM({
        if (window.__zwebCore) window.__zwebCore.downloadBytes(UTF8ToString($0), $1, $2, UTF8ToString($3));
    }, name, (int)ptr, (int)len, mime);
}
void zweb_loop_sleep_ms(int64_t ms) { emscripten_sleep((unsigned int)(ms < 0 ? 0 : ms)); }
void zweb_loop_log(const char *msg) { EM_ASM({ console.log("[zweb]", UTF8ToString($0)); }, msg); }

int64_t zweb_c2d_begin(const char *sel) {
    return (int64_t)EM_ASM_INT({ return window.__zwebC2d ? window.__zwebC2d.begin(UTF8ToString($0)) : 0; }, sel);
}
double zweb_c2d_width(void) { return EM_ASM_DOUBLE({ return window.__zwebC2d ? window.__zwebC2d.w : 0; }); }
double zweb_c2d_height(void) { return EM_ASM_DOUBLE({ return window.__zwebC2d ? window.__zwebC2d.h : 0; }); }
void zweb_c2d_clear(void) { EM_ASM({ if (window.__zwebC2d) window.__zwebC2d.clear(); }); }
void zweb_c2d_set_fill(const char *c) { EM_ASM({ if (window.__zwebC2d) window.__zwebC2d.setFill(UTF8ToString($0)); }, c); }
void zweb_c2d_fill_rect(double x, double y, double w, double h) {
    EM_ASM({ if (window.__zwebC2d) window.__zwebC2d.fillRect($0, $1, $2, $3); }, x, y, w, h);
}
void zweb_c2d_set_stroke(const char *c) { EM_ASM({ if (window.__zwebC2d) window.__zwebC2d.setStroke(UTF8ToString($0)); }, c); }
void zweb_c2d_set_line_width(double w) { EM_ASM({ if (window.__zwebC2d) window.__zwebC2d.setLineWidth($0); }, w); }
void zweb_c2d_stroke_line(double x1, double y1, double x2, double y2) {
    EM_ASM({ if (window.__zwebC2d) window.__zwebC2d.strokeLine($0, $1, $2, $3); }, x1, y1, x2, y2);
}
void zweb_c2d_end(void) { EM_ASM({ if (window.__zwebC2d) window.__zwebC2d.end(); }); }
double zweb_now_ms(void) { return EM_ASM_DOUBLE({ return performance.now(); }); }

void zweb_cache_fetch_to_fs(const char *url, const char *cacheName, const char *fsPath) {
    EM_ASM({
        if (window.__zwebCache) window.__zwebCache.fetchToFs(UTF8ToString($0), UTF8ToString($1), UTF8ToString($2));
    }, url, cacheName, fsPath);
}
int64_t zweb_cache_poll_progress(void) {
    return (int64_t)EM_ASM_INT({ return window.__zwebCache ? window.__zwebCache.pct : -1; });
}
int64_t zweb_cache_is_ready(void) {
    return (int64_t)EM_ASM_INT({ return (window.__zwebCache && window.__zwebCache.ready) ? 1 : 0; });
}
void zweb_fetch_start(const char *url) {
    EM_ASM({ if (window.__zwebFetch) window.__zwebFetch.start(UTF8ToString($0)); }, url);
}
void zweb_fetch_request(const char *tag, const char *url, const char *method, const char *auth, const char *body) {
    EM_ASM({
        if (window.__zwebFetch) {
            window.__zwebFetch.request(UTF8ToString($0), UTF8ToString($1), UTF8ToString($2), UTF8ToString($3), UTF8ToString($4));
        }
    }, tag, url, method, auth, body);
}
void zweb_copy_text(const char *text) {
    EM_ASM({
        if (navigator.clipboard) navigator.clipboard.writeText(UTF8ToString($0)).catch(function(){});
    }, text);
}
void zweb_open_url(const char *url) {
    EM_ASM({ window.open(UTF8ToString($0), '_blank', 'noopener,noreferrer'); }, url);
}
static char zweb_storage_buf[8192];
const char *zweb_storage_get(const char *key) {
    int ok = EM_ASM_INT({
        try {
            var v = window.localStorage.getItem(UTF8ToString($0));
            if (v === null || v === undefined) return 0;
            stringToUTF8(String(v), $1, $2);
            return 1;
        } catch (e) {
            return 0;
        }
    }, key, zweb_storage_buf, (int)sizeof(zweb_storage_buf));
    return ok ? zweb_storage_buf : "";
}
void zweb_storage_set(const char *key, const char *val) {
    EM_ASM({
        try {
            window.localStorage.setItem(UTF8ToString($0), UTF8ToString($1));
        } catch (e) {}
    }, key, val);
}
void zweb_storage_remove(const char *key) {
    EM_ASM({
        try {
            window.localStorage.removeItem(UTF8ToString($0));
        } catch (e) {}
    }, key);
}
void zweb_ui_push(int64_t kind, const char *val, const char *extra) {
    EM_ASM({
        window.__zwebUiQ = window.__zwebUiQ || [];
        window.__zwebUiQ.push({ k: $0, v: UTF8ToString($1), e: UTF8ToString($2) });
    }, (int)kind, val, extra);
}
int64_t zweb_ui_poll_kind(void) {
    return (int64_t)EM_ASM_INT({
        if (!window.__zwebUiQ || window.__zwebUiQ.length === 0) return 0;
        window.__zwebUiLast = window.__zwebUiQ.shift();
        return window.__zwebUiLast.k || 0;
    });
}
static char zweb_ui_vbuf[4096];
static char zweb_ui_ebuf[4096];
const char *zweb_ui_last_val(void) {
    int ok = EM_ASM_INT({
        if (!window.__zwebUiLast || !window.__zwebUiLast.v) return 0;
        stringToUTF8(window.__zwebUiLast.v, $0, $1);
        return 1;
    }, zweb_ui_vbuf, (int)sizeof(zweb_ui_vbuf));
    return ok ? zweb_ui_vbuf : "";
}
const char *zweb_ui_last_extra(void) {
    int ok = EM_ASM_INT({
        if (!window.__zwebUiLast || !window.__zwebUiLast.e) return 0;
        stringToUTF8(window.__zwebUiLast.e, $0, $1);
        return 1;
    }, zweb_ui_ebuf, (int)sizeof(zweb_ui_ebuf));
    return ok ? zweb_ui_ebuf : "";
}
static char zweb_path_buf[4096];
static char zweb_search_buf[4096];
const char *zweb_route_pathname(void) {
    int ok = EM_ASM_INT({
        var p = window.__zwebRoute ? window.__zwebRoute.pathname() : "/";
        stringToUTF8(p, $0, $1);
        return 1;
    }, zweb_path_buf, (int)sizeof(zweb_path_buf));
    return ok ? zweb_path_buf : "/";
}
const char *zweb_route_search(void) {
    int ok = EM_ASM_INT({
        var s = window.__zwebRoute ? window.__zwebRoute.search() : "";
        stringToUTF8(s, $0, $1);
        return 1;
    }, zweb_search_buf, (int)sizeof(zweb_search_buf));
    return ok ? zweb_search_buf : "";
}
void zweb_route_push(const char *url) {
    EM_ASM({ if (window.__zwebRoute) window.__zwebRoute.push(UTF8ToString($0)); }, url);
}
void zweb_route_replace(const char *url) {
    EM_ASM({ if (window.__zwebRoute) window.__zwebRoute.replace(UTF8ToString($0)); }, url);
}
int64_t zweb_route_poll_changed(void) {
    return (int64_t)EM_ASM_INT({ return window.__zwebRoute ? window.__zwebRoute.pollDirty() : 0; });
}
static char zweb_fetch_buf[262144];
const char *zweb_fetch_poll(void) {
    int ready = EM_ASM_INT({
        if (!window.__zwebFetch || !window.__zwebFetch.queue || window.__zwebFetch.queue.length === 0) return 0;
        var text = window.__zwebFetch.queue.shift() || "";
        stringToUTF8(text, $0, $1);
        return 1;
    }, zweb_fetch_buf, (int)sizeof(zweb_fetch_buf));
    return ready ? zweb_fetch_buf : "";
}
#else
void zweb_dom_init_root(void) {}
void zweb_dom_set_bg(const char *c) { (void)c; }
void zweb_dom_set_title(const char *t) { (void)t; }
void zweb_dom_create(int64_t a, int64_t b, const char *c) { (void)a; (void)b; (void)c; }
void zweb_dom_create_text(int64_t a, int64_t b, const char *c) { (void)a; (void)b; (void)c; }
void zweb_dom_set_text(int64_t a, const char *b) { (void)a; (void)b; }
void zweb_dom_set_attr(int64_t a, const char *b, const char *c) { (void)a; (void)b; (void)c; }
void zweb_dom_remove_attr(int64_t a, const char *b) { (void)a; (void)b; }
void zweb_dom_remove(int64_t a) { (void)a; }
void zweb_dom_bind_event(int64_t a, const char *b, int64_t c) { (void)a; (void)b; (void)c; }
int64_t zweb_dom_poll_event_target(void) { return -1; }
int64_t zweb_dom_last_event_kind(void) { return 0; }
double zweb_dom_last_event_rel_x(void) { return 0.0; }
double zweb_dom_last_event_rel_y(void) { return 0.0; }
int64_t zweb_dom_last_event_int_val(void) { return 0; }
void zweb_io_open_file_picker(const char *a) { (void)a; }
void zweb_io_download_bytes(const char *a, int64_t b, int64_t c, const char *d) { (void)a; (void)b; (void)c; (void)d; }
void zweb_loop_sleep_ms(int64_t ms) { (void)ms; }
void zweb_loop_log(const char *msg) { if (msg) printf("[zweb] %s\n", msg); }
int64_t zweb_c2d_begin(const char *s) { (void)s; return 0; }
double zweb_c2d_width(void) { return 0.0; }
double zweb_c2d_height(void) { return 0.0; }
void zweb_c2d_clear(void) {}
void zweb_c2d_set_fill(const char *c) { (void)c; }
void zweb_c2d_fill_rect(double a, double b, double c, double d) { (void)a; (void)b; (void)c; (void)d; }
void zweb_c2d_set_stroke(const char *c) { (void)c; }
void zweb_c2d_set_line_width(double w) { (void)w; }
void zweb_c2d_stroke_line(double a, double b, double c, double d) { (void)a; (void)b; (void)c; (void)d; }
void zweb_c2d_end(void) {}
double zweb_now_ms(void) { return 0.0; }
void zweb_cache_fetch_to_fs(const char *a, const char *b, const char *c) { (void)a; (void)b; (void)c; }
int64_t zweb_cache_poll_progress(void) { return -1; }
int64_t zweb_cache_is_ready(void) { return 1; }
void zweb_fetch_start(const char *a) { (void)a; }
const char *zweb_fetch_poll(void) { return ""; }
#endif
