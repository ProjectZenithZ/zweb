  // Project Zenith zweb runtime: generic DOM host, Canvas 2D, File I/O, and Cache API
  (() => {
    const nodes = new Map();
    const handlers = new Map();
    const eventQueue = [];

    window.__zwebCore = {
      nodes,
      lastEv: { targetId: -1, kind: 0, relX: 0, relY: 0, intVal: 0 },
      onFilePicked: null,
      initRoot() {
        let root = document.getElementById('zreact-root');
        if (!root) {
          root = document.createElement('div');
          root.id = 'zreact-root';
          document.body.style.overflow = 'auto';
          document.body.appendChild(root);
        }
        nodes.set(0, root);
      },
      create(nodeId, parentId, tag) {
        if (tag === 'title') {
          nodes.set(nodeId, { __isTitle: true });
          return;
        }
        const svgTags = { svg: 1, path: 1, rect: 1, circle: 1, line: 1, polyline: 1, polygon: 1, g: 1 };
        const el = svgTags[tag]
          ? document.createElementNS('http://www.w3.org/2000/svg', tag)
          : document.createElement(tag);
        nodes.set(nodeId, el);
        (nodes.get(parentId) || nodes.get(0)).appendChild(el);
      },
      createText(nodeId, parentId, text) {
        const parent = nodes.get(parentId);
        if (parent && parent.__isTitle) {
          nodes.set(nodeId, { __isTitleText: true });
          if (text) document.title = text;
          return;
        }
        const el = document.createTextNode(text);
        nodes.set(nodeId, el);
        (parent || nodes.get(0)).appendChild(el);
      },
      setText(nodeId, text) {
        const el = nodes.get(nodeId);
        if (!el) return;
        if (el.__isTitleText) {
          document.title = text;
          return;
        }
        el.textContent = text;
      },
      setAttr(nodeId, key, value) {
        const el = nodes.get(nodeId);
        if (!el || el.nodeType !== 1) return;
        const svgAttrMap = { strokeWidth: 'stroke-width', strokeLinecap: 'stroke-linecap', strokeLinejoin: 'stroke-linejoin' };
        if (key === 'className') el.className = value;
        else if (key === 'value' && el.tagName === 'INPUT') el.value = value;
        else el.setAttribute(svgAttrMap[key] || key, value);
      },
      removeAttr(nodeId, key) {
        const el = nodes.get(nodeId);
        if (!el || el.nodeType !== 1) return;
        if (key === 'className') el.className = '';
        else el.removeAttribute(key);
      },
      remove(nodeId) {
        const el = nodes.get(nodeId);
        if (el && el.parentNode) el.parentNode.removeChild(el);
        nodes.delete(nodeId);
      },
      bindEvent(nodeId, eventName, handlerId) {
        const el = nodes.get(nodeId);
        if (!el) return;
        const domEvt = eventName.replace(/^on/, '').toLowerCase();
        const kind = domEvt === 'input' ? 1 : 0;
        const k = `${nodeId}:${domEvt}`;
        if (handlers.has(k)) el.removeEventListener(domEvt, handlers.get(k));
        const pushPosEvent = (e, grabOffsetY) => {
          let relX = 0, relY = 0;
          if (el.getBoundingClientRect && typeof e.clientX === 'number') {
            const r = el.getBoundingClientRect();
            if (r.width > 0) relX = Math.max(0, Math.min(1, (e.clientX - r.left) / r.width));
            if (r.height > 24 && el.getAttribute('dataDrag') === 'true') {
              const pad = 12;
              relY = Math.max(0, Math.min(1, (e.clientY - grabOffsetY - (r.top + pad)) / (r.height - pad * 2)));
            } else if (r.height > 0) {
              relY = Math.max(0, Math.min(1, (e.clientY - r.top) / r.height));
            }
          }
          const intVal = el.tagName === 'INPUT' ? Math.round(Number(el.value) || 0) : 0;
          const strVal = el.tagName === 'INPUT' ? (el.value || '') : '';
          if (eventQueue.length > 0 && eventQueue[eventQueue.length - 1].targetId === handlerId) {
            eventQueue[eventQueue.length - 1] = { targetId: handlerId, kind, relX, relY, intVal, strVal };
          } else {
            eventQueue.push({ targetId: handlerId, kind, relX, relY, intVal, strVal });
          }
        };
        const fn = (e) => {
          e.stopPropagation();
          if (el.getAttribute('dataDrag') === 'true') return;
          pushPosEvent(e, 0);
        };
        handlers.set(k, fn);
        el.addEventListener(domEvt, fn);
        if (domEvt === 'click' && !handlers.has(`${nodeId}:drag`)) {
          let dragging = false;
          let grabOffsetY = 0;
          const onDown = (e) => {
            if (el.getAttribute('dataDrag') !== 'true') return;
            e.stopPropagation();
            e.preventDefault();
            dragging = true;
            grabOffsetY = 0;
            // If user grabbed the fader cap itself, preserve their exact grab offset so it doesn't jump
            if (e.target && e.target !== el && e.target.getBoundingClientRect) {
              const cr = e.target.getBoundingClientRect();
              if (cr.height > 0 && cr.height < el.getBoundingClientRect().height * 0.5) {
                grabOffsetY = e.clientY - (cr.top + cr.height * 0.5);
              }
            }
            if (el.setPointerCapture) el.setPointerCapture(e.pointerId);
            pushPosEvent(e, grabOffsetY);
          };
          const onMove = (e) => {
            if (!dragging) return;
            e.stopPropagation();
            pushPosEvent(e, grabOffsetY);
          };
          const onUp = (e) => {
            if (!dragging) return;
            dragging = false;
            if (el.releasePointerCapture) { try { el.releasePointerCapture(e.pointerId); } catch (_) {} }
          };
          el.addEventListener('pointerdown', onDown);
          el.addEventListener('pointermove', onMove);
          el.addEventListener('pointerup', onUp);
          el.addEventListener('pointercancel', onUp);
          handlers.set(`${nodeId}:drag`, onDown);
        }
      },
      pollEventTarget() {
        if (eventQueue.length === 0) return -1;
        window.__zwebCore.lastEv = eventQueue.shift();
        return window.__zwebCore.lastEv.targetId;
      },
      openFilePicker(accept) {
        const input = document.createElement('input');
        input.type = 'file';
        if (accept) input.accept = accept;
        input.onchange = async () => {
          const file = input.files && input.files[0];
          if (!file) return;
          if (window.__zwebCore.onFilePicked) window.__zwebCore.onFilePicked(file);
        };
        input.click();
      },
      downloadBytes(fileName, ptr, byteLen, mimeType) {
        const bytes = new Uint8Array(window.Module.HEAPU8.buffer, ptr, byteLen);
        const blob = new Blob([bytes], { type: mimeType || 'application/octet-stream' });
        const url = URL.createObjectURL(blob);
        const a = document.createElement('a');
        a.href = url;
        a.download = fileName;
        a.click();
        setTimeout(() => URL.revokeObjectURL(url), 1000);
      },
    };

    let c2dCtx = null;
    window.__zwebC2d = {
      w: 0, h: 0,
      begin(sel) {
        const canvas = document.querySelector(sel);
        if (!canvas) return 0;
        const dpr = window.devicePixelRatio || 1;
        const w = canvas.clientWidth || 500;
        const h = canvas.clientHeight || 54;
        if (canvas.width !== Math.round(w * dpr) || canvas.height !== Math.round(h * dpr)) {
          canvas.width = Math.round(w * dpr);
          canvas.height = Math.round(h * dpr);
        }
        c2dCtx = canvas.getContext('2d');
        if (!c2dCtx) return 0;
        c2dCtx.save();
        c2dCtx.scale(dpr, dpr);
        window.__zwebC2d.w = w;
        window.__zwebC2d.h = h;
        return 1;
      },
      clear() { if (c2dCtx) c2dCtx.clearRect(0, 0, window.__zwebC2d.w, window.__zwebC2d.h); },
      setFill(c) { if (c2dCtx) c2dCtx.fillStyle = c; },
      fillRect(x, y, w, h) { if (c2dCtx) c2dCtx.fillRect(x, y, w, h); },
      setStroke(c) { if (c2dCtx) c2dCtx.strokeStyle = c; },
      setLineWidth(w) { if (c2dCtx) c2dCtx.lineWidth = w; },
      strokeLine(x1, y1, x2, y2) {
        if (!c2dCtx) return;
        c2dCtx.beginPath();
        c2dCtx.moveTo(x1, y1);
        c2dCtx.lineTo(x2, y2);
        c2dCtx.stroke();
      },
      end() { if (c2dCtx) { c2dCtx.restore(); c2dCtx = null; } },
    };

    window.__zwebCache = {
      pct: -1,
      ready: false,
      async fetchToFs(url, cacheName, fsPath) {
        if (window.__zwebCache.ready) return;
        window.__zwebCache.pct = 1;
        try {
          let resp = null;
          if ('caches' in window) {
            try {
              const cache = await caches.open(cacheName || 'zweb-cache-v1');
              resp = await cache.match(url);
              if (!resp) {
                const net = await fetch(url);
                if (!net.ok) throw new Error('HTTP ' + net.status);
                await cache.put(url, net.clone());
                resp = net;
              }
            } catch (_) {}
          }
          if (!resp) {
            resp = await fetch(url);
            if (!resp.ok) throw new Error('HTTP ' + resp.status);
          }
          const total = Number(resp.headers.get('content-length')) || 91855000;
          const reader = resp.body ? resp.body.getReader() : null;
          let bytes;
          if (reader) {
            const chunks = [];
            let loaded = 0;
            while (true) {
              const { done, value } = await reader.read();
              if (done) break;
              chunks.push(value);
              loaded += value.byteLength;
              window.__zwebCache.pct = Math.min(99, Math.round((loaded * 100) / total));
            }
            bytes = new Uint8Array(loaded);
            let off = 0;
            for (const c of chunks) { bytes.set(c, off); off += c.byteLength; }
          } else {
            bytes = new Uint8Array(await resp.arrayBuffer());
          }
          window.Module.FS.writeFile(fsPath, bytes);
          window.__zwebCache.ready = true;
          window.__zwebCache.pct = 100;
        } catch (err) {
          console.error('[zweb] Cache fetch error:', err);
          window.__zwebCache.pct = -2;
        }
      },
    };
    window.__zwebFetch = {
      queue: [],
      async start(url) {
        return this.request('', url, 'GET', '', '');
      },
      async request(tag, url, method, auth, body) {
        try {
          const opts = { method: method || 'GET', headers: {} };
          if (auth) opts.headers['Authorization'] = auth;
          if (body) {
            opts.headers['Content-Type'] = 'application/json';
            opts.body = body;
          }
          const resp = await fetch(url, opts);
          const text = await resp.text();
          this.queue.push(tag ? (tag + '\n' + text) : text);
        } catch (err) {
          console.error('[zweb] Fetch error:', err);
        }
      },
    };
    window.__zwebRoute = {
      dirty: false,
      pathname() { return window.location.pathname || '/'; },
      search() { return window.location.search || ''; },
      push(url) {
        if (window.location.pathname + window.location.search !== url) {
          window.history.pushState(null, '', url);
        }
      },
      replace(url) {
        if (window.location.pathname + window.location.search !== url) {
          window.history.replaceState(null, '', url);
        }
      },
      pollDirty() {
        if (!this.dirty) return 0;
        this.dirty = false;
        return 1;
      },
    };
    window.addEventListener('popstate', () => {
      window.__zwebRoute.dirty = true;
    });
  })();
