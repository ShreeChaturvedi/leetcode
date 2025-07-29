'use strict';

// Set Matrix Zeroes, in-band markers. A 4x4 grid with two interior zeros. Pass 1 folds
// each zero into row 0 and col 0 (the marker banks) writing flags in --accent. Pass 2
// reads those flags (--warn) to wipe the interior (--ok). Pass 3 clears the two marker
// lines themselves, gated by the two bools shown as badges. The order of the phases,
// mark then wipe then clean up, is the whole lesson and is stressed in every caption.
registerAnim('p75-zero', () => {
  const R = 4, C = 4;
  const M0 = [
    [1, 1, 1, 1],
    [1, 0, 1, 1],   // zero at (1,1)
    [1, 1, 1, 1],
    [1, 1, 0, 1],   // zero at (3,2)
  ];

  const CELL = 58, PAD = 6, BOX = CELL - PAD;
  const GX = 84, GY = 92;
  const W = 520, H = 344;
  const cellX = (c) => GX + c * CELL;
  const cellY = (r) => GY + r * CELL;
  const cx = (c) => cellX(c) + BOX / 2;
  const cy = (r) => cellY(r) + BOX / 2;

  const eq = (p, r, c) => Array.isArray(p) && p[0] === r && p[1] === c;
  const readHas = (rd, r, c) => Array.isArray(rd) && rd.some((p) => p[0] === r && p[1] === c);
  const mix = (col, pct) => 'color-mix(in srgb, ' + col + ' ' + pct + '%, var(--panel))';

  const CELLTXT = 'font:600 23px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const LAB = 'font:600 11px ui-monospace,monospace';

  const PHASE_LABEL = {
    init: 'setup', bools: 'setup',
    scan: 'pass 1 . mark', boolcheck: 'pass 1 . mark', mark: 'pass 1 . mark',
    p2start: 'pass 2 . wipe', wipe: 'pass 2 . wipe',
    p3: 'pass 3 . clean up', done: 'done',
  };

  // run the real algorithm, one snapshot per teaching beat
  function buildStates() {
    const states = [];
    const m = M0.map((row) => row.slice());
    const markSet = {};   // "r,c" -> true, bank cells written as flags in pass 1
    const wipeSet = {};   // "r,c" -> true, interior cells zeroed in pass 2
    let row0 = false, col0 = false;
    const push = (o) => states.push(Object.assign({
      m: m.map((row) => row.slice()),
      markSet: Object.assign({}, markSet),
      wipeSet: Object.assign({}, wipeSet),
      row0, col0,
    }, o));

    push({ line: 4, phase: 'init',
      caption: 'rows and cols are 4. every change happens inside m, no second grid, that is the whole trick.' });
    push({ line: 5, phase: 'bools', boolFocus: 'both',
      caption: 'row0 and col0 start false. these two bools are the entire O(1) budget, they record whether row 0 or col 0 themselves began with a zero.' });
    push({ line: 7, phase: 'scan',
      caption: 'pass 1 walks every cell row by row. the two red cells are the zeros that drive everything, non-zeros are skipped.' });

    // first zero (1,1)
    push({ line: 9, phase: 'scan', scan: [1, 1],
      caption: 'at (1,1) the value is 0. fold this zero into the two marker banks.' });
    push({ line: 10, phase: 'boolcheck', scan: [1, 1], boolFocus: 'row0',
      caption: 'r is 1, not 0, so row0 stays false.' });
    push({ line: 11, phase: 'boolcheck', scan: [1, 1], boolFocus: 'col0',
      caption: 'c is 1, not 0, so col0 stays false.' });
    markSet['1,0'] = true; m[1][0] = 0;
    push({ line: 12, phase: 'mark', scan: [1, 1], focus: [1, 0],
      caption: 'write m[1][0] = 0. that flag lives in column 0 and means row 1 must be wiped.' });
    markSet['0,1'] = true; m[0][1] = 0;
    push({ line: 13, phase: 'mark', scan: [1, 1], focus: [0, 1],
      caption: 'write m[0][1] = 0. that flag lives in row 0 and means column 1 must be wiped.' });

    // second zero (3,2)
    push({ line: 9, phase: 'scan', scan: [3, 2],
      caption: 'the scan reaches (3,2), the second zero. r and c are both nonzero again, so the bools hold.' });
    markSet['3,0'] = true; m[3][0] = 0;
    push({ line: 12, phase: 'mark', scan: [3, 2], focus: [3, 0],
      caption: 'write m[3][0] = 0, the marker for row 3.' });
    markSet['0,2'] = true; m[0][2] = 0;
    push({ line: 13, phase: 'mark', scan: [3, 2], focus: [0, 2],
      caption: 'write m[0][2] = 0, the marker for column 2. pass 1 is done.' });

    push({ line: 16, phase: 'p2start',
      caption: 'every zero now lives as a flag on row 0 and column 0. only now may the wipe begin. mark first, wipe second, never interleave.' });

    // pass 2: wipe the interior, reading the two markers per cell
    const capByCell = {
      '1,2': 'pass 2 reads each cell\'s two markers. m[1][0] is 0, so (1,2) is set to 0.',
      '2,1': 'at (2,1) the row marker m[2][0] is 1, but the column marker m[0][1] is 0. either flag is enough, so it zeroes.',
      '2,3': 'at (2,3) both markers read 1, the condition is false, so it survives, the only interior 1 left.',
      '3,3': 'row 3\'s marker is 0, so (3,3) zeroes. the interior is fully wiped.',
    };
    for (let r = 1; r < R; ++r) {
      for (let c = 1; c < C; ++c) {
        const willWipe = m[r][0] === 0 || m[0][c] === 0;
        if (willWipe) { m[r][c] = 0; wipeSet[r + ',' + c] = true; }
        const key = r + ',' + c;
        if (capByCell[key]) {
          push({ line: willWipe ? 19 : 18, phase: 'wipe', wipeCell: [r, c],
            read: [[r, 0], [0, c]], wiped: willWipe, caption: capByCell[key] });
        }
      }
    }

    push({ line: 21, phase: 'p3', boolFocus: 'row0',
      caption: 'pass 3 handles the marker lines themselves. row0 is false, so leave row 0 alone, its markers are already the zeros columns 1 and 2 need.' });
    push({ line: 23, phase: 'p3', boolFocus: 'col0',
      caption: 'col0 is false too, so leave column 0. if either bool were true, we would blank that whole line now, using the memory the overwritten markers no longer hold.' });
    push({ line: 25, phase: 'done',
      caption: 'matrix zeroed in place. two passes over the grid plus a cleanup, O(1) extra beyond the two bools.' });
    return states;
  }

  function render(s) {
    const kids = [];
    const showSeeds = ['init', 'bools', 'scan', 'boolcheck', 'mark', 'p2start'].includes(s.phase);

    // marker-bank shading: row 0 band and col 0 band
    kids.push(svg('rect', { x: cellX(0) - 3, y: cellY(0) - 3, width: (C - 1) * CELL + BOX + 6, height: BOX + 6, rx: 8,
      style: 'fill:' + mix('var(--muted)', 7) + ';stroke:none' }));
    kids.push(svg('rect', { x: cellX(0) - 3, y: cellY(0) - 3, width: BOX + 6, height: (R - 1) * CELL + BOX + 6, rx: 8,
      style: 'fill:' + mix('var(--muted)', 7) + ';stroke:none' }));

    // index labels
    for (let r = 0; r < R; ++r) {
      kids.push(svg('text', { x: GX - 16, y: cy(r), 'text-anchor': 'middle', 'dominant-baseline': 'central', style: IDX + ';fill:var(--muted)' }, r));
    }
    for (let c = 0; c < C; ++c) {
      kids.push(svg('text', { x: cx(c), y: GY - 12, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, c));
    }

    // cells, colored by role
    for (let r = 0; r < R; ++r) {
      for (let c = 0; c < C; ++c) {
        const key = r + ',' + c, val = s.m[r][c];
        let fill = 'var(--panel)', stroke = 'var(--line)', sw = 1.3, dash = '', tcol = val === 0 ? 'var(--muted)' : 'var(--ink)';
        if (s.markSet[key]) { fill = mix('var(--accent)', 14); stroke = 'var(--accent)'; sw = 1.9; tcol = 'var(--accent)'; }
        if (s.wipeSet[key]) { fill = mix('var(--ok)', 15); stroke = 'var(--ok)'; sw = 1.9; tcol = 'var(--ok)'; }
        if (showSeeds && M0[r][c] === 0 && !s.markSet[key] && !s.wipeSet[key]) { fill = mix('var(--bad)', 15); stroke = 'var(--bad)'; sw = 1.9; tcol = 'var(--bad)'; }
        if (readHas(s.read, r, c)) { stroke = 'var(--warn)'; sw = 2.6; dash = '4 3'; tcol = 'var(--warn)'; }
        if (eq(s.focus, r, c)) { fill = mix('var(--accent)', 24); stroke = 'var(--accent)'; sw = 3; tcol = 'var(--accent)'; }
        if (eq(s.wipeCell, r, c)) {
          if (s.wiped) { fill = mix('var(--accent)', 24); stroke = 'var(--accent)'; sw = 3; tcol = 'var(--accent)'; }
          else { fill = 'var(--panel)'; stroke = 'var(--warn)'; sw = 2.8; dash = '4 3'; tcol = 'var(--ink)'; }
        }
        const st = 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + (dash ? ';stroke-dasharray:' + dash : '');
        kids.push(svg('rect', { x: cellX(c), y: cellY(r), width: BOX, height: BOX, rx: 8, style: st }));
        kids.push(svg('text', { x: cx(c), y: cy(r), 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CELLTXT + ';fill:' + tcol }, val));
      }
    }

    // scan caret dropping into the current cell
    if (s.scan && ['scan', 'boolcheck', 'mark'].includes(s.phase)) {
      const [r, c] = s.scan, x = cx(c), y = cellY(r) - 6;
      kids.push(svg('text', { x, y: y - 13, 'text-anchor': 'middle', style: LAB + ';fill:var(--ink)' }, 'scan'));
      kids.push(svg('polygon', { points: x + ',' + y + ' ' + (x - 7) + ',' + (y - 10) + ' ' + (x + 7) + ',' + (y - 10), style: 'fill:var(--ink)' }));
    }

    // bool badges, the whole O(1) budget
    kids.push(svg('text', { x: 344, y: 110, style: LAB + ';fill:var(--muted)' }, 'flags . O(1)'));
    const drawBadge = (y, name, val, active) => {
      const col = active ? 'var(--accent)' : 'var(--muted)';
      kids.push(svg('rect', { x: 344, y, width: 150, height: 46, rx: 9,
        style: 'fill:' + (active ? mix('var(--accent)', 12) : 'var(--panel)') + ';stroke:' + col + ';stroke-width:' + (active ? 2 : 1.4) }));
      kids.push(svg('text', { x: 358, y: y + 19, style: LAB + ';fill:var(--muted)' }, name));
      kids.push(svg('text', { x: 358, y: y + 38, style: 'font:700 15px ui-monospace,monospace;fill:' + col }, val ? 'true' : 'false'));
    };
    drawBadge(120, 'row0', s.row0, s.boolFocus === 'row0' || s.boolFocus === 'both');
    drawBadge(182, 'col0', s.col0, s.boolFocus === 'col0' || s.boolFocus === 'both');

    // legend
    const leg = [['zero', 'var(--bad)'], ['marker', 'var(--accent)'], ['reading', 'var(--warn)'], ['wiped', 'var(--ok)']];
    let lx = 14;
    leg.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 9, width: 12, height: 12, rx: 3, style: 'fill:' + mix(col, 20) + ';stroke:' + col + ';stroke-width:1.6' }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LEG + ';fill:var(--muted)' }, t));
      lx += t.length * 6.6 + 40;
    });

    // phase pill, reinforces the ordered passes
    const label = PHASE_LABEL[s.phase];
    const inPass = !['init', 'bools', 'done'].includes(s.phase);
    const pcol = inPass ? 'var(--accent)' : (s.phase === 'done' ? 'var(--ok)' : 'var(--muted)');
    const pw = label.length * 7 + 24;
    kids.push(svg('rect', { x: 200 - pw / 2, y: 32, width: pw, height: 22, rx: 11, style: 'fill:' + mix(pcol, 12) + ';stroke:' + pcol + ';stroke-width:1.4' }));
    kids.push(svg('text', { x: 200, y: 47, 'text-anchor': 'middle', style: 'font:600 12px ui-monospace,monospace;fill:' + pcol }, label));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
