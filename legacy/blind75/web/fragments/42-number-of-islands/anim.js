'use strict';

// Flood fill over a 4x4 grid holding 3 islands. The outer scan cursor walks cells,
// each land hit bumps the count badge, and its island floods cell by cell: the active
// cell shades --accent as it drains to water, then settles --ok tagged with its island
// number. Water neighbors flash --warn as the recursion's base case. Faithful to the
// displayed code order down, up, right, left. That scan-and-flood motion is the lesson.
registerAnim('p42-flood', () => {
  const G0 = [
    ['1', '1', '0', '0'],
    ['1', '0', '0', '1'],
    ['0', '0', '0', '0'],
    ['0', '1', '1', '0'],
  ];
  const ROWS = 4, COLS = 4;
  const CELL = 56, GX = 170, GY = 96, W = 540, H = 346;
  const cellX = (c) => GX + c * CELL;
  const cellY = (r) => GY + r * CELL;
  const ctrX = (c) => cellX(c) + (CELL - 6) / 2;
  const ctrY = (r) => cellY(r) + (CELL - 6) / 2;
  const eq = (p, r, c) => !!p && p[0] === r && p[1] === c;
  const tint = (v) => 'color-mix(in srgb, ' + v + ' 14%, var(--panel))';

  const LEG = 'font:11px ui-monospace,monospace';
  const LAB = 'font:600 11px ui-monospace,monospace';
  const CELLTXT = 'font:600 22px ui-monospace,monospace';

  // island membership as cells are sunk, kept as small literals per beat
  const I1a = { '0,0': 1 };
  const I1b = { '0,0': 1, '1,0': 1 };
  const I1 = { '0,0': 1, '1,0': 1, '0,1': 1 };
  const I12 = Object.assign({ '1,3': 2 }, I1);
  const I123a = Object.assign({ '3,1': 3 }, I12);
  const I123 = Object.assign({ '3,2': 3 }, I123a);

  // hand-authored to mirror the real scan + recursive sink, one beat per teaching step
  const states = [
    { line: 12, count: 0, owner: {},
      caption: 'start the count at zero. the outer loops read every cell row by row, and each unvisited land cell begins a fresh island.' },
    { line: 15, count: 0, owner: {}, scan: [0, 0],
      caption: "cell (0,0) holds '1', land not visited yet. that is the start of a new island." },
    { line: 16, count: 1, owner: {}, scan: [0, 0],
      caption: 'bump the count to 1. before scanning on, erase this whole island so none of its other cells is counted again.' },
    { line: 17, count: 1, owner: {}, scan: [0, 0], flood: [0, 0],
      caption: 'call sink on (0,0) to flood fill the island, overwriting all of its land to water.' },
    { line: 4, count: 1, owner: I1a, flood: [0, 0],
      caption: 'overwrite (0,0) to water right away. marking it visited before recursing stops a neighbor from bouncing back into it.' },
    { line: 5, count: 1, owner: I1a, probe: [1, 0],
      caption: 'look down from (0,0). cell (1,0) is land, so recurse into it.' },
    { line: 4, count: 1, owner: I1b, flood: [1, 0],
      caption: 'sink (1,0) as well, overwriting it to water. the island keeps spreading down.' },
    { line: 5, count: 1, owner: I1b, probe: [2, 0],
      caption: 'from (1,0) look down at (2,0).' },
    { line: 3, count: 1, owner: I1b, ret: [2, 0],
      caption: '(2,0) is water, so sink returns at once. that guard is the base case that ends the recursion.' },
    { line: 7, count: 1, owner: I1b, probe: [0, 1],
      caption: 'the down branch is spent. back at (0,0), the right neighbor (0,1) is land.' },
    { line: 4, count: 1, owner: I1, flood: [0, 1],
      caption: 'sink (0,1), the last land in island 1. this flood fill is finished.' },
    { line: 15, count: 1, owner: I1, scan: [0, 1],
      caption: 'the scan resumes. (0,1) reads water now, so it starts nothing, and it glides over the water cells that follow.' },
    { line: 15, count: 1, owner: I1, scan: [1, 3],
      caption: 'at (1,3) the scan meets land the first flood never touched. a second island.' },
    { line: 16, count: 2, owner: I1, scan: [1, 3],
      caption: 'count becomes 2.' },
    { line: 4, count: 2, owner: I12, flood: [1, 3],
      caption: 'sink (1,3). every neighbor is water or off the grid, so this island is a single cell.' },
    { line: 15, count: 2, owner: I12, scan: [3, 1],
      caption: 'the scan sweeps the empty middle rows and finds land at (3,1). a third island.' },
    { line: 16, count: 3, owner: I12, scan: [3, 1],
      caption: 'count becomes 3.' },
    { line: 4, count: 3, owner: I123a, flood: [3, 1],
      caption: 'sink (3,1), then explore its neighbors for more land.' },
    { line: 7, count: 3, owner: I123a, probe: [3, 2],
      caption: 'the right neighbor (3,2) is land, part of the same island. recurse into it.' },
    { line: 4, count: 3, owner: I123, flood: [3, 2],
      caption: 'sink (3,2). island 3 is fully flooded.' },
    { line: 21, count: 3, owner: I123, done: true,
      caption: 'the scan reaches the end with every land cell sunk. return count, 3 islands.' },
  ];

  function render(s) {
    const kids = [];

    // legend across the top, above the grid
    const legend = [['flooding', 'var(--accent)'], ['island', 'var(--ok)'], ['base case', 'var(--warn)']];
    let lx = 150;
    legend.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 12, width: 13, height: 13, rx: 3, style: 'fill:' + tint(col) + ';stroke:' + col + ';stroke-width:1.6' }));
      kids.push(svg('text', { x: lx + 18, y: 22, style: LEG + ';fill:var(--muted)' }, t));
      lx += t.length * 6.7 + 40;
    });

    // count badge, top-left
    const badgeCol = s.done ? 'var(--ok)' : (s.count > 0 ? 'var(--accent)' : 'var(--muted)');
    kids.push(svg('rect', { x: 14, y: 40, width: 116, height: 46, rx: 9, style: 'fill:' + tint(badgeCol) + ';stroke:' + badgeCol + ';stroke-width:1.8' }));
    kids.push(svg('text', { x: 26, y: 58, style: LAB + ';fill:var(--muted)' }, 'islands'));
    kids.push(svg('text', { x: 26, y: 80, style: 'font:700 22px ui-monospace,monospace;fill:' + badgeCol }, String(s.count)));

    // grid cells
    for (let r = 0; r < ROWS; ++r) {
      for (let c = 0; c < COLS; ++c) {
        const key = r + ',' + c;
        const isl = s.owner[key];
        const sunk = isl !== undefined;
        const base = G0[r][c];
        let ch, fill, stroke, tcol, sw = 1.4, dash = '';
        if (eq(s.flood, r, c)) {
          ch = sunk ? '0' : base;                 // call beat still '1', overwrite beat '0'
          fill = 'color-mix(in srgb, var(--accent) 20%, var(--panel))'; stroke = 'var(--accent)'; sw = 3; tcol = 'var(--accent)';
        } else if (eq(s.ret, r, c)) {
          ch = base; fill = 'var(--panel)'; stroke = 'var(--warn)'; sw = 2.2; dash = '4 3'; tcol = 'var(--warn)';
        } else if (eq(s.probe, r, c)) {
          ch = base; fill = 'var(--panel)'; stroke = 'var(--accent)'; sw = 2.2; dash = '4 3'; tcol = 'var(--accent)';
        } else if (sunk) {
          ch = String(isl); fill = tint('var(--ok)'); stroke = 'var(--ok)'; sw = 2; tcol = 'var(--ok)';
        } else if (base === '1') {
          ch = '1'; fill = 'color-mix(in srgb, var(--muted) 15%, var(--panel))'; stroke = 'var(--line)'; sw = 1.4; tcol = 'var(--ink)';
        } else {
          ch = '0'; fill = 'var(--panel)'; stroke = 'var(--line)'; sw = 1.2; tcol = 'var(--muted)';
        }
        kids.push(svg('rect', { x: cellX(c), y: cellY(r), width: CELL - 6, height: CELL - 6, rx: 7,
          style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + (dash ? ';stroke-dasharray:' + dash : '') }));
        kids.push(svg('text', { x: ctrX(c), y: ctrY(r), 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: CELLTXT + ';fill:' + tcol }, ch));
      }
    }

    // scan cursor: a caret dropping into the current cell
    if (s.scan) {
      const [r, c] = s.scan;
      const x = ctrX(c), y = cellY(r) - 5;
      kids.push(svg('text', { x, y: y - 15, 'text-anchor': 'middle', style: LAB + ';fill:var(--ink)' }, 'scan'));
      kids.push(svg('polygon', { points: x + ',' + y + ' ' + (x - 7) + ',' + (y - 11) + ' ' + (x + 7) + ',' + (y - 11),
        style: 'fill:var(--ink)' }));
    }

    if (s.done) {
      kids.push(svg('text', { x: GX + (COLS * CELL - 6) / 2, y: H - 8, 'text-anchor': 'middle',
        style: 'font:600 13px ui-monospace,monospace;fill:var(--ok)' }, '3 islands'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
