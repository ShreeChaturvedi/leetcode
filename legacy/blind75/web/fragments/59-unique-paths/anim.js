'use strict';

// Rolling-row DP for a 3 x 4 grid. The 2-D grid fills row by row: the cell being written
// is --accent with short arrows in from its up and left sources (both outlined), settled
// cells mute out. Below the grid, the single `row` array is the live memory, showing the
// rolling trick: a cell not yet reached this pass still carries the row-above (up) value.
registerAnim('p59-grid', (ctx) => {
  const M = 3, N = 4;                                   // rows, cols
  const FULL = [[1, 1, 1, 1], [1, 2, 3, 4], [1, 3, 6, 10]];   // the full table, for cell values

  // authored in execution order. row = post-step memory snapshot. wc = last interior col
  // written in the current row (drives which grid cells are filled). up/left = source cells.
  const states = [
    { line: 3, r: 0, wc: 0, c: null, up: null, left: null, phase: 'seed', row: [1, 1, 1, 1],
      caption: 'row starts as all 1s, the top grid line. one path reaches each top cell moving only right, and row[0] is never rewritten, so the left column stays 1 too.' },
    { line: 4, r: 1, wc: 0, c: null, up: null, left: null, phase: 'row', row: [1, 1, 1, 1],
      caption: 'walk the rows from 1 down to m - 1. each pass rebuilds row in place, reusing the array from the row above.' },
    { line: 5, r: 1, wc: 0, c: null, up: null, left: null, phase: 'inner', row: [1, 1, 1, 1],
      caption: 'inner loop from c = 1, so row[0] is skipped and the left column keeps its seed of 1.' },
    { line: 6, r: 1, wc: 1, c: 1, up: [0, 1], left: [1, 0], phase: 'write', row: [1, 2, 1, 1],
      formula: 'row[1] = 1 (up) + 1 (left) = 2',
      caption: 'row[1] += row[0]. the cell above holds 1, the left cell holds 1, so this cell is 2.' },
    { line: 6, r: 1, wc: 2, c: 2, up: [0, 2], left: [1, 1], phase: 'write', row: [1, 2, 3, 1],
      formula: 'row[2] = 1 (up) + 2 (left) = 3',
      caption: 'row[2] += row[1]. up is 1, left is the 2 just written, giving 3.' },
    { line: 6, r: 1, wc: 3, c: 3, up: [0, 3], left: [1, 2], phase: 'write', row: [1, 2, 3, 4],
      formula: 'row[3] = 1 (up) + 3 (left) = 4',
      caption: 'row[3] += row[2]. up 1 plus left 3 is 4. row now reads 1, 2, 3, 4, the whole second grid line.' },
    { line: 4, r: 2, wc: 0, c: null, up: null, left: null, phase: 'row', row: [1, 2, 3, 4],
      caption: 'next row. the same array is reused, so every cell still holds row 1s value, which is exactly the up value this pass needs.' },
    { line: 5, r: 2, wc: 0, c: null, up: null, left: null, phase: 'inner', row: [1, 2, 3, 4],
      caption: 'again from c = 1, leaving row[0] at 1 for the left column.' },
    { line: 6, r: 2, wc: 1, c: 1, up: [1, 1], left: [2, 0], phase: 'write', row: [1, 3, 3, 4],
      formula: 'row[1] = 2 (up) + 1 (left) = 3',
      caption: 'row[1] still holds 2 from the row above, the up value. add the left neighbor row[0] = 1 to get 3.' },
    { line: 6, r: 2, wc: 2, c: 2, up: [1, 2], left: [2, 1], phase: 'write', row: [1, 3, 6, 4],
      formula: 'row[2] = 3 (up) + 3 (left) = 6',
      caption: 'row[2] holds 3 from above, left is the 3 just written, so this cell is 6.' },
    { line: 6, r: 2, wc: 3, c: 3, up: [1, 3], left: [2, 2], phase: 'write', row: [1, 3, 6, 10],
      formula: 'row[3] = 4 (up) + 6 (left) = 10',
      caption: 'row[3] holds 4 from above, left is 6, giving 10 paths to the last cell of the row.' },
    { line: 9, r: 3, wc: 0, c: null, up: null, left: null, phase: 'return', row: [1, 3, 6, 10],
      formula: 'row[3] = 10 = C(5, 2), the corner',
      caption: 'return row[n - 1] = 10, the bottom-right corner. it matches the closed form C(m + n - 2, m - 1) = C(5, 2) = 10.' },
  ];

  const W = 600, H = 360;
  const CELL = 60, GX = 180, GY = 64;
  const cellX = (c) => GX + c * CELL;
  const cellY = (r) => GY + r * CELL;
  const ctrX = (c) => cellX(c) + CELL / 2;
  const ctrY = (r) => cellY(r) + CELL / 2;
  const SY = 266, SH = 44, sCtrY = SY + SH / 2;         // memory strip
  const mix = (col, pct) => 'color-mix(in srgb, ' + col + ' ' + pct + '%, transparent)';

  const LEG = 'font:11px ui-monospace,monospace';
  const AX = 'font:600 11px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const CELLV = 'font:600 18px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';

  const eq = (p, r, c) => !!p && p[0] === r && p[1] === c;

  // whether grid cell (r,c) already holds a value in this state
  function filled(s, r, c) {
    if (s.phase === 'return') return true;
    if (r === 0 || c === 0) return true;               // seeded row / column
    if (r < s.r) return true;                          // rows finished on earlier passes
    return r === s.r && s.wc != null && c <= s.wc && c >= 1;
  }

  function render(s) {
    const kids = [];

    // legend
    const leg = [['writing', 'var(--accent)', false], ['up / left source', 'var(--accent)', true],
      ['seed = 1', 'var(--muted)', false], ['answer', 'var(--ok)', false]];
    let lx = 12;
    leg.forEach(([t, col, dashed]) => {
      kids.push(svg('rect', { x: lx, y: 6, width: 13, height: 13, rx: 3,
        style: 'fill:none;stroke:' + col + ';stroke-width:1.8' + (dashed ? ';stroke-dasharray:3 2' : '') }));
      kids.push(svg('text', { x: lx + 18, y: 17, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 6.4;
    });

    // axis labels: n across, m down, plus per-line indices
    kids.push(svg('text', { x: GX + N * CELL / 2, y: 44, 'text-anchor': 'middle', style: AX + ';fill:var(--muted)' }, 'n = 4 (across)'));
    kids.push(svg('text', { x: 150, y: ctrY(1) + 4, 'text-anchor': 'end', style: AX + ';fill:var(--muted)' }, 'm = 3'));
    for (let c = 0; c < N; ++c) {
      kids.push(svg('text', { x: ctrX(c), y: GY - 6, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, c));
    }
    for (let r = 0; r < M; ++r) {
      kids.push(svg('text', { x: GX - 12, y: ctrY(r) + 4, 'text-anchor': 'end', style: IDX + ';fill:var(--muted)' }, r));
    }

    // grid cells
    for (let r = 0; r < M; ++r) {
      for (let c = 0; c < N; ++c) {
        const isAnswer = s.phase === 'return' && r === M - 1 && c === N - 1;
        const isCur = s.phase === 'write' && r === s.r && c === s.c;
        const isSrc = eq(s.up, r, c) || eq(s.left, r, c);
        const isFilled = filled(s, r, c);
        const isSeed = (r === 0 || c === 0);
        let fill = 'none', stroke = 'var(--line)', sw = 1, dash = '', tcol = 'var(--muted)';
        if (!isFilled) { dash = ';stroke-dasharray:3 3'; }
        else if (isAnswer) { fill = mix('var(--ok)', 15); stroke = 'var(--ok)'; sw = 2.6; tcol = 'var(--ok)'; }
        else if (isCur) { fill = mix('var(--accent)', 14); stroke = 'var(--accent)'; sw = 2.6; tcol = 'var(--accent)'; }
        else if (isSrc) { fill = 'var(--panel)'; stroke = 'var(--accent)'; sw = 2; dash = ';stroke-dasharray:4 3'; tcol = 'var(--ink)'; }
        else if (isSeed) { fill = mix('var(--muted)', 8); stroke = 'var(--line)'; sw = 1; tcol = 'var(--muted)'; }
        else { fill = 'var(--panel)'; stroke = 'var(--line)'; sw = 1; tcol = 'var(--muted)'; }
        kids.push(svg('rect', { x: cellX(c) + 3, y: cellY(r) + 3, width: CELL - 6, height: CELL - 6, rx: 8,
          style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + dash }));
        if (isFilled) {
          kids.push(svg('text', { x: ctrX(c), y: ctrY(r), 'text-anchor': 'middle', 'dominant-baseline': 'central',
            style: CELLV + ';fill:' + tcol }, FULL[r][c]));
        }
      }
    }

    // source arrows feeding the cell being written: one down from up, one right from left
    if (s.phase === 'write') {
      const r = s.r, c = s.c;
      const ax = ctrX(c), ay2 = cellY(r) + 12;         // down arrow into cur top
      kids.push(svg('line', { x1: ax, y1: cellY(r) - 11, x2: ax, y2: ay2 - 8, style: 'stroke:var(--accent);stroke-width:2' }));
      kids.push(svg('polygon', { points: ax + ',' + ay2 + ' ' + (ax - 5) + ',' + (ay2 - 8) + ' ' + (ax + 5) + ',' + (ay2 - 8), style: 'fill:var(--accent)' }));
      const ly = ctrY(r), lx2 = cellX(c) + 12;         // right arrow into cur left
      kids.push(svg('line', { x1: cellX(c) - 11, y1: ly, x2: lx2 - 8, y2: ly, style: 'stroke:var(--accent);stroke-width:2' }));
      kids.push(svg('polygon', { points: lx2 + ',' + ly + ' ' + (lx2 - 8) + ',' + (ly - 5) + ' ' + (lx2 - 8) + ',' + (ly + 5), style: 'fill:var(--accent)' }));
    }

    // memory strip: the single `row` array, updated in place
    kids.push(svg('text', { x: GX - 12, y: sCtrY + 4, 'text-anchor': 'end', style: LEG + ';fill:var(--muted)' }, 'row'));
    kids.push(svg('text', { x: cellX(N - 1) + CELL + 14, y: sCtrY + 4, 'text-anchor': 'start', style: IDX + ';fill:var(--muted)' }, 'one row = O(n)'));
    for (let c = 0; c < N; ++c) {
      let fill = 'var(--panel)', stroke = 'var(--line)', sw = 1, dash = '', tcol = 'var(--ink)';
      if (s.phase === 'return' && c === N - 1) { fill = mix('var(--ok)', 15); stroke = 'var(--ok)'; sw = 2.4; tcol = 'var(--ok)'; }
      else if (s.phase === 'write' && c === s.c) { fill = mix('var(--accent)', 14); stroke = 'var(--accent)'; sw = 2.4; tcol = 'var(--accent)'; }
      else if (s.phase === 'write' && c === s.c - 1) { stroke = 'var(--accent)'; sw = 2; dash = ';stroke-dasharray:4 3'; tcol = 'var(--ink)'; }
      else if (c === 0) { fill = mix('var(--muted)', 8); tcol = 'var(--muted)'; }
      else if (!(s.c != null && c < s.c)) { tcol = 'var(--muted)'; }   // carry: still holds the row-above value
      kids.push(svg('rect', { x: cellX(c) + 3, y: SY, width: CELL - 6, height: SH, rx: 7,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + dash }));
      kids.push(svg('text', { x: ctrX(c), y: sCtrY, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: CELLV + ';fill:' + tcol }, s.row[c]));
    }

    // formula line
    if (s.formula) {
      const col = s.phase === 'return' ? 'var(--ok)' : 'var(--muted)';
      kids.push(svg('text', { x: W / 2, y: 340, 'text-anchor': 'middle', style: FORM + ';fill:' + col }, s.formula));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
