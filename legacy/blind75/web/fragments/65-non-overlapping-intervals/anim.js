'use strict';

// Sort by end, then greedily keep every interval whose start clears the last kept end (the wall).
// Bars sit on a shared number line, sorted top to bottom by end. The current bar is --accent, kept
// bars --ok, discarded bars --bad, and the dashed wall marks the last kept end. The removal badge
// counts what could not be kept. The lesson: earliest end leaves the most room, and touching (>=)
// keeps both.
registerAnim('p65-erase', (ctx) => {
  // ---- run the real algorithm, one snapshot per executed line ----
  function buildStates(pairs) {
    const orig = pairs.map((iv, id) => ({ s: iv[0], e: iv[1], id }));
    const sorted = orig.slice().sort((a, b) => a.e - b.e || a.id - b.id);   // by end, stable
    const N = sorted.length;
    const states = [];

    let status = Array(N).fill('idle');
    let kept = 0, removed = 0, wall = null;
    const listS = sorted.map((iv) => '[' + iv.s + ',' + iv.e + ']').join(', ');
    const push = (o) => states.push(Object.assign(
      { disp: o.order === 'orig' ? orig : sorted, status: status.slice(),
        cur: null, kept, removed, wall, line: null, phase: '', caption: '' }, o));

    push({ order: 'orig', line: 4, phase: 'presort',
      caption: 'sort by end. the earliest-ending interval is safest to keep, it leaves the most room for the rest.' });
    push({ order: 'sorted', line: 5, phase: 'sorted',
      caption: 'sorted by end: ' + listS + '. now sweep left to right.' });
    push({ line: 6, phase: 'init', caption: 'kept = 0, nothing kept yet.' });
    push({ line: 7, phase: 'init', caption: 'wall = end of the last kept interval, unread until the first keep.' });

    for (let i = 0; i < N; ++i) {
      const iv = sorted[i];
      const tag = '[' + iv.s + ',' + iv.e + ']';
      status[i] = 'current';
      push({ cur: i, line: 8, phase: 'read', caption: 'take ' + tag + '.' });

      if (kept === 0 || iv.s >= wall) {
        push({ cur: i, line: 9, phase: 'check',
          caption: kept === 0
            ? 'kept == 0, keep the first interval unconditionally.'
            : 'start ' + iv.s + ' >= wall ' + wall + '. touching counts as clear, so keep it.' });
        wall = iv.e;
        status[i] = 'kept';
        push({ cur: i, line: 10, phase: 'keep', caption: 'keep ' + tag + ', push the wall to ' + wall + '.' });
        kept += 1;
        push({ cur: i, line: 11, phase: 'inc', caption: 'kept = ' + kept + '.' });
      } else {
        status[i] = 'discarded';
        removed += 1;
        push({ cur: i, line: 9, phase: 'discard',
          caption: 'start ' + iv.s + ' < wall ' + wall + '. it overlaps the last kept interval, so it cannot stay. drop it.' });
      }
    }

    push({ line: 14, phase: 'return',
      caption: 'kept ' + kept + ' of ' + N + ', so remove ' + N + ' - ' + kept + ' = ' + (N - kept) + '. answer: ' + (N - kept) + '.' });
    return states;
  }

  // ---- geometry ----
  const W = 720, PLOT_L = 96, PLOT_R = 684;
  const ROW_Y0 = 62, ROW_H = 34, BAR_H = 22;
  const LEG = 'font:11px ui-monospace,monospace';
  const BADGE = 'font:700 13px ui-monospace,monospace';
  const BARLAB = 'font:600 13px ui-monospace,monospace';
  const TICK = 'font:11px ui-monospace,monospace';
  const WALLLAB = 'font:700 11px ui-monospace,monospace';

  const STYLE = {
    current:   { col: 'var(--accent)', pct: 16, sw: 2.4 },
    kept:      { col: 'var(--ok)',     pct: 16, sw: 2.2 },
    discarded: { col: 'var(--bad)',    pct: 10, sw: 2.0 },
    idle:      { col: 'var(--muted)',  pct: 6,  sw: 1.2 },
  };

  function render(s) {
    const disp = s.disp, N = disp.length;
    const axisY = ROW_Y0 + N * ROW_H + 6;
    const H = axisY + 30;
    const kids = [];

    let vmin = Infinity, vmax = -Infinity;
    disp.forEach((iv) => { vmin = Math.min(vmin, iv.s); vmax = Math.max(vmax, iv.e); });
    const scaleX = (v) => PLOT_L + (v - vmin) / (vmax - vmin) * (PLOT_R - PLOT_L);
    const t0 = Math.round(vmin), t1 = Math.round(vmax);

    // ---- integer gridlines behind everything ----
    for (let t = t0; t <= t1; ++t) {
      const x = scaleX(t);
      kids.push(svg('line', { x1: x, y1: ROW_Y0 - 6, x2: x, y2: axisY,
        style: 'stroke:var(--line);stroke-width:1;stroke-dasharray:2 4;opacity:0.7' }));
    }

    // ---- number line + ticks ----
    kids.push(svg('line', { x1: scaleX(vmin), y1: axisY, x2: scaleX(vmax), y2: axisY, style: 'stroke:var(--muted);stroke-width:1.4' }));
    for (let t = t0; t <= t1; ++t) {
      const x = scaleX(t);
      kids.push(svg('line', { x1: x, y1: axisY, x2: x, y2: axisY + 5, style: 'stroke:var(--muted);stroke-width:1.4' }));
      kids.push(svg('text', { x, y: axisY + 18, 'text-anchor': 'middle', style: TICK + ';fill:var(--muted)' }, t));
    }

    // ---- bars, one row per interval, plus left [s,e] label ----
    disp.forEach((iv, i) => {
      const st = s.status[i] || 'idle';
      const sty = STYLE[st];
      const x0 = scaleX(iv.s), x1 = scaleX(iv.e);
      const y = ROW_Y0 + i * ROW_H + (ROW_H - BAR_H) / 2;
      kids.push(svg('text', { x: 12, y: y + BAR_H / 2 + 1, 'dominant-baseline': 'central',
        style: BARLAB + ';fill:' + (st === 'idle' ? 'var(--muted)' : sty.col) }, '[' + iv.s + ',' + iv.e + ']'));
      kids.push(svg('rect', { x: x0, y, width: x1 - x0, height: BAR_H, rx: 6,
        style: 'fill:color-mix(in srgb,' + sty.col + ' ' + sty.pct + '%,transparent);stroke:' + sty.col
          + ';stroke-width:' + sty.sw + (st === 'discarded' ? ';stroke-dasharray:5 3' : '') }));
      if (st === 'discarded') {
        kids.push(svg('line', { x1: x0 + 4, y1: y + BAR_H / 2, x2: x1 - 4, y2: y + BAR_H / 2,
          style: 'stroke:var(--bad);stroke-width:1.4;opacity:0.75' }));
      }
    });

    // ---- wall: dashed vertical marker at the last kept end ----
    if (s.wall != null) {
      const wx = scaleX(s.wall);
      kids.push(svg('line', { x1: wx, y1: ROW_Y0 - 12, x2: wx, y2: axisY,
        style: 'stroke:var(--ink);stroke-width:1.6;stroke-dasharray:4 3' }));
      kids.push(svg('text', { x: wx, y: ROW_Y0 - 16, 'text-anchor': 'middle', style: WALLLAB + ';fill:var(--ink)' }, 'wall ' + s.wall));
    }

    // ---- legend (top left) ----
    const leg = [['current', 'var(--accent)'], ['kept', 'var(--ok)'], ['removed', 'var(--bad)']];
    let lx = 12;
    leg.forEach(([t, c]) => {
      kids.push(svg('rect', { x: lx, y: 9, width: 12, height: 12, rx: 3, style: 'fill:none;stroke:' + c + ';stroke-width:1.8' }));
      kids.push(svg('text', { x: lx + 17, y: 19, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 7;
    });

    // ---- badges (top right): kept and the answer, remove count ----
    const kw = 82, rw = 108, rx = W - 12 - rw, kx = rx - 8 - kw;
    kids.push(svg('rect', { x: kx, y: 6, width: kw, height: 22, rx: 7, style: 'fill:none;stroke:var(--ok);stroke-width:1.6' }));
    kids.push(svg('text', { x: kx + kw / 2, y: 21, 'text-anchor': 'middle', style: BADGE + ';fill:var(--ok)' }, 'kept ' + s.kept));
    const emph = s.phase === 'return';
    kids.push(svg('rect', { x: rx, y: 6, width: rw, height: 22, rx: 7,
      style: 'fill:color-mix(in srgb,var(--bad) ' + (emph ? 24 : 11) + '%,transparent);stroke:var(--bad);stroke-width:' + (emph ? 2.4 : 1.6) }));
    kids.push(svg('text', { x: rx + rw / 2, y: 21, 'text-anchor': 'middle', style: BADGE + ';fill:var(--bad)' }, 'remove ' + s.removed));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // ---- play-with-it controls ----
  const DEFAULT = [[1, 2], [2, 3], [3, 4], [1, 3]];
  const fmt = (arr) => arr.map((iv) => iv[0] + ',' + iv[1]).join(' ');
  const input = h('input', { class: 'mini', type: 'text', value: fmt(DEFAULT), 'aria-label': 'intervals', style: 'width:210px' });
  const parse = () => {
    const out = [];
    for (const tok of input.value.trim().split(/\s+/)) {
      const p = tok.split(',').map((x) => parseInt(x.trim(), 10));
      if (p.length === 2 && Number.isFinite(p[0]) && Number.isFinite(p[1]) && p[0] < p[1]) out.push([p[0], p[1]]);
    }
    return out.length ? out.slice(0, 6) : DEFAULT.map((iv) => iv.slice());
  };
  const run = () => { const v = parse(); input.value = fmt(v); ctx.reset(buildStates(v)); };
  const set = (arr) => { input.value = fmt(arr); run(); };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); });
  const btn = (label, onclick) => h('button', { class: 'mini', type: 'button', onclick }, label);
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'intervals'),
    input, btn('run', run),
    btn('touching', () => set([[1, 2], [2, 3], [3, 4]])),
    btn('overlap', () => set([[1, 4], [2, 4], [3, 4]])),
    btn('nested', () => set([[1, 9], [2, 3], [3, 4]])),
    btn('default', () => set(DEFAULT.map((iv) => iv.slice()))));

  return { states: buildStates(DEFAULT.map((iv) => iv.slice())), render, controls };
});
