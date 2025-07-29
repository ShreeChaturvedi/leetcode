'use strict';

// Minimum window substring: s = ADOBECODEBANC, t = ABC. The window [l, r] slides right to
// cover t, then l shrinks to the minimum. need vs window counts drive have; that tally is
// the lesson: have only rises when a window count hits its need, never on a spare copy.
registerAnim('p15-window', () => {
  const S = 'ADOBECODEBANC';
  const N = S.length;                          // 13
  const CW = 40, GAP = 2, X0 = 30;
  const cellX = (i) => X0 + i * (CW + GAP);     // left edge of cell i
  const cellC = (i) => cellX(i) + CW / 2;       // center x of cell i
  const CY = 60, CH = 44;                       // cell top, cell height
  const BOT = CY + CH;                          // cell bottom = 104

  const LBL = 'font:10px ui-monospace,monospace;letter-spacing:.06em';
  const LET = 'font:600 18px ui-monospace,monospace;fill:var(--ink)';
  const PTR = 'font:700 12px ui-monospace,monospace';
  const CHIP = 'font:600 12px ui-monospace,monospace';
  const TALLY = 'font:600 13px ui-monospace,monospace';

  const NEED = [['A', 1], ['B', 1], ['C', 1]];  // t = ABC, each needed once
  const REQ = 3;

  // curated snapshots of the real run, one per executed line of the synced snippet.
  // r / l = pointer indices, wa/wb/wc = window counts of A/B/C, have = distinct covered,
  // bl/blen = current best window, mark = a cell to flag this step.
  const states = [
    { line: 5, r: null, l: null, have: 0, wa: 0, wb: 0, wc: 0, bl: null,
      caption: 'Tally what t needs: A x1, B x1, C x1.' },
    { line: 7, r: null, l: null, have: 0, wa: 0, wb: 0, wc: 0, bl: null,
      caption: 'Count the distinct characters t needs: required = 3, the target for have.' },
    { line: 10, r: null, l: 0, have: 0, wa: 0, wb: 0, wc: 0, bl: null,
      caption: 'best_len starts at |s|+1 = 14, the "no window yet" sentinel.' },
    { line: 14, r: 0, l: 0, have: 1, wa: 1, wb: 0, wc: 0, bl: null, mark: { t: 'bump', i: 0 },
      caption: 'r=0 A: window[A] reaches need, so have = 1 / 3.' },
    { line: 14, r: 1, l: 0, have: 1, wa: 1, wb: 0, wc: 0, bl: null,
      caption: 'r=1 D: D is not in t, the window just widens. have stays 1 / 3.' },
    { line: 14, r: 3, l: 0, have: 2, wa: 1, wb: 1, wc: 0, bl: null, mark: { t: 'bump', i: 3 },
      caption: 'r=3 B: window[B] reaches need, have = 2 / 3. (O at r=2 was skipped, not needed.)' },
    { line: 14, r: 5, l: 0, have: 3, wa: 1, wb: 1, wc: 1, bl: null, mark: { t: 'bump', i: 5 },
      caption: 'r=5 C: window[C] reaches need, have = 3 / 3. The window ADOBEC now covers t.' },
    { line: 15, r: 5, l: 0, have: 3, wa: 1, wb: 1, wc: 1, bl: null,
      caption: 'have == required, the window is valid. Enter the shrink loop.' },
    { line: 17, r: 5, l: 0, have: 3, wa: 1, wb: 1, wc: 1, bl: 0, blen: 6, mark: { t: 'record' },
      caption: 'Length 6 < 14, record best = ADOBEC (len 6).' },
    { line: 22, r: 5, l: 0, have: 2, wa: 0, wb: 1, wc: 1, bl: 0, blen: 6, mark: { t: 'leave', i: 0 },
      caption: 'Drop l=0 A: window[A] falls to 0, below need, so have = 2. left advances and the shrink stops.' },
    { line: 14, r: 9, l: 1, have: 2, wa: 0, wb: 2, wc: 1, bl: 0, blen: 6, mark: { t: 'nobump', i: 9 },
      caption: 'r=9 B: a second B. window[B] is 2 but need is 1, so window[B] == need is false. have stays 2 / 3, no bump.' },
    { line: 14, r: 10, l: 1, have: 3, wa: 1, wb: 2, wc: 1, bl: 0, blen: 6, mark: { t: 'bump', i: 10 },
      caption: 'r=10 A: window[A] reaches need again, have = 3 / 3. Covered once more.' },
    { line: 15, r: 10, l: 1, have: 3, wa: 1, wb: 2, wc: 1, bl: 0, blen: 6,
      caption: 'Valid again, enter the shrink loop.' },
    { line: 23, r: 10, l: 5, have: 3, wa: 1, wb: 1, wc: 1, bl: 0, blen: 6,
      caption: 'Trim D, O, B, E off the front: each is unneeded or a spare copy, so have stays 3 / 3. left walks to 5.' },
    { line: 16, r: 10, l: 5, have: 3, wa: 1, wb: 1, wc: 1, bl: 0, blen: 6,
      caption: 'Window CODEBA is len 6, not < 6, so best is unchanged.' },
    { line: 22, r: 10, l: 5, have: 2, wa: 1, wb: 1, wc: 0, bl: 0, blen: 6, mark: { t: 'leave', i: 5 },
      caption: 'Drop l=5 C: window[C] falls below need, have = 2. Shrink stops.' },
    { line: 14, r: 12, l: 6, have: 3, wa: 1, wb: 1, wc: 1, bl: 0, blen: 6, mark: { t: 'bump', i: 12 },
      caption: 'r=12 C: window[C] reaches need, have = 3 / 3. (N at r=11 was skipped.)' },
    { line: 15, r: 12, l: 6, have: 3, wa: 1, wb: 1, wc: 1, bl: 0, blen: 6,
      caption: 'Valid, enter the shrink loop.' },
    { line: 23, r: 12, l: 8, have: 3, wa: 1, wb: 1, wc: 1, bl: 0, blen: 6,
      caption: 'Trim O, D off the front: windows len 7 then 6, neither < 6, so no record. have stays 3 / 3, left walks to 8.' },
    { line: 17, r: 12, l: 8, have: 3, wa: 1, wb: 1, wc: 1, bl: 8, blen: 5, mark: { t: 'record' },
      caption: 'Window EBANC is len 5, and 5 < 6, so record best = EBANC (len 5).' },
    { line: 23, r: 12, l: 9, have: 3, wa: 1, wb: 1, wc: 1, bl: 8, blen: 5,
      caption: 'Trim E off the front, unneeded, so have stays 3 / 3, left walks to 9.' },
    { line: 17, r: 12, l: 9, have: 3, wa: 1, wb: 1, wc: 1, bl: 9, blen: 4, mark: { t: 'record' },
      caption: 'Window BANC is len 4, and 4 < 5, so record best = BANC (len 4), the new smallest window.' },
    { line: 22, r: 12, l: 9, have: 2, wa: 1, wb: 0, wc: 1, bl: 9, blen: 4, mark: { t: 'leave', i: 9 },
      caption: 'Drop l=9 B: window[B] falls below need, have = 2. Shrink stops.' },
    { line: 26, r: 12, l: 10, have: 2, wa: 1, wb: 0, wc: 1, bl: 9, blen: 4, done: true,
      caption: 'r reaches the end. best_len 4 != 14, so return s.substr(9, 4) = BANC.' },
  ];

  const winOf = (s) => [s.wa, s.wb, s.wc];

  function render(s) {
    const W = 600, H = 218;
    const kids = [];

    // header: what t needs, and the color key
    kids.push(svg('text', { x: X0, y: 16, style: LBL + ';fill:var(--muted)' }, 't = ABC'));
    kids.push(svg('rect', { x: 132, y: 8, width: 10, height: 10, rx: 2, style: 'fill:var(--ok)' }));
    kids.push(svg('text', { x: 147, y: 16, style: LBL + ';fill:var(--muted)' }, 'count meets need'));
    kids.push(svg('rect', { x: 300, y: 8, width: 10, height: 10, rx: 2, style: 'fill:var(--warn)' }));
    kids.push(svg('text', { x: 315, y: 16, style: LBL + ';fill:var(--muted)' }, 'spare copy'));

    // best window: an --ok outline behind the cells, drawn first
    if (s.bl != null) {
      const bx = cellX(s.bl) - 4;
      const bw = (s.blen - 1) * (CW + GAP) + CW + 8;
      kids.push(svg('rect', { x: bx, y: CY - 5, width: bw, height: CH + 10, rx: 8,
        style: 'fill:none;stroke:var(--ok);stroke-width:2.5;stroke-dasharray:4 3' }));
      kids.push(svg('text', { x: bx + 2, y: CY - 9, style: LBL + ';fill:var(--ok)' }, s.done ? 'answer' : 'best'));
    }

    // character cells
    for (let i = 0; i < N; ++i) {
      const inWin = s.r != null && i >= s.l && i <= s.r;
      const fill = inWin ? 'color-mix(in srgb, var(--accent) 15%, var(--panel))' : 'var(--panel)';
      let stroke = 'var(--line)', sw = 1;
      if (s.mark && s.mark.i === i) {
        if (s.mark.t === 'leave') { stroke = 'var(--bad)'; sw = 2.5; }
        else if (s.mark.t === 'bump') { stroke = 'var(--ok)'; sw = 2.5; }
        else if (s.mark.t === 'nobump') { stroke = 'var(--warn)'; sw = 2.5; }
      }
      kids.push(svg('rect', { x: cellX(i), y: CY, width: CW, height: CH, rx: 6,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cellC(i), y: CY + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: LET }, S[i]));
    }

    // r pointer above its cell, pointing down
    if (s.r != null) {
      const px = cellC(s.r);
      kids.push(svg('text', { x: px, y: 34, 'text-anchor': 'middle', style: PTR + ';fill:var(--accent)' }, 'r'));
      kids.push(svg('line', { x1: px, y1: 38, x2: px, y2: 49, style: 'stroke:var(--accent);stroke-width:1.5' }));
      kids.push(svg('polygon', { points: px + ',' + (CY - 2) + ' ' + (px - 5) + ',49 ' + (px + 5) + ',49', style: 'fill:var(--accent)' }));
    }

    // l pointer below its cell, pointing up
    if (s.l != null) {
      const px = cellC(s.l);
      kids.push(svg('polygon', { points: px + ',' + (BOT + 2) + ' ' + (px - 5) + ',' + (BOT + 13) + ' ' + (px + 5) + ',' + (BOT + 13), style: 'fill:var(--muted)' }));
      kids.push(svg('line', { x1: px, y1: BOT + 13, x2: px, y2: BOT + 24, style: 'stroke:var(--muted);stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: BOT + 36, 'text-anchor': 'middle', style: PTR + ';fill:var(--muted)' }, 'l'));
    }

    // need vs window chips for A, B, C
    const win = winOf(s);
    NEED.forEach(([ch, nd], j) => {
      const win_c = win[j];
      const col = win_c < nd ? 'var(--muted)' : win_c > nd ? 'var(--warn)' : 'var(--ok)';
      const cx = X0 + j * 110;
      kids.push(svg('rect', { x: cx, y: 150, width: 96, height: 26, rx: 6,
        style: 'fill:var(--panel);stroke:' + col + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: cx + 12, y: 167, style: CHIP + ';fill:var(--ink)' }, ch));
      kids.push(svg('text', { x: cx + 30, y: 167, style: CHIP + ';fill:' + col }, 'win ' + win_c));
      kids.push(svg('text', { x: cx + 66, y: 167, style: 'font:11px ui-monospace,monospace;fill:var(--muted)' }, '/ ' + nd));
    });

    // have / need tally
    const covered = s.have === REQ;
    kids.push(svg('text', { x: X0, y: 200, style: TALLY + ';fill:var(--muted)' }, 'have '));
    kids.push(svg('text', { x: X0 + 42, y: 200, style: TALLY + ';fill:' + (covered ? 'var(--ok)' : 'var(--ink)') }, s.have + ' / ' + REQ));
    if (covered) {
      kids.push(svg('text', { x: X0 + 100, y: 200, style: TALLY + ';fill:var(--ok)' }, 'covered'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
