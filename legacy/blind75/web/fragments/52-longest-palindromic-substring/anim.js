'use strict';

// Longest palindromic substring by expanding around all 2n-1 centers of "babad".
// A dashed line marks the current center (on a char for odd, on a gap for even).
// l and r pointer arrows push outward under the row; matched cells fill --accent;
// the running best window is bracketed in --ok above. The overshoot then back-off
// to [l+1, r-1] is shown as its own beat, since that off-by-one is the classic slip.
registerAnim('p52-expand', (ctx) => {
  const DEFAULT = 'babad';

  // run the real algorithm, curated: full detail on centers that build a real
  // palindrome, one compact beat on the trivial ones, so "babad" lands ~22 states.
  function buildStates(S) {
    const n = S.length;
    const states = [];
    let best = { l: 0, r: 0 };            // best window so far, inclusive
    const push = (o) => states.push(Object.assign({
      chars: S, l: null, r: null, cen: null, matched: [], phase: '',
      best: { l: best.l, r: best.r }, line: 0, caption: '',
    }, o));

    push({ line: 4, phase: 'init',
      caption: 'n = ' + n + '. there are 2*n - 1 = ' + (2 * n - 1) + ' centers to try.' });
    push({ line: 5, phase: 'init', best: { l: 0, r: 0 },
      caption: 'best window starts at [0, 0], the single character "' + S[0] + '".' });

    for (let c = 0; c < 2 * n - 1; ++c) {
      const even = (c & 1) === 1;
      const l0 = Math.floor(c / 2);
      const r0 = l0 + (c & 1);
      const cen = { even, i: l0 };        // odd: cell l0, even: gap after cell l0

      // simulate this center to learn its outcome
      let ll = l0, rr = r0;
      const pairs = [];
      while (ll >= 0 && rr < n && S[ll] === S[rr]) { pairs.push([ll, rr]); --ll; ++rr; }
      const winL = ll + 1, winR = rr - 1;
      const len = winR - winL + 1;        // 0 when an even gap mismatches at once
      const detailed = even ? len >= 2 : len >= 3;

      if (!detailed) {
        const cap = even
          ? 'center ' + c + ': the gap between "' + S[l0] + '" and "' + S[l0 + 1] +
            '". the ends differ, no even palindrome here.'
          : 'center ' + c + ': on "' + S[l0] + '" (index ' + l0 + '). it cannot widen, so length 1.';
        push({ line: 9, phase: 'skip', l: l0, r: r0, cen, matched: even ? [] : [l0], caption: cap });
        continue;
      }

      // detailed center: establish, widen per matched pair, stop, back off, compare
      push({ line: 8, phase: 'establish', l: l0, r: r0, cen, matched: [],
        caption: 'center ' + c + ': ' + (even
          ? 'a gap-center between index ' + l0 + ' and ' + (l0 + 1) + ', for even lengths.'
          : 'a char-center on "' + S[l0] + '" (index ' + l0 + '), for odd lengths.') });

      const matched = [];
      for (const [pl, pr] of pairs) {
        if (pl === pr) matched.push(pl); else matched.push(pl, pr);
        const nl = pl - 1, nr = pr + 1;
        const cap = pl === pr
          ? 's[' + pl + ']="' + S[pl] + '" matches itself. step the arms out to l=' + nl + ', r=' + nr + '.'
          : 's[' + pl + ']="' + S[pl] + '" equals s[' + pr + ']="' + S[pr] + '". widen to l=' + nl + ', r=' + nr + '.';
        push({ line: 9, phase: 'widen', l: nl, r: nr, cen, matched: matched.slice(), caption: cap });
      }

      const stopWhy = ll < 0 ? 'l fell off the left edge'
        : rr >= n ? 'r ran off the right edge'
          : 's[' + ll + ']="' + S[ll] + '" and s[' + rr + ']="' + S[rr] + '" differ';
      push({ line: 9, phase: 'stop', l: ll, r: rr, cen, matched: matched.slice(),
        caption: stopWhy + ', the while stops. l and r have each overshot by one.' });

      const win = [];
      for (let i = winL; i <= winR; ++i) win.push(i);
      const sub = S.slice(winL, winR + 1);
      push({ line: 13, phase: 'backoff', l: winL, r: winR, cen, matched: win,
        caption: 'back off: ++l, --r. the real window is [' + winL + ', ' + winR + '] = "' + sub + '", length ' + len + '.' });

      const bestLen = best.r - best.l + 1;
      if (len > bestLen) {
        best = { l: winL, r: winR };
        push({ line: 16, phase: 'update', l: winL, r: winR, cen, matched: win, best: { l: winL, r: winR },
          caption: 'length ' + len + ' beats the best ' + bestLen + '. new best window [' + winL + ', ' + winR + '].' });
      } else {
        push({ line: 15, phase: 'compare', l: winL, r: winR, cen, matched: win,
          caption: 'length ' + len + ' does not beat the best ' + bestLen + ', so keep the earlier window.' });
      }
    }

    const sub = S.slice(best.l, best.r + 1);
    push({ line: 20, phase: 'return', matched: [],
      caption: 'return s.substr(best_l, len) = "' + sub + '", the longest palindromic substring.' });
    return states;
  }

  // ---- geometry (recomputed per render so controls can change the string) ----
  const W = 680, H = 178;
  const PAD = 44, CY = 72, CH = 52;

  const F_LEG = 'font:11px ui-monospace,monospace';
  const F_CH = 'font:600 22px ui-monospace,monospace';
  const F_IDX = 'font:11px ui-monospace,monospace';
  const F_PTR = 'font:700 13px ui-monospace,monospace';
  const F_LBL = 'font:600 11px ui-monospace,monospace';

  function render(s) {
    const S = s.chars, n = S.length;
    const cellW = Math.min(54, (W - 2 * PAD) / Math.max(1, n));
    const x0 = (W - n * cellW) / 2;
    const cellX = (i) => x0 + i * cellW;
    const cellCtr = (i) => cellX(i) + cellW / 2;
    const ptrX = (v) => v < 0 ? x0 - 18 : v >= n ? x0 + n * cellW + 18 : cellCtr(v);
    const kids = [];

    // legend
    const leg = [['expanding', 'var(--accent)'], ['best', 'var(--ok)'], ['center', 'var(--muted)']];
    let lx = 14;
    leg.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 10, width: 13, height: 13, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 19, y: 21, style: F_LEG + ';fill:var(--muted)' }, t));
      lx += 42 + t.length * 6.4;
    });

    const matched = new Set(s.matched || []);
    const best = s.best || { l: 0, r: 0 };
    const isReturn = s.phase === 'return';

    // running best window, bracketed above the row
    if (best && best.r >= best.l && n > 0) {
      const bx1 = cellX(best.l) + 2, bx2 = cellX(best.r) + cellW - 2, by = CY - 12;
      kids.push(svg('line', { x1: bx1, y1: by, x2: bx2, y2: by, style: 'stroke:var(--ok);stroke-width:2' }));
      kids.push(svg('line', { x1: bx1, y1: by, x2: bx1, y2: by + 6, style: 'stroke:var(--ok);stroke-width:2' }));
      kids.push(svg('line', { x1: bx2, y1: by, x2: bx2, y2: by + 6, style: 'stroke:var(--ok);stroke-width:2' }));
      kids.push(svg('text', { x: (bx1 + bx2) / 2, y: by - 5, 'text-anchor': 'middle', style: F_LBL + ';fill:var(--ok)' },
        'best "' + S.slice(best.l, best.r + 1) + '"'));
    }

    // current center guide
    if (s.cen && n > 0) {
      const xc = s.cen.even ? cellX(s.cen.i + 1) : cellCtr(s.cen.i);
      kids.push(svg('line', { x1: xc, y1: CY - 2, x2: xc, y2: CY + CH + 6,
        style: 'stroke:var(--muted);stroke-width:1.5;stroke-dasharray:4 3;opacity:0.7' }));
    }

    // character cells
    for (let i = 0; i < n; ++i) {
      const on = matched.has(i);
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', sw = 1;
      if (isReturn && i >= best.l && i <= best.r) {
        stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 15%, transparent)'; tcol = 'var(--ok)'; sw = 2.4;
      } else if (on) {
        stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 15%, transparent)'; tcol = 'var(--accent)'; sw = 2.2;
      }
      kids.push(svg('rect', { x: cellX(i), y: CY, width: cellW, height: CH, rx: 7, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cellCtr(i), y: CY + CH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: F_CH + ';fill:' + tcol }, S[i]));
      kids.push(svg('text', { x: cellCtr(i), y: CY - 20, 'text-anchor': 'middle', style: F_IDX + ';fill:var(--muted)' }, i));
    }

    // l / r pointer arrows below the row
    const active = s.phase === 'establish' || s.phase === 'widen' || s.phase === 'stop' || s.phase === 'skip';
    const same = s.l != null && s.l === s.r;
    const ptr = (v, label, xoff) => {
      if (v == null) return;
      const off = v < 0 || v >= n, px = ptrX(v) + xoff;
      const col = active ? 'var(--accent)' : 'var(--muted)', op = off ? '0.5' : '1';
      const ay = CY + CH + 8;
      kids.push(svg('polygon', { points: px + ',' + ay + ' ' + (px - 6) + ',' + (ay + 9) + ' ' + (px + 6) + ',' + (ay + 9), style: 'fill:' + col + ';opacity:' + op }));
      kids.push(svg('line', { x1: px, y1: ay + 9, x2: px, y2: ay + 16, style: 'stroke:' + col + ';stroke-width:1.5;opacity:' + op }));
      kids.push(svg('text', { x: px, y: ay + 28, 'text-anchor': 'middle', style: F_PTR + ';fill:' + col + ';opacity:' + op }, label));
    };
    ptr(s.l, 'l', same ? -8 : 0);
    ptr(s.r, 'r', same ? 8 : 0);

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // ---- play-with-it: change the string, presets show an even (gap) center expand ----
  const input = h('input', { class: 'mini', type: 'text', value: DEFAULT, 'aria-label': 'string s', maxlength: '10', style: 'width:118px' });
  const run = () => {
    let v = input.value.replace(/[^a-z0-9]/gi, '').slice(0, 10).toLowerCase();
    if (v.length === 0) v = DEFAULT;
    input.value = v;
    ctx.reset(buildStates(v));
  };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); });
  const runBtn = h('button', { class: 'mini', type: 'button', onclick: run }, 'run');
  const abbaBtn = h('button', { class: 'mini', type: 'button', onclick: () => { input.value = 'abba'; run(); } }, 'abba');
  const cbbdBtn = h('button', { class: 'mini', type: 'button', onclick: () => { input.value = 'cbbd'; run(); } }, 'cbbd');
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 's ='), input, runBtn, abbaBtn, cbbdBtn);

  return { states: buildStates(DEFAULT), render, controls };
});
