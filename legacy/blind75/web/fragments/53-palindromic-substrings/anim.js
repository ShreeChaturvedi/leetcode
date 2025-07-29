'use strict';

// Count palindromic substrings by expanding around every center of "aaa". The count
// badge ticks on EVERY successful widening, not just the widest one per center. lo/hi
// pointers walk outward, the confirmed palindrome span glows green, and each hit drops
// a token into the "seen" row. Odd centers start lo == hi, even centers straddle a gap.
registerAnim('p53-count', (ctx) => {
  const DEFAULT = 'aaa';

  // ---- run the real algorithm, one snapshot per executed line ----
  function buildStates(str) {
    const chars = str.split('');
    const N = chars.length;
    const states = [];
    let total = 0;
    const seen = [];   // substrings confirmed so far, in order

    const base = () => ({
      chars, N, lo: null, hi: null, center: null, kind: null,
      matchPair: null, palSpan: null, justCounted: false,
      found: null, total, seen: seen.slice(),
      phase: '', stop: false, stopReason: null, line: 0, caption: '',
    });
    const push = (o) => states.push(Object.assign(base(), o));

    push({ phase: 'init', line: 14,
      caption: 'total = 0. we add up palindromes centered at every position, odd and even.' });

    // expand around one center, emitting a state per line executed; returns the count
    function expand(lo, hi, kind, c, enterLine) {
      let found = 0;
      let conf = null;   // last confirmed palindrome span for this center

      push({ phase: 'enter', line: enterLine, lo, hi, center: c, kind, found: 0,
        caption: kind === 'odd'
          ? 'center at index ' + c + ', odd length. start with lo = hi = ' + c + '.'
          : 'center between ' + c + ' and ' + (c + 1) + ', even length. start lo = ' + lo + ', hi = ' + hi + '.' });

      while (true) {
        const inBounds = hi < N;
        const match = inBounds && chars[lo] === chars[hi];
        const stopReason = !inBounds ? 'oob' : (!match ? 'mismatch' : null);

        push({ phase: 'compare', line: 4, lo, hi, center: c, kind, found,
          matchPair: [lo, hi], palSpan: conf, stop: !match, stopReason,
          caption: !inBounds
            ? 'hi = ' + hi + ' is off the end, this center is done (gave ' + found + ').'
            : (match
              ? 's[' + lo + '] and s[' + hi + '] are both "' + chars[lo] + '", they match.'
              : 's[' + lo + '] = "' + chars[lo] + '" and s[' + hi + '] = "' + chars[hi] + '" differ, this center is done (gave ' + found + ').') });

        if (!match) break;

        found += 1;
        total += 1;
        const sub = str.slice(lo, hi + 1);
        seen.push(sub);
        conf = [lo, hi];
        push({ phase: 'count', line: 5, lo, hi, center: c, kind, found,
          matchPair: [lo, hi], palSpan: conf, justCounted: true, total, seen: seen.slice(),
          caption: 'match: "' + sub + '" [' + lo + ',' + hi + '] is a palindrome. count is now ' + total + '.' });

        if (lo === 0) {
          push({ phase: 'break', line: 6, lo, hi, center: c, kind, found, palSpan: conf,
            caption: 'lo is 0, stepping left would run off the front, so break. this center gave ' + found + '.' });
          break;
        }

        const oldlo = lo;
        lo -= 1;
        push({ phase: 'steplo', line: 7, lo, hi, center: c, kind, found, palSpan: conf,
          caption: 'ends matched and lo is not 0, so expand. lo ' + oldlo + ' -> ' + lo + '.' });

        const oldhi = hi;
        hi += 1;
        push({ phase: 'stephi', line: 8, lo, hi, center: c, kind, found, palSpan: conf,
          caption: 'hi ' + oldhi + ' -> ' + hi + ', ready to test the wider span.' });
      }
      return found;
    }

    for (let c = 0; c < N; ++c) {
      expand(c, c, 'odd', c, 16);
      expand(c, c + 1, 'even', c, 17);
    }

    push({ phase: 'return', line: 19, total, seen: seen.slice(),
      caption: 'every center exhausted. return total = ' + total + ' palindromic substrings.' });
    return states;
  }

  // ---- render: pure full repaint from one state ----
  function render(s) {
    const N = s.N;
    const W = 640, H = 250;
    const kids = [];
    const M = 60, G = 8;
    const CW = Math.min(56, (W - 2 * M - Math.max(0, N - 1) * G) / Math.max(N, 1));
    const rowW = N * CW + Math.max(0, N - 1) * G;
    const X0 = (W - rowW) / 2;
    const CY = 84, CH = 46, CB = CY + CH;
    const cellX = (i) => X0 + i * (CW + G);
    const cellCx = (i) => cellX(i) + CW / 2;
    const ptrCx = (p) => (p >= N ? X0 + rowW + 16 : cellCx(p));

    const LEG = 'font:11px ui-monospace,monospace';
    const CHF = 'font:600 20px ui-monospace,monospace';
    const IDX = 'font:11px ui-monospace,monospace';
    const PLAB = 'font:700 11px ui-monospace,monospace';
    const SUB = 'font:600 13px ui-monospace,monospace';
    const TOK = 'font:11px ui-monospace,monospace';

    // ---- legend ----
    const leg = [['comparing', 'var(--accent)'], ['palindrome', 'var(--ok)'], ['off end / differ', 'var(--bad)']];
    let lx = 14;
    leg.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 12, height: 12, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:1.8' }));
      kids.push(svg('text', { x: lx + 17, y: 18, style: LEG + ';fill:var(--muted)' }, t));
      lx += 30 + t.length * 6.4;
    });

    // ---- count badge (ticks on every match) ----
    const badgeCol = s.justCounted ? 'var(--accent)' : (s.phase === 'return' ? 'var(--ok)' : 'var(--ink)');
    kids.push(svg('text', { x: W - 16, y: 22, 'text-anchor': 'end', style: 'font:600 11px ui-monospace,monospace;fill:var(--muted)' }, 'palindromes'));
    kids.push(svg('text', { x: W - 16, y: 46, 'text-anchor': 'end', style: 'font:700 22px ui-monospace,monospace;fill:' + badgeCol }, String(s.total)));

    // ---- lo / hi pointer arrows above the cells ----
    const same = s.lo != null && s.lo === s.hi;
    const drawPtr = (label, p, col, dx) => {
      if (p == null) return;
      const x = ptrCx(p) + dx;
      const yTip = CY - 3;
      kids.push(svg('line', { x1: x, y1: 56, x2: x, y2: yTip, style: 'stroke:' + col + ';stroke-width:1.6' }));
      kids.push(svg('polygon', { points: x + ',' + yTip + ' ' + (x - 4) + ',' + (yTip - 7) + ' ' + (x + 4) + ',' + (yTip - 7), style: 'fill:' + col }));
      kids.push(svg('text', { x, y: 52, 'text-anchor': 'middle', style: PLAB + ';fill:' + col }, label));
    };
    drawPtr('lo', s.lo, 'var(--accent)', same ? -9 : 0);
    drawPtr('hi', s.hi, s.stopReason === 'oob' ? 'var(--bad)' : 'var(--accent)', same ? 9 : 0);

    // ---- character cells ----
    const inSpan = (i) => s.palSpan && i >= s.palSpan[0] && i <= s.palSpan[1];
    const isPair = (i) => s.matchPair && (i === s.matchPair[0] || i === s.matchPair[1]);
    for (let i = 0; i < N; ++i) {
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', sw = 1;
      if (inSpan(i)) { stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 16%, transparent)'; tcol = 'var(--ok)'; sw = 2; }
      if (s.phase === 'compare' && !s.stop && isPair(i)) { stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 14%, transparent)'; tcol = 'var(--accent)'; sw = 2.2; }
      if (s.phase === 'compare' && s.stopReason === 'mismatch' && isPair(i)) { stroke = 'var(--bad)'; fill = 'color-mix(in srgb, var(--bad) 14%, transparent)'; tcol = 'var(--bad)'; sw = 2.2; }
      kids.push(svg('rect', { x: cellX(i), y: CY, width: CW, height: CH, rx: 8, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cellCx(i), y: CY + CH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CHF + ';fill:' + tcol }, s.chars[i]));
    }

    // ---- index labels ----
    for (let i = 0; i < N; ++i) {
      kids.push(svg('text', { x: cellCx(i), y: CB + 16, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, i));
    }

    // ---- confirmed palindrome bracket + substring ----
    if (s.palSpan) {
      const a = s.palSpan[0], b = s.palSpan[1];
      const x1 = cellX(a), x2 = cellX(b) + CW, yB = CB + 30;
      kids.push(svg('path', { d: 'M' + x1 + ' ' + (yB - 6) + ' L' + x1 + ' ' + yB + ' L' + x2 + ' ' + yB + ' L' + x2 + ' ' + (yB - 6),
        style: 'fill:none;stroke:var(--ok);stroke-width:2' }));
      const sub = s.chars.slice(a, b + 1).join('');
      kids.push(svg('text', { x: (x1 + x2) / 2, y: yB + 18, 'text-anchor': 'middle', style: SUB + ';fill:var(--ok)' }, '"' + sub + '"'));
    }

    // ---- "seen" tokens accumulating along the bottom ----
    const seen = s.seen || [];
    if (seen.length) {
      kids.push(svg('text', { x: 14, y: H - 13, style: TOK + ';fill:var(--muted)' }, 'seen'));
      let sx = 50;
      for (let k = 0; k < seen.length; ++k) {
        const t = seen[k];
        const w = t.length * 8 + 12;
        if (sx + w > W - 12) break;
        const isNew = s.justCounted && k === seen.length - 1;
        const col = isNew ? 'var(--accent)' : 'var(--ok)';
        kids.push(svg('rect', { x: sx, y: H - 27, width: w, height: 18, rx: 5, style: 'fill:none;stroke:' + col + ';stroke-width:' + (isNew ? 1.8 : 1) }));
        kids.push(svg('text', { x: sx + w / 2, y: H - 13, 'text-anchor': 'middle', style: TOK + ';fill:' + col }, t));
        sx += w + 6;
      }
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // ---- play-with-it controls ----
  const input = h('input', { class: 'mini', type: 'text', value: DEFAULT, 'aria-label': 'string', style: 'width:120px' });
  const run = () => {
    let v = input.value.trim().toLowerCase().replace(/[^a-z]/g, '');
    if (!v) v = DEFAULT;
    if (v.length > 9) v = v.slice(0, 9);
    input.value = v;
    ctx.reset(buildStates(v));
  };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); });
  const runBtn = h('button', { class: 'mini', type: 'button', onclick: run }, 'run');
  const rndBtn = h('button', { class: 'mini', type: 'button', onclick: () => {
    const alpha = 'aabbc', n = 3 + Math.floor(Math.random() * 3);
    let v = '';
    for (let i = 0; i < n; ++i) v += alpha[Math.floor(Math.random() * alpha.length)];
    input.value = v;
    run();
  } }, 'random');
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 's ='), input, runBtn, rndBtn);

  return { states: buildStates(DEFAULT), render, controls };
});
