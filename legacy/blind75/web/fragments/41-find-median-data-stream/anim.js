'use strict';

// Two-heap running median over the stream 5, 2, 8, 1, 9.
// lo is a max-heap (low half), hi a min-heap (high half). Each drawn as a mound with
// its top (root) labeled. New arrivals route by comparison, rebalance hops a node across,
// the median badge reads one or both tops. Line sync tracks the displayed snippet.
registerAnim('p41-heaps', (ctx) => {
  const STREAM = [5, 2, 8, 1, 9];

  // ---- geometry ----
  const W = 720, H = 300;
  const LO_CX = 200, HI_CX = 520;          // mound centers
  const APEX_Y = 150, APEX_R = 27;         // root circle (the heap top)
  const CHILD_Y = 200, CHILD_R = 18, CHILD_DX = 44;
  const HILL_PEAK = 118, HILL_BASE = 248, HILL_HALF = 118;
  const cxOf = (side) => side === 'lo' ? LO_CX : HI_CX;

  const VAL = 'font:600 18px ui-monospace,monospace';
  const CVAL = 'font:600 16px ui-monospace,monospace';
  const LBL = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const TAG = 'font:600 10px ui-monospace,monospace';
  const BADGE = 'font:700 16px ui-monospace,monospace';

  // ---- run the real two-heap algorithm, one snapshot per executed line ----
  const maxOf = (a) => Math.max(...a);
  const minOf = (a) => Math.min(...a);
  const removeOne = (a, v) => a.splice(a.indexOf(v), 1);
  // root-first display array: lo shows max first (desc), hi shows min first (asc)
  const disp = (a, side) => a.slice().sort((x, y) => side === 'lo' ? y - x : x - y);

  function buildStates() {
    const states = [];
    const lo = [], hi = [];
    let median = null, medianFrom = [];
    const snap = (o) => states.push(Object.assign({
      lo: disp(lo, 'lo'), hi: disp(hi, 'hi'), median, medianFrom: medianFrom.slice(),
      incoming: null, routedTo: null, newVal: null, moving: null, isMedian: false,
    }, o));

    snap({ line: 3, caption: 'two heaps. lo is a max-heap for the low half, hi a min-heap for the high half. std::greater is what makes hi a min-heap.' });

    for (const num of STREAM) {
      const goLo = lo.length === 0 || num <= maxOf(lo);
      // line 6: route by comparing num with lo's top
      snap({ line: 6, incoming: num, routedTo: goLo ? 'lo' : 'hi',
        caption: lo.length === 0
          ? num + ' is the first value. lo is empty, so it opens the low half.'
          : num + (goLo ? ' <= ' : ' > ') + "lo's top " + maxOf(lo) + ', so it routes to the ' + (goLo ? 'low' : 'high') + ' half.' });
      // line 7 / 9: push into the chosen heap
      if (goLo) {
        lo.push(num);
        snap({ line: 7, newVal: num, routedTo: 'lo',
          caption: 'push ' + num + ' into lo. lo holds ' + lo.length + ', hi holds ' + hi.length + '.' });
      } else {
        hi.push(num);
        snap({ line: 9, newVal: num, routedTo: 'hi',
          caption: 'push ' + num + ' into hi. hi holds ' + hi.length + ', lo holds ' + lo.length + '.' });
      }
      // rebalance so sizes differ by at most one
      if (lo.length > hi.length + 1) {
        snap({ line: 11, caption: 'lo is more than one ahead of hi. rebalance.' });
        const v = maxOf(lo);
        hi.push(v); removeOne(lo, v);
        snap({ line: 12, moving: { val: v, from: 'lo', to: 'hi' },
          caption: "move lo's max, " + v + ', up into hi and pop it from lo. sizes are within one again.' });
      } else if (hi.length > lo.length) {
        snap({ line: 14, caption: 'hi outgrew lo. rebalance the other direction.' });
        const v = minOf(hi);
        lo.push(v); removeOne(hi, v);
        snap({ line: 15, moving: { val: v, from: 'hi', to: 'lo' },
          caption: "move hi's min, " + v + ', down into lo and pop it from hi. sizes are within one again.' });
      }
      // read the median off the tops
      if (lo.length > hi.length) {
        median = maxOf(lo); medianFrom = ['lo'];
        snap({ line: 22, isMedian: true,
          caption: 'odd count, lo is larger. the median is lo\'s top, ' + median + '.' });
      } else {
        median = (maxOf(lo) + minOf(hi)) / 2; medianFrom = ['lo', 'hi'];
        snap({ line: 24, isMedian: true,
          caption: 'even count. average the two tops, (' + maxOf(lo) + ' + ' + minOf(hi) + ') / 2 = ' + median + '.' });
      }
    }
    // final flourish on the last median state
    states[states.length - 1].caption += ' sorted, the stream is 1 2 5 8 9.';
    return states;
  }

  // ---- pure repaint from one state ----
  function nodeStyle(side, v, index, s) {
    const isMoved = s.moving && s.moving.to === side && v === s.moving.val;
    const isNew = s.newVal !== null && s.routedTo === side && v === s.newVal;
    const isTop = index === 0;
    if (isMoved) return { stroke: 'var(--warn)', w: 3, fill: 'color-mix(in srgb, var(--warn) 16%, var(--panel))' };
    if (isNew) return { stroke: 'var(--accent)', w: 3, fill: 'color-mix(in srgb, var(--accent) 14%, var(--panel))' };
    if (isTop) return { stroke: 'var(--ok)', w: 2.5, fill: 'color-mix(in srgb, var(--ok) 12%, var(--panel))' };
    return { stroke: 'var(--line)', w: 1.5, fill: 'var(--panel)' };
  }

  function drawMound(side, arr, s, kids) {
    const cx = cxOf(side);
    // faint hill behind the tree
    kids.push(svg('polygon', {
      points: (cx - HILL_HALF) + ',' + HILL_BASE + ' ' + (cx + HILL_HALF) + ',' + HILL_BASE + ' ' + cx + ',' + HILL_PEAK,
      style: 'fill:var(--bg);stroke:var(--line);stroke-width:1',
    }));
    // connectors root -> children
    arr.forEach((v, i) => {
      if (i === 0) return;
      const kx = cx + (i === 1 ? -CHILD_DX : CHILD_DX);
      kids.push(svg('line', { x1: cx, y1: APEX_Y, x2: kx, y2: CHILD_Y, style: 'stroke:var(--line);stroke-width:1.5' }));
    });
    // nodes: index 0 apex (the top), 1 and 2 as children
    arr.forEach((v, i) => {
      const isApex = i === 0;
      const nx = isApex ? cx : cx + (i === 1 ? -CHILD_DX : CHILD_DX);
      const ny = isApex ? APEX_Y : CHILD_Y;
      const r = isApex ? APEX_R : CHILD_R;
      const st = nodeStyle(side, v, i, s);
      kids.push(svg('circle', { cx: nx, cy: ny, r,
        style: 'fill:' + st.fill + ';stroke:' + st.stroke + ';stroke-width:' + st.w }));
      kids.push(svg('text', { x: nx, y: ny, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: (isApex ? VAL : CVAL) + ';fill:var(--ink)' }, v));
    });
    // "top" label on the outer side of the apex
    if (arr.length > 0) {
      const tx = side === 'lo' ? cx - APEX_R - 26 : cx + APEX_R + 26;
      kids.push(svg('text', { x: tx, y: APEX_Y, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: TAG + ';fill:var(--ok)' }, 'top'));
    }
    // mound labels
    kids.push(svg('text', { x: cx, y: 270, 'text-anchor': 'middle', style: LBL },
      side === 'lo' ? 'low half' : 'high half'));
    kids.push(svg('text', { x: cx, y: 286, 'text-anchor': 'middle', style: LBL },
      (side === 'lo' ? 'max-heap' : 'min-heap') + '  |' + side + '| = ' + arr.length));
  }

  function arrow(x1, y1, x2, y2, col, w, kids) {
    kids.push(svg('line', { x1, y1, x2, y2, style: 'stroke:' + col + ';stroke-width:' + w }));
    const ang = Math.atan2(y2 - y1, x2 - x1);
    const a1 = ang + Math.PI - 0.5, a2 = ang + Math.PI + 0.5;
    kids.push(svg('polygon', {
      points: x2 + ',' + y2 + ' ' + (x2 + 10 * Math.cos(a1)) + ',' + (y2 + 10 * Math.sin(a1)) + ' ' + (x2 + 10 * Math.cos(a2)) + ',' + (y2 + 10 * Math.sin(a2)),
      style: 'fill:' + col }));
  }

  function render(s) {
    const kids = [];

    // legend
    const legend = [['new', 'var(--accent)'], ['top', 'var(--ok)'], ['moving', 'var(--warn)']];
    let lx = 14;
    legend.forEach(([txt, col]) => {
      kids.push(svg('circle', { cx: lx, cy: 18, r: 5, style: 'fill:none;stroke:' + col + ';stroke-width:2.5' }));
      kids.push(svg('text', { x: lx + 11, y: 22, style: LBL }, txt));
      lx += 78;
    });

    // the two mounds
    drawMound('lo', s.lo, s, kids);
    drawMound('hi', s.hi, s, kids);

    // median badge, centered in the gap between the tops
    const mv = s.median === null ? '?' : String(s.median);
    if (s.isMedian) {
      s.medianFrom.forEach((side) => {
        const cx = cxOf(side);
        const ex = side === 'lo' ? cx + APEX_R : cx - APEX_R;
        const bx = side === 'lo' ? 305 : 415;
        kids.push(svg('line', { x1: bx, y1: APEX_Y, x2: ex, y2: APEX_Y, style: 'stroke:var(--ok);stroke-width:2' }));
      });
    }
    kids.push(svg('rect', { x: 304, y: 131, width: 112, height: 38, rx: 8,
      style: 'fill:var(--panel);stroke:' + (s.isMedian ? 'var(--ok)' : 'var(--line)') + ';stroke-width:' + (s.isMedian ? 2.5 : 1.5) }));
    kids.push(svg('text', { x: 360, y: 145, 'text-anchor': 'middle', style: LBL }, 'median'));
    kids.push(svg('text', { x: 360, y: 162, 'text-anchor': 'middle',
      style: BADGE + ';fill:' + (s.isMedian ? 'var(--ok)' : 'var(--muted)') }, mv));

    // incoming value routing down to its heap
    if (s.incoming !== null) {
      kids.push(svg('rect', { x: 325, y: 36, width: 70, height: 32, rx: 7,
        style: 'fill:color-mix(in srgb, var(--accent) 14%, var(--panel));stroke:var(--accent);stroke-width:2' }));
      kids.push(svg('text', { x: 360, y: 52, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: VAL + ';fill:var(--accent)' }, s.incoming));
      const tx = cxOf(s.routedTo);
      arrow(360, 70, tx + (s.routedTo === 'lo' ? 30 : -30), APEX_Y - APEX_R - 4, 'var(--accent)', 2, kids);
    }

    // rebalance hop arc across the top
    if (s.moving) {
      const sx = cxOf(s.moving.from), dx = cxOf(s.moving.to);
      const startX = s.moving.from === 'lo' ? sx + APEX_R : sx - APEX_R;
      const endX = s.moving.to === 'lo' ? dx + APEX_R + 4 : dx - APEX_R - 4;
      kids.push(svg('path', {
        d: 'M ' + startX + ' ' + (APEX_Y - 8) + ' Q 360 44 ' + endX + ' ' + (APEX_Y - 8),
        style: 'fill:none;stroke:var(--warn);stroke-width:2.5' }));
      const dir = s.moving.to === 'lo' ? -1 : 1;
      arrow(endX - dir * 14, APEX_Y - 12, endX, APEX_Y - 8, 'var(--warn)', 2.5, kids);
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
