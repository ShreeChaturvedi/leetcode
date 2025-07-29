'use strict';

// Fill the LCS table for text1 = "abcde" (rows) and text2 = "ace" (cols). dp[R][C]
// is the LCS of text1's first R letters and text2's first C. The cell being written
// is --accent; a match flashes --ok and pulls the diagonal + 1; a mismatch inherits
// the larger of its up / left neighbor, and the arrow shows which one won. Settled
// cells stay muted. That fill order and the winning arrow are the lesson.
registerAnim('p60-lcs', (ctx) => {
  const T1 = 'abcde';   // rows, top to bottom
  const T2 = 'ace';     // cols, left to right
  const NR = T1.length + 1;   // 6 rows (row 0 = empty prefix)
  const NC = T2.length + 1;   // 4 cols (col 0 = empty prefix)

  const CELL = 44;
  const GX = 82, GY = 74;     // top-left of cell (0,0)
  const W = 300, H = 378;

  const cellX = (c) => GX + c * CELL;
  const cellY = (r) => GY + r * CELL;
  const ctrX = (c) => cellX(c) + CELL / 2;
  const ctrY = (r) => cellY(r) + CELL / 2;
  const mix = (c, p) => 'color-mix(in srgb, ' + c + ' ' + p + '%, transparent)';

  const LEG = 'font:11px ui-monospace,monospace';
  const HDR = 'font:600 15px ui-monospace,monospace';
  const AXIS = 'font:10px ui-monospace,monospace';
  const VAL = 'font:600 17px ui-monospace,monospace';

  // run the real recurrence, one snapshot per executed line
  function buildStates() {
    const states = [];
    const m = T1.length, n = T2.length;
    const dp = [];
    for (let r = 0; r <= m; ++r) {
      dp.push([]);
      for (let c = 0; c <= n; ++c) dp[r][c] = (r === 0 || c === 0) ? 0 : null;
    }
    const snap = (o) => states.push(Object.assign({ dp: dp.map((row) => row.slice()) }, o));

    snap({ line: 4, phase: 'init', cur: null,
      caption: "dp[i+1][j+1] holds the LCS length of text1's first i letters and text2's first j. an empty prefix scores 0, so row 0 and column 0 stay 0." });

    for (let i = 0; i < m; ++i) {
      for (let j = 0; j < n; ++j) {
        const R = i + 1, C = j + 1;
        const match = T1[i] === T2[j];
        const showCompare = (i === 0 && j === 0) || (i === 0 && j === 1);
        if (showCompare) {
          snap({ line: 7, phase: 'compare', cur: [R, C],
            diag: match ? [R - 1, C - 1] : null,
            up: match ? null : [R - 1, C], left: match ? null : [R, C - 1],
            caption: match
              ? 'text1[' + i + '] and text2[' + j + '] are both ' + T1[i] + '. the letters match, so this pair can extend the subsequence.'
              : 'text1[' + i + ']=' + T1[i] + ' and text2[' + j + ']=' + T2[j] + ' differ. at most one of them belongs in the subsequence here.' });
        }
        if (match) {
          dp[R][C] = dp[R - 1][C - 1] + 1;
          snap({ line: 8, phase: 'match', cur: [R, C], diag: [R - 1, C - 1],
            caption: T1[i] + ' matches ' + T2[j] + '. take the diagonal dp[' + (R - 1) + '][' + (C - 1) + ']=' + dp[R - 1][C - 1] + ' and add 1. dp[' + R + '][' + C + ']=' + dp[R][C] + '.' });
        } else {
          const up = dp[R - 1][C], left = dp[R][C - 1];
          dp[R][C] = Math.max(up, left);
          const winner = up >= left ? 'up' : 'left';   // std::max returns the up arg on a tie
          snap({ line: 10, phase: 'mismatch', cur: [R, C], up: [R - 1, C], left: [R, C - 1], winner,
            caption: T1[i] + ' vs ' + T2[j] + ' differ. keep the better neighbor, max(up ' + up + ', left ' + left + ')=' + dp[R][C] + '. ' + winner + ' carries.' });
        }
      }
    }
    snap({ line: 14, phase: 'done', cur: [m, n],
      caption: 'dp[' + m + '][' + n + ']=' + dp[m][n] + ' sits in the corner. the LCS of ' + T1 + ' and ' + T2 + ' is ace, length ' + dp[m][n] + '.' });
    return states;
  }

  function drawArrow(kids, from, to, col) {
    const fx = ctrX(from[1]), fy = ctrY(from[0]);
    const tx = ctrX(to[1]), ty = ctrY(to[0]);
    const dx = tx - fx, dy = ty - fy, len = Math.hypot(dx, dy) || 1;
    const ux = dx / len, uy = dy / len, trim = 17;
    const x1 = fx + ux * trim, y1 = fy + uy * trim;
    const x2 = tx - ux * trim, y2 = ty - uy * trim;
    kids.push(svg('line', { x1, y1, x2, y2, style: 'stroke:' + col + ';stroke-width:2.4' }));
    const px = -uy, py = ux, hb = 8, hw = 4.5;
    const bx = x2 - ux * hb, by = y2 - uy * hb;
    kids.push(svg('polygon', {
      points: x2 + ',' + y2 + ' ' + (bx + px * hw) + ',' + (by + py * hw) + ' ' + (bx - px * hw) + ',' + (by - py * hw),
      style: 'fill:' + col }));
  }

  function render(s) {
    const kids = [];
    const eq = (p, r, c) => !!p && p[0] === r && p[1] === c;
    const hot = (s.phase === 'match' || s.phase === 'done') ? 'var(--ok)' : 'var(--accent)';

    // legend
    const legend = [['writing', 'var(--accent)'], ['match +1', 'var(--ok)'], ['source', 'var(--muted)']];
    let lx = 12;
    legend.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 12, height: 12, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 17, y: 18, style: LEG + ';fill:var(--muted)' }, t));
      lx += 44 + t.length * 6.4;
    });

    // axis labels
    kids.push(svg('text', { x: (cellX(0) + cellX(NC)) / 2, y: GY - 32, 'text-anchor': 'middle', style: AXIS + ';fill:var(--muted)' }, 'text2'));
    kids.push(svg('text', { x: 20, y: (cellY(0) + cellY(NR)) / 2, style: AXIS + ';fill:var(--muted)' }, 'text1'));

    const curR = s.cur ? s.cur[0] : -1, curC = s.cur ? s.cur[1] : -1;

    // column headers (text2) above data columns
    for (let c = 1; c < NC; ++c) {
      const on = c === curC;
      kids.push(svg('text', { x: ctrX(c), y: GY - 12, 'text-anchor': 'middle', style: HDR + ';fill:' + (on ? hot : 'var(--muted)') }, T2[c - 1]));
    }
    // row headers (text1) left of data rows
    for (let r = 1; r < NR; ++r) {
      const on = r === curR;
      kids.push(svg('text', { x: GX - 12, y: ctrY(r), 'text-anchor': 'end', 'dominant-baseline': 'central', style: HDR + ';fill:' + (on ? hot : 'var(--muted)') }, T1[r - 1]));
    }

    // cells
    for (let r = 0; r < NR; ++r) {
      for (let c = 0; c < NC; ++c) {
        const isBase = r === 0 || c === 0;
        const isCur = eq(s.cur, r, c);
        const isDiag = eq(s.diag, r, c);
        const isUp = eq(s.up, r, c);
        const isLeft = eq(s.left, r, c);
        const val = s.dp[r][c];

        let fill = 'var(--panel)', stroke = 'var(--line)', sw = 1, dash = null;
        let tcol = isBase ? 'var(--muted)' : 'var(--ink)';
        if (isBase) fill = mix('var(--muted)', 7);

        if (isCur) {
          fill = mix(hot, s.phase === 'compare' ? 10 : 16);
          stroke = hot; sw = 2.6; tcol = hot;
        } else if (isDiag) {
          stroke = 'var(--ok)'; sw = 2; dash = '4 3';
        } else if (isUp || isLeft) {
          const won = (s.winner === 'up' && isUp) || (s.winner === 'left' && isLeft);
          stroke = won ? 'var(--accent)' : 'var(--muted)';
          sw = won ? 2.4 : 1.6; dash = '4 3';
        }

        kids.push(svg('rect', {
          x: cellX(c) + 2, y: cellY(r) + 2, width: CELL - 4, height: CELL - 4, rx: 6,
          style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + (dash ? ';stroke-dasharray:' + dash : '') }));

        const shown = isBase ? '0' : (val == null ? '' : String(val));
        if (shown !== '') {
          kids.push(svg('text', { x: ctrX(c), y: ctrY(r), 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, shown));
        }
      }
    }

    // provenance arrow into the current cell
    if (s.phase === 'match' && s.diag && s.cur) drawArrow(kids, s.diag, s.cur, 'var(--ok)');
    if (s.phase === 'mismatch' && s.cur) {
      const src = s.winner === 'up' ? s.up : s.left;
      if (src) drawArrow(kids, src, s.cur, 'var(--accent)');
    }

    if (s.phase === 'done') {
      kids.push(svg('text', { x: (cellX(0) + cellX(NC)) / 2, y: cellY(NR) + 24, 'text-anchor': 'middle', style: 'font:600 13px ui-monospace,monospace;fill:var(--ok)' }, 'LCS = ace  (length 3)'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
