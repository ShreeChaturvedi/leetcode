'use strict';

// Pacific Atlantic on the classic 5x5 height grid. Reverse the flow: seed each ocean's
// edges, then climb inward to equal-or-higher cells. Pacific reach floods --accent,
// atlantic --warn, and cells both floods reach settle --ok as the answer. Only the
// shaded sets and the active climb arrow move. That movement is the lesson.
registerAnim('p44-oceans', () => {
  const H = [
    [1, 2, 2, 3, 5],
    [3, 2, 3, 4, 4],
    [2, 4, 5, 3, 1],
    [6, 7, 1, 4, 5],
    [5, 1, 1, 2, 4],
  ];
  const rows = 5, cols = 5;
  const CELL = 50, GX = 150, GY = 92, W = 560, HS = 400;
  const cellX = (c) => GX + c * CELL, cellY = (r) => GY + r * CELL;
  const ctrX = (c) => cellX(c) + CELL / 2, ctrY = (r) => cellY(r) + CELL / 2;
  const parse = (k) => k.split(',').map(Number);
  const has = (list, k) => !!list && list.indexOf(k) !== -1;
  const tint = (v) => 'color-mix(in srgb, ' + v + ' 16%, var(--panel))';
  const tintHi = (v) => 'color-mix(in srgb, ' + v + ' 26%, var(--panel))';
  const BLEND = 'color-mix(in srgb, var(--accent) 12%, color-mix(in srgb, var(--warn) 18%, var(--panel)))';

  const LEG = 'font:11px ui-monospace,monospace';
  const OCEAN = 'font:600 12px ui-monospace,monospace';
  const NUM = 'font:600 20px ui-monospace,monospace';
  const CMP = 'font:600 12px ui-monospace,monospace';
  const ANS = 'font:600 12px ui-monospace,monospace';

  // reach sets, hand-derived from the real climb (verified by the cpp asserts)
  const pL = ['0,0', '1,0', '2,0', '3,0', '4,0'];                              // pacific left edge
  const pB = pL.concat(['0,1', '0,2', '0,3', '0,4']);                          // + top edge
  const p4 = pB.concat(['2,1']);
  const p5 = p4.concat(['2,2']);
  const PAC = ['0,0', '0,1', '0,2', '0,3', '0,4', '1,0', '1,1', '1,2', '1,3',
    '1,4', '2,0', '2,1', '2,2', '3,0', '3,1', '4,0'];
  const aR = ['0,4', '1,4', '2,4', '3,4', '4,4'];                              // atlantic right edge
  const aB = aR.concat(['4,0', '4,1', '4,2', '4,3']);                          // + bottom edge
  const a10 = aB.concat(['3,0']);
  const ATL = ['0,4', '1,3', '1,4', '2,2', '2,3', '2,4', '3,0', '3,1', '3,2',
    '3,3', '3,4', '4,0', '4,1', '4,2', '4,3', '4,4'];
  const BOTH = ['0,4', '1,3', '1,4', '2,2', '3,0', '3,1', '4,0'];

  const states = [
    { line: 13, view: 'pac', pac: [],
      caption: 'twenty-five heights. water spills to any neighbor at the same height or lower. find every cell that can drain to both oceans.' },
    { line: 16, view: 'pac', pac: pL,
      caption: 'reverse the flow. seed the pacific from its edges: each left-column cell already sits on that ocean, so mark it reachable.' },
    { line: 17, view: 'pac', pac: pB,
      caption: 'seed the rest of the pacific edge, the whole top row. every border cell drains straight to the sea.' },
    { line: 7, view: 'pac', pac: p4, from: '2,0', cur: '2,1', cmp: '4 ≥ 2',
      caption: 'climb inward from a seed. right of (2,0)=2 is (2,1)=4, and 4 >= 2, so water there flows back down to the sea. mark it.' },
    { line: 7, view: 'pac', pac: p5, from: '2,1', cur: '2,2', cmp: '5 ≥ 4',
      caption: 'keep climbing. (2,2)=5 >= (2,1)=4, so it too drains out through this chain. mark it pacific.' },
    { line: 7, view: 'pac', pac: p5, from: '2,2', cur: '2,3', cmp: '3 < 5', blocked: '2,3',
      caption: 'right of (2,2)=5 is (2,3)=3. 3 < 5, water would run uphill to reach the sea, impossible. stop. only equal or higher climbs, so the test is >= and never >.' },
    { line: 4, view: 'pac', pac: PAC,
      caption: 'every cell the climb touched gets seen. the pacific reach is now complete: each blue cell can send water to the top or left edge.' },
    { line: 16, view: 'atl', atl: aR,
      caption: 'now the atlantic, the same way. its whole right column touches that ocean, so seed it. blue outlines recall the pacific set.' },
    { line: 17, view: 'atl', atl: aB,
      caption: "seed the atlantic's other edge, the bottom row. a dashed blue ring flags a cell already in the pacific set." },
    { line: 6, view: 'atl', atl: a10, from: '4,0', cur: '3,0', cmp: '6 ≥ 5',
      caption: 'climb inward again. up from (4,0)=5 is (3,0)=6, and 6 >= 5, so mark (3,0) atlantic.' },
    { line: 4, view: 'atl', atl: ATL,
      caption: 'the atlantic flood settles into every amber cell.' },
    { line: 19, view: 'both', confirmed: false,
      caption: 'overlay the two floods. scan every cell: it makes the answer only if both reached it. the blended cells are the candidates.' },
    { line: 21, view: 'both', confirmed: true, focus: '2,2',
      caption: '(2,2)=5 lies in both floods: the pacific climbed to it from the left, the atlantic from below. an interior cell that drains to both.' },
    { line: 22, view: 'both', confirmed: true,
      caption: 'return the seven cells that drain to both the pacific and the atlantic.' },
  ];

  function cellStyle(s, key) {
    let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', w = 1.2, dash = '';
    if (s.view === 'pac') {
      const inPac = has(s.pac, key);
      if (s.blocked === key) { stroke = 'var(--bad)'; fill = tint('var(--bad)'); tcol = 'var(--bad)'; w = 2.6; }
      else if (s.cur === key) { stroke = 'var(--accent)'; fill = tint('var(--accent)'); tcol = 'var(--accent)'; w = 3; }
      else if (inPac) { stroke = 'var(--accent)'; fill = tint('var(--accent)'); tcol = 'var(--accent)'; w = 2; }
    } else if (s.view === 'atl') {
      const inAtl = has(s.atl, key), inPac = has(PAC, key);
      if (s.blocked === key) { stroke = 'var(--bad)'; fill = tint('var(--bad)'); tcol = 'var(--bad)'; w = 2.6; }
      else if (s.cur === key) { stroke = 'var(--warn)'; fill = tint('var(--warn)'); tcol = 'var(--warn)'; w = 3; }
      else if (inAtl) { stroke = 'var(--warn)'; fill = tint('var(--warn)'); tcol = 'var(--warn)'; w = 2; }
      else if (inPac) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 1.4; }
    } else {
      const inPac = has(PAC, key), inAtl = has(ATL, key), isBoth = has(BOTH, key);
      if (isBoth) {
        if (s.confirmed) { stroke = 'var(--ok)'; fill = tintHi('var(--ok)'); tcol = 'var(--ok)'; w = 3; }
        else { stroke = 'var(--muted)'; fill = BLEND; tcol = 'var(--ink)'; w = 1.8; dash = '3 3'; }
      } else if (inPac) { stroke = 'var(--accent)'; fill = tint('var(--accent)'); tcol = 'var(--accent)'; w = 2; }
      else if (inAtl) { stroke = 'var(--warn)'; fill = tint('var(--warn)'); tcol = 'var(--warn)'; w = 2; }
    }
    return { stroke, fill, tcol, w, dash };
  }

  function arrow(kids, s) {
    if (!s.from || !s.cur) return;
    const [fr, fc] = parse(s.from), [cr, cc] = parse(s.cur);
    const fx = ctrX(fc), fy = ctrY(fr), gx = ctrX(cc), gy = ctrY(cr);
    const col = s.blocked === s.cur ? 'var(--bad)' : s.view === 'atl' ? 'var(--warn)' : 'var(--accent)';
    const dx = gx - fx, dy = gy - fy, len = Math.hypot(dx, dy) || 1;
    const ux = dx / len, uy = dy / len;
    const sx = fx + ux * 15, sy = fy + uy * 15, ex = gx - ux * 15, ey = gy - uy * 15;
    const px = -uy, py = ux;
    kids.push(svg('line', { x1: sx, y1: sy, x2: ex, y2: ey, style: 'stroke:' + col + ';stroke-width:2.6' }));
    kids.push(svg('polygon', { points: ex + ',' + ey + ' ' + (ex - ux * 10 + px * 5) + ',' + (ey - uy * 10 + py * 5) +
      ' ' + (ex - ux * 10 - px * 5) + ',' + (ey - uy * 10 - py * 5), style: 'fill:' + col }));
    if (s.cmp) {
      const horiz = Math.abs(dx) > Math.abs(dy);
      const mx = (fx + gx) / 2 + (horiz ? 0 : 28), my = (fy + gy) / 2 + (horiz ? -20 : 0);
      kids.push(svg('rect', { x: mx - 20, y: my - 11, width: 40, height: 20, rx: 5,
        style: 'fill:var(--panel);stroke:' + col + ';stroke-width:1.4' }));
      kids.push(svg('text', { x: mx, y: my, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: CMP + ';fill:' + col }, s.cmp));
    }
  }

  function render(s) {
    const kids = [];

    // legend
    const legend = [['pacific', 'var(--accent)'], ['atlantic', 'var(--warn)'], ['both', 'var(--ok)'], ['blocked', 'var(--bad)']];
    let lx = 14;
    legend.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 11, width: 13, height: 13, rx: 3, style: 'fill:' + tint(col) + ';stroke:' + col + ';stroke-width:1.8' }));
      kids.push(svg('text', { x: lx + 18, y: 22, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 7.2;
    });

    // ocean labels around the grid
    const midX = GX + cols * CELL / 2, midY = GY + rows * CELL / 2;
    const lxp = GX - 16, rxp = GX + cols * CELL + 16;
    kids.push(svg('text', { x: midX, y: GY - 12, 'text-anchor': 'middle', style: OCEAN + ';fill:var(--accent)' }, 'pacific'));
    kids.push(svg('text', { x: lxp, y: midY, 'text-anchor': 'middle', transform: 'rotate(-90 ' + lxp + ' ' + midY + ')', style: OCEAN + ';fill:var(--accent)' }, 'pacific'));
    kids.push(svg('text', { x: midX, y: GY + rows * CELL + 22, 'text-anchor': 'middle', style: OCEAN + ';fill:var(--warn)' }, 'atlantic'));
    kids.push(svg('text', { x: rxp, y: midY, 'text-anchor': 'middle', transform: 'rotate(90 ' + rxp + ' ' + midY + ')', style: OCEAN + ';fill:var(--warn)' }, 'atlantic'));

    // cells
    for (let r = 0; r < rows; ++r) {
      for (let c = 0; c < cols; ++c) {
        const key = r + ',' + c;
        const st = cellStyle(s, key);
        kids.push(svg('rect', { x: cellX(c) + 3, y: cellY(r) + 3, width: CELL - 6, height: CELL - 6, rx: 8,
          style: 'fill:' + st.fill + ';stroke:' + st.stroke + ';stroke-width:' + st.w + (st.dash ? ';stroke-dasharray:' + st.dash : '') }));
        // in the atlantic view, ring cells that also belong to the pacific set
        if (s.view === 'atl' && has(s.atl, key) && has(PAC, key) && s.cur !== key) {
          kids.push(svg('rect', { x: cellX(c) + 9, y: cellY(r) + 9, width: CELL - 18, height: CELL - 18, rx: 5,
            style: 'fill:none;stroke:var(--accent);stroke-width:1.5;stroke-dasharray:3 3' }));
        }
        // focus ring in the intersection view
        if (s.focus === key) {
          kids.push(svg('rect', { x: cellX(c) - 1, y: cellY(r) - 1, width: CELL + 2, height: CELL + 2, rx: 10,
            style: 'fill:none;stroke:var(--ok);stroke-width:2' }));
        }
        kids.push(svg('text', { x: ctrX(c), y: ctrY(r), 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: NUM + ';fill:' + st.tcol }, H[r][c]));
      }
    }

    // active climb arrow, on top of the cells
    arrow(kids, s);

    // answer readout
    if (s.view === 'both' && s.confirmed) {
      kids.push(svg('text', { x: midX, y: GY + rows * CELL + 42, 'text-anchor': 'middle', style: ANS + ';fill:var(--ok)' },
        '(0,4) (1,3) (1,4) (2,2) (3,0) (3,1) (4,0)'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + HS, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
