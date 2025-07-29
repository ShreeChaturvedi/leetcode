'use strict';

// Maximum product subarray as a one-pass sweep over nums. Each step forms three candidates,
// x (restart), prev_max*x and cur_min*x, then cur_max takes the largest and cur_min the
// smallest. A negative x flips the order, so the old min*x can become the new max: that swap,
// and freezing prev_max before the min line reads it, are the whole lesson.
registerAnim('p56-prod', (ctx) => {
  const SRC = ['x', 'prev_max·x', 'cur_min·x'];   // candidate labels, index 0/1/2

  const capMax = (x, c, win) => {
    let s = 'cur_max = max(' + c.join(', ') + ') = ' + c[win] + ', taken from ' + SRC[win] + '.';
    if (win === 2 && x < 0) s += ' the old min just became the max, the negative flip in action.';
    return s;
  };
  const capMin = (x, c, win) => {
    let s = 'cur_min = min(' + c.join(', ') + ') = ' + c[win] + ', taken from ' + SRC[win] + '.';
    if (win === 1 && x < 0) s += ' the old max fell to the new min.';
    return s;
  };

  // run the real algorithm, one snapshot per executed line
  function buildStates(vals) {
    const N = vals.length;
    const states = [];
    let curMax = vals[0], curMin = vals[0], best = vals[0];
    const snap = (o) => states.push(Object.assign({
      vals, i: null, x: null, prevMax: null, oldMin: null,
      cand: null, maxWin: null, minWin: null, improved: false,
      curMax, curMin, best,
    }, o));

    snap({ line: 4, phase: 'init',
      caption: 'best = nums[0] = ' + vals[0] + '. one element is a valid subarray, so seed the answer there.' });
    snap({ line: 5, phase: 'init',
      caption: 'cur_max = nums[0] = ' + vals[0] + ', the largest product of a subarray ending at index 0.' });
    snap({ line: 6, phase: 'init',
      caption: 'cur_min = nums[0] = ' + vals[0] + '. carry the min too, a negative ahead will swap it into the max.' });

    for (let i = 1; i < N; ++i) {
      const x = vals[i];
      snap({ line: 8, phase: 'read', i, x,
        caption: 'index ' + i + ': x = ' + x + '. either extend the subarray to here or restart it at x.' });

      const prevMax = curMax, oldMin = curMin;
      const c = [x, prevMax * x, oldMin * x];
      snap({ line: 9, phase: 'freeze', i, x, prevMax, oldMin, cand: c.slice(),
        caption: 'freeze prev_max = ' + prevMax + ' before it is overwritten, the min line still needs the old max.' });

      const newMax = Math.max(c[0], c[1], c[2]);
      const maxWin = c.indexOf(newMax);
      curMax = newMax;
      snap({ line: 10, phase: 'max', i, x, prevMax, oldMin, cand: c.slice(), maxWin,
        caption: capMax(x, c, maxWin) });

      const newMin = Math.min(c[0], c[1], c[2]);
      const minWin = c.indexOf(newMin);
      curMin = newMin;
      snap({ line: 11, phase: 'min', i, x, prevMax, oldMin, cand: c.slice(), maxWin, minWin,
        caption: capMin(x, c, minWin) });

      const prevBest = best;
      best = Math.max(best, curMax);
      snap({ line: 12, phase: 'best', i, x, improved: best !== prevBest,
        caption: best !== prevBest
          ? 'cur_max ' + curMax + ' beats the old best, best = ' + best + '.'
          : 'best stays ' + best + ', cur_max ' + curMax + ' did not beat it.' });
    }

    snap({ line: 14, phase: 'return',
      caption: 'return best = ' + best + ', the largest product over every contiguous subarray.' });
    return states;
  }

  // ---- geometry ----
  const W = 720, H = 352;
  const LEG = 'font:11px ui-monospace,monospace';
  const AVAL = 'font:600 17px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const CLAB = 'font:600 11px ui-monospace,monospace';
  const CARI = 'font:12px ui-monospace,monospace';
  const CVAL = 'font:700 17px ui-monospace,monospace';
  const RLAB = 'font:600 12px ui-monospace,monospace';
  const RVAL = 'font:700 18px ui-monospace,monospace';
  const NOTE = 'font:italic 12px ui-monospace,monospace';
  const BADGE = 'font:700 13px ui-monospace,monospace';

  function render(s) {
    const N = s.vals.length;
    const kids = [];

    // ---- legend ----
    const leg = [['cur_max', 'var(--accent)'], ['cur_min', 'var(--warn)'], ['best', 'var(--ok)']];
    let lx = 12;
    leg.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 13, height: 13, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:1.8' }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 7.2;
    });

    // ---- best badge (top right) ----
    const bwin = s.phase === 'return' || (s.phase === 'best' && s.improved);
    const bstroke = bwin ? 'var(--ok)' : 'var(--line)';
    const bfill = bwin ? 'color-mix(in srgb, var(--ok) 15%, transparent)' : 'var(--panel)';
    kids.push(svg('rect', { x: W - 150, y: 5, width: 138, height: 27, rx: 8, style: 'fill:' + bfill + ';stroke:' + bstroke + ';stroke-width:1.6' }));
    kids.push(svg('text', { x: W - 138, y: 23, style: BADGE + ';fill:var(--ok)' }, 'best = ' + s.best));

    // ---- nums row ----
    const AY = 52, AH = 36, ALEFT = 52, ARIGHT = 18, AGAP = 8;
    const avail = W - ALEFT - ARIGHT;
    const CW = Math.min(58, (avail - AGAP * (N - 1)) / N);
    const cellL = (i) => ALEFT + i * (CW + AGAP);
    const cellC = (i) => cellL(i) + CW / 2;
    kids.push(svg('text', { x: ALEFT - 8, y: AY + AH / 2 + 4, 'text-anchor': 'end', style: RLAB + ';fill:var(--muted)' }, 'nums'));
    for (let i = 0; i < N; ++i) {
      const cur = s.i === i, seen = s.i != null && i < s.i;
      const stroke = cur ? 'var(--accent)' : 'var(--line)';
      const fill = cur ? 'color-mix(in srgb, var(--accent) 10%, transparent)' : 'var(--panel)';
      kids.push(svg('rect', { x: cellL(i), y: AY, width: CW, height: AH, rx: 6, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + (cur ? 2.2 : 1) }));
      const tcol = cur ? 'var(--accent)' : seen ? 'var(--muted)' : 'var(--ink)';
      kids.push(svg('text', { x: cellC(i), y: AY + AH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: AVAL + ';fill:' + tcol }, s.vals[i]));
      kids.push(svg('text', { x: cellC(i), y: AY + AH + 15, 'text-anchor': 'middle', style: IDX + ';fill:' + (cur ? 'var(--accent)' : 'var(--muted)') }, i));
    }

    // ---- three candidate boxes (from freeze onward) ----
    const CANDY = 120, CANDH = 62;
    if (s.cand) {
      const carith = [null, s.prevMax + ' · ' + s.x, s.oldMin + ' · ' + s.x];
      kids.push(svg('text', { x: W / 2, y: CANDY - 8, 'text-anchor': 'middle', style: CLAB + ';fill:var(--muted)' }, 'three candidates for cur_max / cur_min'));
      const CBW = 176, CBGAP = 20, total = 3 * CBW + 2 * CBGAP, cx0 = (W - total) / 2;
      const boxL = (k) => cx0 + k * (CBW + CBGAP);
      for (let k = 0; k < 3; ++k) {
        const isMaxWin = s.phase === 'max' && s.maxWin === k;
        const isMinWin = s.phase === 'min' && s.minWin === k;
        let stroke = 'var(--line)', fill = 'var(--panel)', vcol = 'var(--ink)', sw = 1;
        if (isMaxWin) { stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 14%, transparent)'; vcol = 'var(--accent)'; sw = 2.4; }
        else if (isMinWin) { stroke = 'var(--warn)'; fill = 'color-mix(in srgb, var(--warn) 14%, transparent)'; vcol = 'var(--warn)'; sw = 2.4; }
        const bc = boxL(k) + CBW / 2;
        kids.push(svg('rect', { x: boxL(k), y: CANDY, width: CBW, height: CANDH, rx: 8, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
        kids.push(svg('text', { x: bc, y: CANDY + 16, 'text-anchor': 'middle', style: CLAB + ';fill:var(--muted)' }, SRC[k]));
        kids.push(svg('text', { x: bc, y: CANDY + 34, 'text-anchor': 'middle', style: CARI + ';fill:var(--muted)' }, k === 0 ? 'start fresh' : carith[k]));
        kids.push(svg('text', { x: bc, y: CANDY + 54, 'text-anchor': 'middle', style: CVAL + ';fill:' + vcol }, s.cand[k]));
        if (isMaxWin) kids.push(svg('text', { x: bc, y: CANDY + CANDH + 15, 'text-anchor': 'middle', style: CLAB + ';fill:var(--accent)' }, '→ cur_max'));
        if (isMinWin) kids.push(svg('text', { x: bc, y: CANDY + CANDH + 15, 'text-anchor': 'middle', style: CLAB + ';fill:var(--warn)' }, '→ cur_min'));
      }
      if ((s.phase === 'max' || s.phase === 'min') && s.x < 0) {
        kids.push(svg('text', { x: W / 2, y: CANDY + CANDH + 33, 'text-anchor': 'middle', style: NOTE + ';fill:var(--bad)' },
          'x < 0 flips the order: the old min·x can be the new max'));
      }
    } else if (s.phase === 'read') {
      kids.push(svg('text', { x: W / 2, y: CANDY + 32, 'text-anchor': 'middle', style: CARI + ';fill:var(--muted)' }, 'candidates form once prev_max is frozen'));
    }

    // ---- rolling extremes + prev_max temp ----
    const RY = 236, RBH = 48, RBW = 150, RGAP = 44, rtot = 2 * RBW + RGAP, rx0 = (W - rtot) / 2;
    [['cur_max', s.curMax, 'var(--accent)', 'max'], ['cur_min', s.curMin, 'var(--warn)', 'min']].forEach(([lab, val, col, ph]) => {
      const rx = lab === 'cur_max' ? rx0 : rx0 + RBW + RGAP;
      const active = s.phase === ph;
      const stroke = active ? col : 'var(--line)', sw = active ? 2.4 : 1.4;
      const fill = active ? 'color-mix(in srgb, ' + col + ' 12%, transparent)' : 'var(--panel)';
      kids.push(svg('rect', { x: rx, y: RY, width: RBW, height: RBH, rx: 9, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: rx + 14, y: RY + 19, style: RLAB + ';fill:var(--muted)' }, lab));
      kids.push(svg('text', { x: rx + RBW - 14, y: RY + RBH - 13, 'text-anchor': 'end', style: RVAL + ';fill:' + col }, val));
    });
    if (s.prevMax != null && (s.phase === 'freeze' || s.phase === 'max' || s.phase === 'min')) {
      kids.push(svg('rect', { x: 20, y: RY + 9, width: 150, height: 30, rx: 7, style: 'fill:var(--panel);stroke:var(--muted);stroke-width:1.4;stroke-dasharray:4 3' }));
      kids.push(svg('text', { x: 30, y: RY + 29, style: CARI + ';fill:var(--ink)' }, 'temp prev_max = ' + s.prevMax));
    }

    // ---- bottom formula ----
    let form = '', fcol = 'var(--muted)';
    if (s.phase === 'max') { form = 'cur_max = max(' + s.cand.join(', ') + ') = ' + s.curMax; fcol = 'var(--accent)'; }
    else if (s.phase === 'min') { form = 'cur_min = min(' + s.cand.join(', ') + ') = ' + s.curMin; fcol = 'var(--warn)'; }
    else if (s.phase === 'best') { form = 'best = max(prev best, cur_max) = ' + s.best; fcol = s.improved ? 'var(--ok)' : 'var(--muted)'; }
    else if (s.phase === 'return') { form = 'answer = ' + s.best; fcol = 'var(--ok)'; }
    if (form) kids.push(svg('text', { x: W / 2, y: RY + RBH + 34, 'text-anchor': 'middle', style: CARI + ';fill:' + fcol }, form));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // ---- play-with-it controls ----
  const DEFAULT = [2, 3, -2, 4];
  const input = h('input', { class: 'mini', type: 'text', value: DEFAULT.join(','), 'aria-label': 'array values', style: 'width:150px' });
  const parse = () => {
    let vals = input.value.split(',').map((x) => parseInt(x.trim(), 10)).filter((x) => Number.isFinite(x));
    if (vals.length === 0) vals = DEFAULT.slice();
    if (vals.length > 5) vals = vals.slice(0, 5);
    return vals;
  };
  const run = () => { const v = parse(); input.value = v.join(','); ctx.reset(buildStates(v)); };
  const set = (arr) => { input.value = arr.join(','); run(); };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); });
  const runBtn = h('button', { class: 'mini', type: 'button', onclick: run }, 'run');
  const dnBtn = h('button', { class: 'mini', type: 'button', onclick: () => set([-2, 3, -4]) }, 'double neg');
  const zeroBtn = h('button', { class: 'mini', type: 'button', onclick: () => set([2, 0, -3, -4]) }, 'with zero');
  const rndBtn = h('button', { class: 'mini', type: 'button', onclick: () => {
    const n = 3 + Math.floor(Math.random() * 3);
    set(Array.from({ length: n }, () => Math.floor(Math.random() * 7) - 3));
  } }, 'random');
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'nums'), input, runBtn, dnBtn, zeroBtn, rndBtn);

  return { states: buildStates(DEFAULT.slice()), render, controls };
});
