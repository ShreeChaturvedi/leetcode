'use strict';

// Merge intervals: sort by start, then sweep. Each interval either opens a new run
// in `merged` (a real gap) or extends the last kept run (overlap). Bars sit on a
// shared number line; the color of each input bar is its fate -- kept (ok) or
// absorbed into its neighbor (bad). That fate is the lesson.
registerAnim('p64-merge', (ctx) => {
  const X0 = 44, SCALE = 30;              // value v -> x pixel
  const xOf = (v) => X0 + v * SCALE;
  const ROWH = 26, BH = 18;              // row pitch, bar height
  const IN_TOP = 40, M_TOP = 160;        // input band top, merged band top
  const GRID_TOP = 28, GRID_BOT = 238, TICK_Y = 252, DIV_Y = 152;
  const W = 680, H = 268;

  const SORTED = [{ s: 1, e: 3, id: 0 }, { s: 2, e: 6, id: 1 }, { s: 8, e: 10, id: 2 }, { s: 15, e: 18, id: 3 }];
  const SHUF = [{ s: 8, e: 10, id: 2 }, { s: 1, e: 3, id: 0 }, { s: 15, e: 18, id: 3 }, { s: 2, e: 6, id: 1 }];

  const C = { accent: 'var(--accent)', ok: 'var(--ok)', bad: 'var(--bad)', mute: 'var(--muted)', line: 'var(--line)' };
  const LBL = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const END = 'font:12px ui-monospace,monospace';
  const BAND = 'font:600 10px ui-monospace,monospace';

  // run the real algorithm, one snapshot per line executed
  function buildStates() {
    const states = [];
    const push = (o) => states.push(o);

    push({ phase: 'shuffle', order: SHUF, cur: -1, outcome: {}, merged: [], line: 3,
      caption: 'four intervals arrive in any order. the overlaps are impossible to read like this.' });
    push({ phase: 'sort', order: SORTED, cur: -1, outcome: {}, merged: [], line: 4,
      caption: 'sort by start. now anything that overlaps sits right next to its neighbor.' });
    push({ phase: 'init', order: SORTED, cur: -1, outcome: {}, merged: [], line: 5,
      caption: 'merged starts empty. it collects the disjoint result, left to right.' });

    const outcome = {};
    const merged = [];
    const snap = (o) => Object.assign({ order: SORTED, outcome: Object.assign({}, outcome),
      merged: merged.map((m) => ({ s: m.s, e: m.e })) }, o);

    for (let i = 0; i < SORTED.length; ++i) {
      const iv = SORTED[i];
      push(snap({ phase: 'take', cur: i, line: 6,
        caption: 'take [' + iv.s + ',' + iv.e + '].' + (i === 0 ? ' the leftmost interval.' : '') }));
      const empty = merged.length === 0;
      const back = empty ? null : merged[merged.length - 1];
      const gap = !empty && back.e < iv.s;
      if (empty) {
        push(snap({ phase: 'test', cur: i, testBack: -1, line: 7,
          caption: 'merged is empty, so there is no back interval to compare against.' }));
      } else if (gap) {
        push(snap({ phase: 'test', cur: i, testBack: merged.length - 1, line: 7,
          caption: 'back ends at ' + back.e + ', and ' + back.e + ' < ' + iv.s + ', a real gap between them.' }));
      } else {
        push(snap({ phase: 'test', cur: i, testBack: merged.length - 1, line: 7,
          caption: 'back ends at ' + back.e + ', and ' + back.e + ' is not below ' + iv.s + ', so they overlap.' }));
      }
      if (empty || gap) {
        merged.push({ s: iv.s, e: iv.e });
        outcome[iv.id] = 'push';
        push(snap({ phase: 'push', cur: i, line: 8,
          caption: 'push [' + iv.s + ',' + iv.e + ']. it opens a fresh run in merged.' }));
      } else {
        const old = back.e;
        back.e = Math.max(back.e, iv.e);
        outcome[iv.id] = 'extend';
        push(snap({ phase: 'extend', cur: i, testBack: merged.length - 1, line: 10,
          caption: 'extend the back end to max(' + old + ', ' + iv.e + ') = ' + back.e
            + '. the two fuse into [' + back.s + ',' + back.e + '].' }));
      }
    }
    push(snap({ phase: 'return', cur: -1, line: 13,
      caption: 'return merged: ' + merged.map((m) => '[' + m.s + ',' + m.e + ']').join(', ')
        + '. three disjoint intervals.' }));
    return states;
  }

  // one interval bar with its two endpoint labels above it
  function drawBar(kids, sVal, eVal, y, col) {
    const x1 = xOf(sVal), x2 = xOf(eVal);
    kids.push(svg('rect', { x: x1, y, width: Math.max(3, x2 - x1), height: BH, rx: 5,
      style: 'fill:' + col + ';fill-opacity:0.18;stroke:' + col + ';stroke-width:2' }));
    kids.push(svg('text', { x: x1 + 4, y: y - 4, style: END + ';fill:' + col }, sVal));
    kids.push(svg('text', { x: x2 - 4, y: y - 4, 'text-anchor': 'end', style: END + ';fill:' + col }, eVal));
  }

  function render(s) {
    const kids = [];

    // legend: the three roles a bar's color can carry
    [['current', C.accent], ['kept', C.ok], ['absorbed', C.bad]].forEach(([t, c], i) => {
      const lx = X0 + i * 96;
      kids.push(svg('rect', { x: lx, y: 8, width: 16, height: 9, rx: 2,
        style: 'fill:' + c + ';fill-opacity:0.2;stroke:' + c + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: lx + 22, y: 16, style: LBL }, t));
    });

    // shared number line: coarse gridlines with tick labels
    [0, 5, 10, 15, 20].forEach((v) => {
      const x = xOf(v);
      kids.push(svg('line', { x1: x, y1: GRID_TOP, x2: x, y2: GRID_BOT, style: 'stroke:var(--line);stroke-width:1' }));
      kids.push(svg('text', { x, y: TICK_Y, 'text-anchor': 'middle', style: LBL }, v));
    });

    // band labels + divider between input and merged
    kids.push(svg('text', { x: 6, y: IN_TOP + 14, style: BAND + ';fill:var(--muted)' }, 'input'));
    kids.push(svg('text', { x: 6, y: M_TOP + 14, style: BAND + ';fill:var(--ok)' }, 'merged'));
    kids.push(svg('line', { x1: 6, y1: DIV_Y, x2: xOf(20), y2: DIV_Y,
      style: 'stroke:var(--line);stroke-width:1;stroke-dasharray:2 3' }));

    // input bars, colored by fate: current (accent), kept (ok), absorbed (bad), pending (muted)
    s.order.forEach((iv, row) => {
      const oc = s.outcome[iv.id];
      let col = C.mute;
      if (oc === 'push') col = C.ok;
      else if (oc === 'extend') col = C.bad;
      else if (s.cur === row && (s.phase === 'take' || s.phase === 'test')) col = C.accent;
      drawBar(kids, iv.s, iv.e, IN_TOP + row * ROWH + (ROWH - BH) / 2, col);
    });

    // during a test, drop a dashed line at the current start so you can see if it lands inside back
    if (s.phase === 'test' && s.cur >= 0) {
      const x = xOf(s.order[s.cur].s);
      kids.push(svg('line', { x1: x, y1: IN_TOP + s.cur * ROWH + (ROWH - BH) / 2 + BH, x2: x, y2: DIV_Y,
        style: 'stroke:var(--accent);stroke-width:1.4;stroke-dasharray:3 3' }));
    }

    // merged bars, always kept (ok); the back run gets a dashed accent halo while tested or extended
    s.merged.forEach((m, row) => {
      const y = M_TOP + row * ROWH + (ROWH - BH) / 2;
      drawBar(kids, m.s, m.e, y, C.ok);
      if (row === s.merged.length - 1 && (s.phase === 'test' || s.phase === 'extend') && s.testBack >= 0) {
        kids.push(svg('rect', { x: xOf(m.s) - 2, y: y - 2, width: (xOf(m.e) - xOf(m.s)) + 4, height: BH + 4, rx: 6,
          style: 'fill:none;stroke:var(--accent);stroke-width:1.6;stroke-dasharray:4 3' }));
      }
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
