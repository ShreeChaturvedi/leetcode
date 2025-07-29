'use strict';

// Grid DFS for "CODES" on a 3x4 board. One misleading branch (C-O-D-E heading down)
// shades --accent, dead-ends, then un-shades on retreat; the real path C-O-D-E-S locks
// --ok. Only the shaded cells and the path trail move. That movement is the lesson.
registerAnim('p40-grid', (ctx) => {
  const BOARD = ['CODE', 'ADBS', 'KELM'];   // r0: C O D E, r1: A D B S, r2: K E L M
  const WORD = 'CODES';

  const CELL = 58, GX = 154, GY = 100, W = 540, H = 300;
  const LBL = 'font:10px ui-monospace,monospace';
  const cellX = (c) => GX + c * CELL;
  const cellY = (r) => GY + r * CELL;
  const ctrX = (c) => cellX(c) + CELL / 2;
  const ctrY = (r) => cellY(r) + CELL / 2;
  const has = (list, r, c) => !!list && list.some((p) => p[0] === r && p[1] === c);
  const eq = (p, r, c) => !!p && p[0] === r && p[1] === c;

  // 15 snapshots, one per executed line of the displayed dfs/exist
  const states = [
    { line: 19, lock: 0, path: [], cur: [0, 0],
      caption: 'exist scans every cell as a start. the first C sits at r0 c0, so dfs launches there, seeking word[0].' },
    { line: 4, lock: 0, path: [], cur: [0, 0],
      caption: 'board[0][0] is C and word[0] is C. a match, so this cell can begin the word.' },
    { line: 7, lock: 1, path: [[0, 0]], cur: [0, 0],
      caption: "mark r0 c0 with '#' so no later branch reuses it. C is on the path. now seek O." },
    { line: 8, lock: 1, path: [[0, 0]], cur: [0, 0], bad: [[1, 0]],
      caption: 'look down for O. r1 c0 is A, not O, so that direction dies.' },
    { line: 10, lock: 2, path: [[0, 0], [0, 1]], cur: [0, 1],
      caption: 'look right. r0 c1 is O, word[1]. recurse into it and mark it on the path.' },
    { line: 8, lock: 3, path: [[0, 0], [0, 1], [1, 1]], cur: [1, 1],
      caption: 'from O, down is r1 c1 = D, word[2]. take it. this branch will mislead.' },
    { line: 8, lock: 4, path: [[0, 0], [0, 1], [1, 1], [2, 1]], cur: [2, 1],
      caption: 'from D, down is r2 c1 = E, word[3]. the path keeps growing.' },
    { line: 11, lock: 4, path: [[0, 0], [0, 1], [1, 1], [2, 1]], cur: [2, 1], bad: [[2, 2], [2, 0]],
      caption: 'seek S from this E. down runs off the grid, up is on the path, right is L, left is K. no neighbor is S, dead end.' },
    { line: 12, lock: 3, path: [[0, 0], [0, 1], [1, 1]], cur: [1, 1], restore: [2, 1],
      caption: 'retreat. restore r2 c1 to E and un-mark it. the E un-shades, free again for other paths.' },
    { line: 12, lock: 2, path: [[0, 0], [0, 1]], cur: [0, 1], restore: [1, 1],
      caption: 'back in the D frame, right B and left A are not E either. restore r1 c1 to D. the misleading branch is gone.' },
    { line: 10, lock: 3, path: [[0, 0], [0, 1], [0, 2]], cur: [0, 2],
      caption: 'back at O, its next direction is right. r0 c2 is D, word[2]. take the other D.' },
    { line: 10, lock: 4, path: [[0, 0], [0, 1], [0, 2], [0, 3]], cur: [0, 3],
      caption: 'from that D, right is r0 c3 = E, word[3]. keep matching.' },
    { line: 8, lock: 4, path: [[0, 0], [0, 1], [0, 2], [0, 3]], cur: [1, 3],
      caption: 'from E, down is r1 c3 = S, word[4] and the last letter.' },
    { line: 5, lock: 5, path: [[0, 0], [0, 1], [0, 2], [0, 3], [1, 3]], cur: [1, 3], found: true,
      caption: 'pos + 1 equals word length. every letter matched, return true up the stack.' },
    { line: 19, lock: 5, path: [[0, 0], [0, 1], [0, 2], [0, 3], [1, 3]], cur: null, found: true,
      caption: 'exist returns true. CODES traces C, O, D, E, S through the grid.' },
  ];

  function render(s) {
    const kids = [];
    const pathCol = s.found ? 'var(--ok)' : 'var(--accent)';

    // legend across the top
    const legend = [['on path', 'var(--accent)'], ['dead end', 'var(--bad)'],
      ['un-marked', 'var(--warn)'], ['found', 'var(--ok)']];
    let lx = 12;
    legend.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 9, width: 12, height: 12, rx: 3,
        style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 17, y: 19, style: LBL + ';fill:var(--muted)' }, t));
      lx += 40 + t.length * 6.6;
    });

    // word track, committed letters ok, the frontier letter accent
    const bw = 30, gap = 8, wtot = WORD.length * bw + (WORD.length - 1) * gap;
    const wx0 = (W - wtot) / 2, wy = 42;
    kids.push(svg('text', { x: wx0 - 12, y: wy + 20, 'text-anchor': 'end', style: LBL + ';fill:var(--muted)' }, 'word'));
    for (let k = 0; k < WORD.length; ++k) {
      const x = wx0 + k * (bw + gap);
      const committed = k < s.lock;
      const frontier = k === s.lock && !s.found;
      const col = committed ? 'var(--ok)' : frontier ? 'var(--accent)' : 'var(--muted)';
      kids.push(svg('rect', { x, y: wy, width: bw, height: 30, rx: 5,
        style: 'fill:var(--panel);stroke:' + col + ';stroke-width:' + (committed || frontier ? 2 : 1) }));
      kids.push(svg('text', { x: x + bw / 2, y: wy + 16, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:600 16px ui-monospace,monospace;fill:' + col }, WORD[k]));
    }

    // cell rects with a shading overlay for on-path / dead-end cells
    for (let r = 0; r < BOARD.length; ++r) {
      for (let c = 0; c < BOARD[r].length; ++c) {
        const onPath = has(s.path, r, c), isCur = eq(s.cur, r, c);
        const isBad = has(s.bad, r, c), isRestore = eq(s.restore, r, c);
        let stroke = 'var(--line)', sw = 1, dash = null;
        if (isBad) { stroke = 'var(--bad)'; sw = 2.5; }
        else if (isRestore) { stroke = 'var(--warn)'; sw = 2; dash = '4 3'; }
        else if (onPath || isCur) { stroke = pathCol; sw = isCur ? 3 : 2; }
        const bst = 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw + (dash ? ';stroke-dasharray:' + dash : '');
        kids.push(svg('rect', { x: cellX(c) + 3, y: cellY(r) + 3, width: CELL - 6, height: CELL - 6, rx: 8, style: bst }));
        const tint = isBad ? 'var(--bad)' : (onPath || isCur) ? pathCol : null;
        if (tint) {
          kids.push(svg('rect', { x: cellX(c) + 3, y: cellY(r) + 3, width: CELL - 6, height: CELL - 6, rx: 8,
            style: 'fill:' + tint + ';fill-opacity:0.15;stroke:none' }));
        }
      }
    }

    // path trail: connect committed cells in order, extend to cur if it reaches ahead
    const trail = (s.path || []).slice();
    if (s.cur && !has(s.path, s.cur[0], s.cur[1])) trail.push(s.cur);
    if (trail.length >= 2) {
      kids.push(svg('polyline', { points: trail.map((p) => ctrX(p[1]) + ',' + ctrY(p[0])).join(' '),
        style: 'fill:none;stroke:' + pathCol + ';stroke-width:3;stroke-linejoin:round;stroke-linecap:round;opacity:0.6' }));
    }

    // letters on top so they stay legible
    for (let r = 0; r < BOARD.length; ++r) {
      for (let c = 0; c < BOARD[r].length; ++c) {
        const onPath = has(s.path, r, c), isCur = eq(s.cur, r, c);
        const isBad = has(s.bad, r, c), isRestore = eq(s.restore, r, c);
        const col = isBad ? 'var(--bad)' : isRestore ? 'var(--warn)'
          : (onPath || isCur) ? pathCol : 'var(--ink)';
        kids.push(svg('text', { x: ctrX(c), y: ctrY(r), 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: 'font:600 22px ui-monospace,monospace;fill:' + col }, BOARD[r][c]));
      }
    }

    if (s.found) {
      kids.push(svg('text', { x: W / 2, y: H - 6, 'text-anchor': 'middle',
        style: 'font:600 12px ui-monospace,monospace;fill:var(--ok)' }, 'word found'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
