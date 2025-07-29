'use strict';

// Rotate 3x3 clockwise = transpose (mirror across the main diagonal) then reverse each row.
// Phase 1 swaps off-diagonal pairs across the dashed axis; phase 2 flips each row left to
// right. Only the highlighted cells and the running matrix values move. That is the lesson.
registerAnim('p73-rotate', (ctx) => {
  const N = 3;
  const CELL = 62, GAP = 6;
  const GX = 52, GY = 60;                       // grid origin
  const GRID = N * CELL + (N - 1) * GAP;        // 198
  const W = 300, H = 292;

  const NUM   = 'font:600 22px ui-monospace,monospace';
  const IDX   = 'font:10px ui-monospace,monospace;fill:var(--muted)';
  const TITLE = 'font:600 12px ui-monospace,monospace';
  const PTR   = 'font:700 10px ui-monospace,monospace';

  const titleFor = (ph) => ({
    init: 'transpose, then reverse rows',
    diag: 'step 1: transpose',
    swap: 'step 1: transpose',
    transposed: 'step 2: reverse each row',
    reverse: 'step 2: reverse each row',
    done: 'rotated 90 clockwise, in place',
  }[ph] || '');

  // run the real algorithm, one snapshot per line executed
  function buildStates() {
    const states = [];
    const m = [[1, 2, 3], [4, 5, 6], [7, 8, 9]];
    const snap = () => m.map((r) => r.slice());
    const push = (o) => states.push(Object.assign({ m: snap(), hi: [], axis: false, row: null }, o));

    push({ line: 4, phase: 'init', axis: true,
      caption: 'n = 3. two moves: mirror across the main diagonal, then reverse each row. together that is a 90 clockwise turn.' });

    for (let i = 0; i < N; ++i) {
      for (let j = i; j < N; ++j) {
        if (j === i) {
          const cap = i === 0
            ? 'j starts at i, so cell (0,0) on the diagonal stays put. starting j at i touches each pair once, never twice.'
            : 'cell (' + i + ',' + i + ') is on the diagonal, it stays put too.';
          push({ line: 6, phase: 'diag', axis: true, hi: [[i, j]], caption: cap });
        } else {
          const a = m[i][j], b = m[j][i];
          const t = m[i][j]; m[i][j] = m[j][i]; m[j][i] = t;
          push({ line: 7, phase: 'swap', axis: true, hi: [[i, j], [j, i]],
            caption: 'swap (' + i + ',' + j + ') with (' + j + ',' + i + '). ' + a + ' and ' + b + ' trade sides across the diagonal.' });
        }
      }
    }

    push({ line: 10, phase: 'transposed', axis: true,
      caption: 'transpose done, rows and columns are mirrored. the second loop now reverses each row left to right.' });

    for (let i = 0; i < N; ++i) {
      const before = m[i].join(' ');
      m[i].reverse();
      const after = m[i].join(' ');
      const note = i === 0
        ? ' reversing rows makes it clockwise. reversing columns instead would turn it counterclockwise.'
        : '';
      push({ line: 11, phase: 'reverse', row: i, hi: [[i, 0], [i, 1], [i, 2]],
        caption: 'reverse row ' + i + ': ' + before + ' becomes ' + after + '.' + note });
    }

    push({ line: 13, phase: 'done',
      caption: 'done in place. the image now reads 90 clockwise, no second matrix allocated.' });

    return states;
  }

  // arrowhead at (tx,ty), pointing in the direction from (fromx,fromy) toward it
  function arrowHead(tx, ty, fromx, fromy, col) {
    const dx = tx - fromx, dy = ty - fromy;
    const len = Math.hypot(dx, dy) || 1;
    const ux = dx / len, uy = dy / len;
    const bx = tx - ux * 9, by = ty - uy * 9;
    const px = -uy, py = ux;
    const pts = tx + ',' + ty + ' ' + (bx + px * 5) + ',' + (by + py * 5) + ' ' + (bx - px * 5) + ',' + (by - py * 5);
    return svg('polygon', { points: pts, style: 'fill:' + col });
  }

  // double-headed connector, endpoints pulled back to the cell borders
  function connector(ax, ay, bx, by, col) {
    const dx = bx - ax, dy = by - ay;
    const len = Math.hypot(dx, dy) || 1;
    const ux = dx / len, uy = dy / len, m = 25;
    const sx = ax + ux * m, sy = ay + uy * m, ex = bx - ux * m, ey = by - uy * m;
    return [
      svg('line', { x1: sx, y1: sy, x2: ex, y2: ey, style: 'stroke:' + col + ';stroke-width:2.5' }),
      arrowHead(sx, sy, ex, ey, col),
      arrowHead(ex, ey, sx, sy, col),
    ];
  }

  // pure full repaint from one state
  function render(s) {
    const kids = [];
    const cellX = (c) => GX + c * (CELL + GAP);
    const cellY = (r) => GY + r * (CELL + GAP);
    const cx = (c) => cellX(c) + CELL / 2;
    const cy = (r) => cellY(r) + CELL / 2;

    // main-diagonal axis, the mirror line for the transpose
    if (s.axis) {
      kids.push(svg('line', { x1: GX, y1: GY, x2: GX + GRID, y2: GY + GRID,
        style: 'stroke:var(--muted);stroke-width:1.5;stroke-dasharray:5 4;opacity:0.65' }));
      kids.push(svg('text', { x: GX + GRID, y: GY + GRID + 14, 'text-anchor': 'end', style: IDX }, 'diagonal'));
    }

    // phase title
    kids.push(svg('text', { x: GX + GRID / 2, y: 22, 'text-anchor': 'middle',
      style: TITLE + ';fill:' + (s.phase === 'done' ? 'var(--ok)' : 'var(--muted)') }, titleFor(s.phase)));

    // column indices across the top
    for (let c = 0; c < N; ++c) {
      kids.push(svg('text', { x: cx(c), y: GY - 9, 'text-anchor': 'middle', style: IDX }, c));
    }
    // row indices down the left, active/done colored during the reverse phase
    for (let r = 0; r < N; ++r) {
      let col = 'var(--muted)';
      if (s.phase === 'reverse') col = r < s.row ? 'var(--ok)' : r === s.row ? 'var(--accent)' : 'var(--muted)';
      else if (s.phase === 'done') col = 'var(--ok)';
      kids.push(svg('text', { x: GX - 15, y: cy(r) + 4, 'text-anchor': 'middle', style: IDX + ';fill:' + col }, r));
    }

    const cellCol = (r, c) => {
      if (s.phase === 'done') return 'var(--ok)';
      if (s.phase === 'reverse') return r < s.row ? 'var(--ok)' : r === s.row ? 'var(--accent)' : 'var(--line)';
      return s.hi.some((p) => p[0] === r && p[1] === c) ? 'var(--accent)' : 'var(--line)';
    };

    // cell boxes
    for (let r = 0; r < N; ++r) {
      for (let c = 0; c < N; ++c) {
        const col = cellCol(r, c), active = col !== 'var(--line)';
        kids.push(svg('rect', { x: cellX(c), y: cellY(r), width: CELL, height: CELL, rx: 8,
          style: 'fill:var(--panel);stroke:' + col + ';stroke-width:' + (active ? 2.5 : 1) }));
      }
    }

    // transpose swap: double-headed connector between the two trading cells
    if (s.phase === 'swap' && s.hi.length === 2) {
      const a = s.hi[0], b = s.hi[1];
      connector(cx(a[1]), cy(a[0]), cx(b[1]), cy(b[0]), 'var(--accent)').forEach((el) => kids.push(el));
    }

    // reverse: horizontal double arrow in the right gutter beside the active row
    if (s.phase === 'reverse') {
      const y = cy(s.row);
      kids.push(svg('line', { x1: 262, y1: y, x2: 286, y2: y, style: 'stroke:var(--accent);stroke-width:2.5' }));
      kids.push(arrowHead(262, y, 286, y, 'var(--accent)'));
      kids.push(arrowHead(286, y, 262, y, 'var(--accent)'));
      kids.push(svg('text', { x: 274, y: y - 11, 'text-anchor': 'middle', style: PTR + ';fill:var(--accent)' }, 'flip'));
    }

    // numbers last so they stay legible over any connector
    for (let r = 0; r < N; ++r) {
      for (let c = 0; c < N; ++c) {
        const col = cellCol(r, c);
        const ink = col === 'var(--line)' ? 'var(--ink)' : col;
        kids.push(svg('text', { x: cx(c), y: cy(r), 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: NUM + ';fill:' + ink }, s.m[r][c]));
      }
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
