'use strict';

// Kadane as a one-pass sweep over nums. A running-sum bar under the array spans the current
// run [runStart..i] and shows cur. It grows while the prefix helps and resets (flashing warn)
// to a single cell when the prefix behind it is a net negative. The best window stays outlined
// in ok. That grow-and-reset, and seeding at nums[0] so all-negative inputs still work, are the
// whole lesson.
registerAnim('p61-kadane', (ctx) => {
  // run the real algorithm, one snapshot per executed line
  function buildStates(vals) {
    const N = vals.length;
    const states = [];
    let cur = vals[0], best = vals[0], runStart = 0, bestStart = 0, bestEnd = 0;
    const base = () => ({
      vals, i: null, phase: '', x: null, cur, best, runStart, bestStart, bestEnd,
      barStart: null, barEnd: null, barVal: null, reset: false, improved: false,
    });
    const push = (o) => states.push(Object.assign(base(), o));

    push({ phase: 'init', line: 4, barStart: null,
      caption: 'best = nums[0] = ' + vals[0] + '. the subarray is non-empty, so seed the answer at the first element, never 0.' });
    push({ phase: 'init', line: 5, barStart: 0, barEnd: 0, barVal: cur,
      caption: 'cur = nums[0] = ' + vals[0] + ', the best sum of a subarray ending at index 0. the run starts here.' });

    for (let i = 1; i < N; ++i) {
      const x = vals[i];
      const prevCur = cur, prevStart = runStart;
      const extend = prevCur >= 0;            // drop the prefix only when its total is net negative
      if (extend) { cur = prevCur + x; runStart = prevStart; }
      else { cur = x; runStart = i; }
      push({ phase: 'cur', line: 8, i, x, barStart: runStart, barEnd: i, barVal: cur, reset: !extend,
        caption: 'index ' + i + ': x = ' + x + ', run [' + prevStart + '..' + (i - 1) + '] = ' + prevCur
          + (extend
            ? ' still helps. extend across x, cur = max(' + x + ', ' + prevCur + ' + ' + x + ') = ' + cur + '.'
            : ' is a net negative. drop it and restart at x, cur = max(' + x + ', ' + prevCur + ' + ' + x + ') = ' + cur + '.') });

      const improved = cur > best;
      if (improved) { best = cur; bestStart = runStart; bestEnd = i; }
      push({ phase: 'best', line: 9, i, x, barStart: runStart, barEnd: i, barVal: cur, improved,
        caption: improved
          ? 'cur ' + cur + ' beats the old best, best = ' + best + ', window [' + bestStart + '..' + bestEnd + '].'
          : 'cur ' + cur + ' does not beat best ' + best + ', window stays [' + bestStart + '..' + bestEnd + '].' });
    }

    push({ phase: 'return', line: 11, barStart: bestStart, barEnd: bestEnd, barVal: best,
      caption: 'return best = ' + best + ', the largest sum, from the subarray at indices [' + bestStart + '..' + bestEnd + '].' });
    return states;
  }

  // ---- geometry ----
  const W = 720, H = 208;
  const AY = 60, AH = 40, ALEFT = 52, ARIGHT = 18, GAP = 8;
  const BARY = 138, BARH = 38;
  const LEG = 'font:11px ui-monospace,monospace';
  const BADGE = 'font:700 13px ui-monospace,monospace';
  const AVAL = 'font:600 17px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const RLAB = 'font:600 12px ui-monospace,monospace';
  const CLAB = 'font:600 11px ui-monospace,monospace';
  const BARVAL = 'font:700 16px ui-monospace,monospace';
  const NOTE = 'font:italic 12px ui-monospace,monospace';

  function render(s) {
    const N = s.vals.length;
    const kids = [];
    const avail = W - ALEFT - ARIGHT;
    const CW = Math.min(58, (avail - GAP * (N - 1)) / N);
    const cellL = (i) => ALEFT + i * (CW + GAP);
    const cellC = (i) => cellL(i) + CW / 2;

    // ---- legend ----
    const leg = [['cur', 'var(--accent)'], ['best', 'var(--ok)'], ['reset', 'var(--warn)']];
    let lx = 12;
    leg.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 13, height: 13, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:1.8' }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LEG + ';fill:var(--muted)' }, t));
      lx += 32 + t.length * 7.4;
    });

    // ---- best badge (top right) ----
    const bwin = s.phase === 'return' || (s.phase === 'best' && s.improved);
    const bstroke = bwin ? 'var(--ok)' : 'var(--line)';
    const bfill = bwin ? 'color-mix(in srgb, var(--ok) 15%, transparent)' : 'var(--panel)';
    kids.push(svg('rect', { x: W - 150, y: 5, width: 138, height: 27, rx: 8, style: 'fill:' + bfill + ';stroke:' + bstroke + ';stroke-width:1.6' }));
    kids.push(svg('text', { x: W - 138, y: 23, style: BADGE + ';fill:var(--ok)' }, 'best = ' + s.best));

    // ---- best window outline (behind the cells) ----
    const wx0 = cellL(s.bestStart) - 5, wx1 = cellL(s.bestEnd) + CW + 5;
    const wsw = s.phase === 'return' ? 2.6 : 1.8;
    kids.push(svg('rect', { x: wx0, y: AY - 6, width: wx1 - wx0, height: AH + 12, rx: 9,
      style: 'fill:color-mix(in srgb, var(--ok) 8%, transparent);stroke:var(--ok);stroke-width:' + wsw }));
    kids.push(svg('text', { x: (wx0 + wx1) / 2, y: AY - 11, 'text-anchor': 'middle', style: CLAB + ';fill:var(--ok)' }, 'best window'));

    // ---- nums row ----
    kids.push(svg('text', { x: ALEFT - 8, y: AY + AH / 2 + 4, 'text-anchor': 'end', style: RLAB + ';fill:var(--muted)' }, 'nums'));
    for (let i = 0; i < N; ++i) {
      const cur = s.i === i;
      const stroke = cur ? 'var(--accent)' : 'var(--line)';
      const fill = cur ? 'color-mix(in srgb, var(--accent) 12%, transparent)' : 'var(--panel)';
      kids.push(svg('rect', { x: cellL(i), y: AY, width: CW, height: AH, rx: 6, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + (cur ? 2.2 : 1) }));
      kids.push(svg('text', { x: cellC(i), y: AY + AH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: AVAL + ';fill:' + (cur ? 'var(--accent)' : 'var(--ink)') }, s.vals[i]));
      kids.push(svg('text', { x: cellC(i), y: AY + AH + 16, 'text-anchor': 'middle', style: IDX + ';fill:' + (cur ? 'var(--accent)' : 'var(--muted)') }, i));
    }

    // ---- running-sum bar spanning the current run ----
    if (s.barStart != null) {
      const bx0 = cellL(s.barStart), bx1 = cellL(s.barEnd) + CW, bc = (bx0 + bx1) / 2;
      const bcol = s.reset ? 'var(--warn)' : s.phase === 'return' ? 'var(--ok)' : 'var(--accent)';
      const bfillc = 'color-mix(in srgb, ' + bcol + ' 14%, transparent)';
      kids.push(svg('line', { x1: bx0, y1: AY + AH, x2: bx0, y2: BARY, style: 'stroke:' + bcol + ';stroke-width:1;stroke-dasharray:2 3;opacity:0.5' }));
      kids.push(svg('line', { x1: bx1, y1: AY + AH, x2: bx1, y2: BARY, style: 'stroke:' + bcol + ';stroke-width:1;stroke-dasharray:2 3;opacity:0.5' }));
      kids.push(svg('rect', { x: bx0, y: BARY, width: bx1 - bx0, height: BARH, rx: 8, style: 'fill:' + bfillc + ';stroke:' + bcol + ';stroke-width:2.2' }));
      kids.push(svg('text', { x: bc, y: BARY - 7, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, '[' + s.barStart + '..' + s.barEnd + ']'));
      kids.push(svg('text', { x: bc, y: BARY + BARH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: BARVAL + ';fill:' + bcol }, (s.phase === 'return' ? 'sum = ' : 'cur = ') + s.barVal));
      kids.push(svg('text', { x: ALEFT - 8, y: BARY + BARH / 2 + 4, 'text-anchor': 'end', style: RLAB + ';fill:var(--muted)' }, 'run'));
    }

    // ---- one-line note under the bar ----
    let note = '', ncol = 'var(--muted)';
    if (s.reset) { note = 'reset: the prefix was a net negative, restart the run at x'; ncol = 'var(--warn)'; }
    else if (s.phase === 'cur') { note = 'extend: the prefix still helps, keep the run and add x'; ncol = 'var(--muted)'; }
    else if (s.phase === 'return') { note = 'the answer is the sum of the outlined best window'; ncol = 'var(--ok)'; }
    if (note) kids.push(svg('text', { x: W / 2, y: BARY + BARH + 18, 'text-anchor': 'middle', style: NOTE + ';fill:' + ncol }, note));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // ---- play-with-it controls ----
  const DEFAULT = [-2, 1, -3, 4, -1, 2, 1, -5, 4];
  const input = h('input', { class: 'mini', type: 'text', value: DEFAULT.join(','), 'aria-label': 'array values', style: 'width:200px' });
  const parse = () => {
    let v = input.value.split(',').map((x) => parseInt(x.trim(), 10)).filter((x) => Number.isFinite(x));
    if (v.length === 0) v = DEFAULT.slice();
    if (v.length > 10) v = v.slice(0, 10);
    return v;
  };
  const run = () => { const v = parse(); input.value = v.join(','); ctx.reset(buildStates(v)); };
  const set = (arr) => { input.value = arr.join(','); run(); };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); });
  const runBtn = h('button', { class: 'mini', type: 'button', onclick: run }, 'run');
  const negBtn = h('button', { class: 'mini', type: 'button', onclick: () => set([-3, -1, -2]) }, 'all neg');
  const defBtn = h('button', { class: 'mini', type: 'button', onclick: () => set(DEFAULT.slice()) }, 'default');
  const rndBtn = h('button', { class: 'mini', type: 'button', onclick: () => {
    const n = 5 + Math.floor(Math.random() * 4);
    set(Array.from({ length: n }, () => Math.floor(Math.random() * 13) - 6));
  } }, 'random');
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'nums'), input, runBtn, negBtn, defBtn, rndBtn);

  return { states: buildStates(DEFAULT.slice()), render, controls };
});
