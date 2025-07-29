'use strict';

// Spiral walk of a 3x4 matrix by four shrinking walls. Each edge is peeled into the
// output (cells number themselves in spiral order), then that wall pulls inward. The
// crossing guards are the lesson: once top passes bottom, the guard skips the bottom
// pass so a lone middle row is not double-walked. That guard moment is called out.
registerAnim('p74-spiral', () => {
  const M = [[1, 2, 3, 4], [5, 6, 7, 8], [9, 10, 11, 12]];
  const ROWS = 3, COLS = 4, N = ROWS * COLS;
  const W = 560, H = 344;
  const CELL = 62, GX = 150, GY = 76;
  const cellX = (c) => GX + c * CELL;
  const cellY = (r) => GY + r * CELL;

  const LEG = 'font:11px ui-monospace,monospace';
  const RD = 'font:600 12.5px ui-monospace,monospace';
  const VAL = 'font:600 20px ui-monospace,monospace';
  const ORD = 'font:600 10px ui-monospace,monospace';
  const WLAB = 'font:700 11px ui-monospace,monospace';
  const OUT = 'font:600 13px ui-monospace,monospace';
  const GH = 'font:600 9px ui-monospace,monospace';
  const mix = (c, p) => 'color-mix(in srgb, ' + c + ' ' + p + '%, var(--panel))';

  // run the walk beat by beat: consume states carry the cells taken this step,
  // wall-move states pull one bound in. every state.line points at the displayed snippet.
  function buildStates() {
    const states = [];
    const consumed = {};
    let order = 0;
    let t = 0, b = ROWS - 1, l = 0, r = COLS - 1;
    const key = (rr, cc) => rr + ',' + cc;
    const take = (cells) => {
      const keys = [];
      for (const cell of cells) { consumed[key(cell[0], cell[1])] = ++order; keys.push(key(cell[0], cell[1])); }
      return keys;
    };
    const push = (o) => states.push(Object.assign(
      { t, b, l, r, consumed: Object.assign({}, consumed), active: [], ghost: null }, o));

    push({ line: 4, caption: 'top = 0, bottom = 2. the top and bottom walls sit on the outer rows.' });
    push({ line: 5, caption: 'left = 0, right = 3. the left and right walls sit on the outer columns.' });
    push({ line: 6, caption: 'top <= bottom and left <= right, so enter the loop. one full ring per pass.' });

    // ---- lap 1 ----
    push({ line: 7, active: take([[0, 0], [0, 1], [0, 2], [0, 3]]), caption: 'walk the top row left to right: 1, 2, 3, 4.' });
    t = 1;
    push({ line: 8, caption: 'the top row is consumed, so pull the top wall down to row 1.' });
    push({ line: 9, active: take([[1, 3], [2, 3]]), caption: 'walk the right column top to bottom: 8, 12.' });
    r = 2;
    push({ line: 10, caption: 'the right column is consumed, so pull the right wall left to column 2.' });
    push({ line: 11, caption: 'guard: top 1 <= bottom 2, a row still remains below. take the bottom row.' });
    push({ line: 12, active: take([[2, 2], [2, 1], [2, 0]]), caption: 'walk the bottom row right to left: 11, 10, 9.' });
    b = 1;
    push({ line: 13, caption: 'the bottom row is consumed, so pull the bottom wall up to row 1.' });
    push({ line: 15, caption: 'guard: left 0 <= right 2, a column still remains. take the left column.' });
    push({ line: 16, active: take([[1, 0]]), caption: 'walk the left column bottom to top: 5. the first ring is done.' });
    l = 1;
    push({ line: 17, caption: 'the left column is consumed, so pull the left wall right to column 1.' });

    // ---- lap 2 ----
    push({ line: 6, caption: 'top 1 <= bottom 1 and left 1 <= right 2, so one interior lap remains.' });
    push({ line: 7, active: take([[1, 1], [1, 2]]), caption: 'walk the top row of the interior: 6, 7.' });
    t = 2;
    push({ line: 8, caption: 'pull the top wall down to row 2. now top 2 sits below bottom 1, the walls have met.' });
    push({ line: 9, caption: 'right column pass runs r from top 2 to bottom 1, an empty range. nothing to add.' });
    r = 1;
    push({ line: 10, caption: 'pull the right wall left to column 1.' });
    push({ line: 11, ghost: [1, 1], caption: 'guard fails: top 2 > bottom 1, the middle row is already consumed. skip the bottom pass. without this guard, c walks column 1 and rewalks 6.' });
    push({ line: 15, caption: 'second guard: left 1 <= right 1 holds, but its up pass runs r from bottom 1 to top 2, empty too.' });
    push({ line: 16, caption: 'left column pass adds nothing, the range is empty.' });
    l = 2;
    push({ line: 17, caption: 'pull the left wall right to column 2.' });
    push({ line: 6, caption: 'top 2 > bottom 1, the walls have crossed. the loop ends.' });
    push({ line: 20, caption: 'return out: 1,2,3,4,8,12,11,10,9,5,6,7. every cell once, O(mn).' });
    return states;
  }

  function render(s) {
    const kids = [];
    const crossed = s.t > s.b || s.l > s.r;
    const wallCol = crossed ? 'var(--bad)' : 'var(--accent)';

    // legend
    const legend = [['current edge', 'var(--accent)'], ['consumed', 'var(--ok)'], ['walls crossed', 'var(--bad)']];
    let lx = 12;
    legend.forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 11, width: 12, height: 12, rx: 3, style: 'fill:' + mix(col, 18) + ';stroke:' + col + ';stroke-width:1.6' }));
      kids.push(svg('text', { x: lx + 18, y: 21, style: LEG + ';fill:var(--muted)' }, txt));
      lx += 30 + txt.length * 6.6;
    });

    // bounds readout, tied to the caption numbers
    const rd = [['top', s.t, s.t > s.b], ['bottom', s.b, s.t > s.b], ['left', s.l, s.l > s.r], ['right', s.r, s.l > s.r]];
    let rx = 12;
    rd.forEach(([nm, val, cr]) => {
      const label = nm + ' = ' + val;
      kids.push(svg('text', { x: rx, y: 47, style: RD + ';fill:' + (cr ? 'var(--bad)' : 'var(--ink)') }, label));
      rx += label.length * 7.4 + 18;
    });

    // grid cells, value centered, small order badge once consumed
    for (let r = 0; r < ROWS; ++r) {
      for (let c = 0; c < COLS; ++c) {
        const k = r + ',' + c;
        const ord = s.consumed[k];
        const active = s.active.indexOf(k) !== -1;
        const done = ord !== undefined;
        let fill = 'var(--panel)', stroke = 'var(--line)', sw = 1.2, tcol = 'var(--ink)';
        if (active) { fill = mix('var(--accent)', 18); stroke = 'var(--accent)'; sw = 2.8; tcol = 'var(--accent)'; }
        else if (done) { fill = mix('var(--ok)', 12); stroke = 'var(--ok)'; sw = 1.6; tcol = 'var(--ok)'; }
        kids.push(svg('rect', { x: cellX(c) + 3, y: cellY(r) + 3, width: CELL - 6, height: CELL - 6, rx: 7,
          style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
        kids.push(svg('text', { x: cellX(c) + CELL / 2, y: cellY(r) + CELL / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, M[r][c]));
        if (done) {
          kids.push(svg('text', { x: cellX(c) + 10, y: cellY(r) + 17, 'text-anchor': 'middle', style: ORD + ';fill:' + (active ? 'var(--accent)' : 'var(--ok)') }, ord));
        }
      }
    }

    // the four walls, drawn as the sides of the active rectangle, closing in
    const x0 = cellX(s.l), x1 = cellX(s.r) + CELL;
    const y0 = cellY(s.t), y1 = cellY(s.b) + CELL;
    const wall = (x1a, y1a, x2a, y2a) => kids.push(svg('line', { x1: x1a, y1: y1a, x2: x2a, y2: y2a,
      style: 'stroke:' + wallCol + ';stroke-width:4;stroke-linecap:round' }));
    wall(x0, y0, x1, y0);   // top
    wall(x0, y1, x1, y1);   // bottom
    wall(x0, y0, x0, y1);   // left
    wall(x1, y0, x1, y1);   // right

    // wall labels, in the margins, offset so they never collide when the walls meet
    kids.push(svg('text', { x: GX - 10, y: y0 - 4, 'text-anchor': 'end', style: WLAB + ';fill:' + wallCol }, 'top'));
    kids.push(svg('text', { x: GX - 10, y: y1 + 14, 'text-anchor': 'end', style: WLAB + ';fill:' + wallCol }, 'bottom'));
    kids.push(svg('text', { x: x0 - 6, y: GY - 9, 'text-anchor': 'end', style: WLAB + ';fill:' + wallCol }, 'left'));
    kids.push(svg('text', { x: x1 + 6, y: GY - 9, 'text-anchor': 'start', style: WLAB + ';fill:' + wallCol }, 'right'));

    // the guard moment: ghost the cell the missing guard would rewalk
    if (s.ghost) {
      const gr = s.ghost[0], gc = s.ghost[1];
      kids.push(svg('rect', { x: cellX(gc) + 3, y: cellY(gr) + 3, width: CELL - 6, height: CELL - 6, rx: 7,
        style: 'fill:none;stroke:var(--bad);stroke-width:2.6;stroke-dasharray:5 3' }));
      kids.push(svg('text', { x: cellX(gc) + CELL / 2, y: cellY(gr) + CELL / 2 + 15, 'text-anchor': 'middle', style: GH + ';fill:var(--bad)' }, 'rewalk'));
    }

    // output strip: the return value building in spiral order
    const OW = 30, OG = 4;
    const totalW = N * (OW + OG) - OG;
    const sx0 = (W - totalW) / 2, oy = 298;
    kids.push(svg('text', { x: sx0 - 8, y: oy + 17, 'text-anchor': 'end', style: OUT + ';fill:var(--muted)' }, 'out'));
    const ordered = Object.keys(s.consumed).sort((a, b) => s.consumed[a] - s.consumed[b]);
    for (let k = 0; k < N; ++k) {
      const bx = sx0 + k * (OW + OG);
      if (k < ordered.length) {
        const parts = ordered[k].split(',');
        const rr = Number(parts[0]), cc = Number(parts[1]);
        const isAct = s.active.indexOf(ordered[k]) !== -1;
        const col = isAct ? 'var(--accent)' : 'var(--ok)';
        kids.push(svg('rect', { x: bx, y: oy, width: OW, height: 26, rx: 5, style: 'fill:' + mix(col, 16) + ';stroke:' + col + ';stroke-width:' + (isAct ? 2.4 : 1.5) }));
        kids.push(svg('text', { x: bx + OW / 2, y: oy + 17, 'text-anchor': 'middle', style: OUT + ';fill:' + col }, M[rr][cc]));
      } else {
        kids.push(svg('rect', { x: bx, y: oy, width: OW, height: 26, rx: 5, style: 'fill:none;stroke:var(--line);stroke-width:1;stroke-dasharray:3 3' }));
      }
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
