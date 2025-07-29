'use strict';

// Longest substring without repeating characters, sliding window with a last-seen table.
// s = abcabcbb. The window shades from left to i, and the last[c] chips show where each
// letter currently sits. On a repeat the stale cell flashes --bad and left jumps just past
// it, never backward. That jump, and the cleared chips, are the lesson.
registerAnim('p13-window', () => {
  const S = 'abcabcbb';
  const N = S.length;                          // 8
  const CW = 46, GAP = 5, X0 = 34;
  const cellX = (i) => X0 + i * (CW + GAP);     // left edge of cell i
  const cellC = (i) => cellX(i) + CW / 2;       // center x of cell i
  const CY = 66, CH = 46;                       // cell top, cell height
  const BOT = CY + CH;                          // cell bottom = 112

  const LBL = 'font:10px ui-monospace,monospace;letter-spacing:.05em';
  const LET = 'font:600 19px ui-monospace,monospace;fill:var(--ink)';
  const PTR = 'font:700 12px ui-monospace,monospace';
  const CHIP = 'font:600 13px ui-monospace,monospace';
  const BADGE = 'font:600 13px ui-monospace,monospace';

  const LETTERS = ['a', 'b', 'c'];

  // curated snapshots of the real run, one per executed line of the synced snippet.
  // i = right index, left = window start, last = {a,b,c} stored index or null (NONE),
  // longest = best length so far, cur = current char cell, flash = stale cell (repeat),
  // clearing = cells being vacated this step, storeCh = chip written this step, best = new record.
  const states = [
    { line: 6, i: null, left: null, last: { a: null, b: null, c: null }, longest: 0,
      caption: 'last[c] holds where character c sits while it is in the window, and NONE once it leaves.' },
    { line: 7, i: null, left: 0, last: { a: null, b: null, c: null }, longest: 0,
      caption: 'longest starts at 0 and left at 0. the window is the range from left to i.' },

    { line: 9, i: 0, left: 0, cur: 0, last: { a: null, b: null, c: null }, longest: 0,
      caption: 'i = 0, character a. cast to unsigned char so a byte over 127 never indexes out of range.' },
    { line: 10, i: 0, left: 0, cur: 0, last: { a: null, b: null, c: null }, longest: 0,
      caption: 'last[a] is NONE, so a is not in the window. no shrink needed.' },
    { line: 14, i: 0, left: 0, cur: 0, last: { a: null, b: null, c: null }, longest: 1, best: true,
      caption: 'window length 0 - 0 + 1 = 1, greater than 0, so longest becomes 1.' },
    { line: 15, i: 0, left: 0, cur: 0, last: { a: 0, b: null, c: null }, longest: 1, storeCh: 'a',
      caption: 'store last[a] = 0.' },

    { line: 14, i: 1, left: 0, cur: 1, last: { a: 0, b: null, c: null }, longest: 2, best: true,
      caption: 'i = 1, character b, not seen. window ab has length 2, greater than 1, longest becomes 2.' },
    { line: 15, i: 1, left: 0, cur: 1, last: { a: 0, b: 1, c: null }, longest: 2, storeCh: 'b',
      caption: 'store last[b] = 1.' },

    { line: 14, i: 2, left: 0, cur: 2, last: { a: 0, b: 1, c: null }, longest: 3, best: true,
      caption: 'i = 2, character c, not seen. window abc has length 3, greater than 2, longest becomes 3.' },
    { line: 15, i: 2, left: 0, cur: 2, last: { a: 0, b: 1, c: 2 }, longest: 3, storeCh: 'c',
      caption: 'store last[c] = 2. abc is the best window so far.' },

    { line: 9, i: 3, left: 0, cur: 3, last: { a: 0, b: 1, c: 2 }, longest: 3,
      caption: 'i = 3, character a again.' },
    { line: 10, i: 3, left: 0, cur: 3, flash: 0, last: { a: 0, b: 1, c: 2 }, longest: 3,
      caption: 'last[a] = 0 is not NONE, so a already sits in the window. a repeat.' },
    { line: 11, i: 3, left: 0, cur: 3, flash: 0, last: { a: 0, b: 1, c: 2 }, longest: 3,
      caption: 'prev = 0, the stale copy of a is at index 0.' },
    { line: 12, i: 3, left: 1, cur: 3, clearing: [0], last: { a: null, b: 1, c: 2 }, longest: 3,
      caption: 'walk left forward past index 0, clearing a. left jumps to 1 and never moves backward.' },
    { line: 14, i: 3, left: 1, cur: 3, last: { a: null, b: 1, c: 2 }, longest: 3,
      caption: 'window bca has length 3 - 1 + 1 = 3, not greater than 3, so longest stays 3.' },
    { line: 15, i: 3, left: 1, cur: 3, last: { a: 3, b: 1, c: 2 }, longest: 3, storeCh: 'a',
      caption: 'store last[a] = 3, its fresh position.' },

    { line: 14, i: 5, left: 3, cur: 5, last: { a: 3, b: 4, c: 5 }, longest: 3,
      caption: 'b at 4 and c at 5 repeat the same way, each clears one stale copy and left creeps to 3. window abc, length 3, longest still 3.' },

    { line: 12, i: 6, left: 5, cur: 6, flash: 4, clearing: [3, 4], last: { a: null, b: null, c: 5 }, longest: 3,
      caption: 'i = 6, character b, its stale copy at 4 is in the window. the loop clears a then b, so left jumps from 3 to 5.' },
    { line: 14, i: 6, left: 5, cur: 6, last: { a: null, b: null, c: 5 }, longest: 3,
      caption: 'window cb has length 6 - 5 + 1 = 2, not greater than 3, longest stays 3.' },
    { line: 15, i: 6, left: 5, cur: 6, last: { a: null, b: 6, c: 5 }, longest: 3, storeCh: 'b',
      caption: 'store last[b] = 6.' },

    { line: 12, i: 7, left: 7, cur: 7, flash: 6, clearing: [5, 6], last: { a: null, b: null, c: null }, longest: 3,
      caption: 'i = 7, character b, stale at 6. clear c then b, left jumps from 5 to 7. the window is just b.' },
    { line: 15, i: 7, left: 7, cur: 7, last: { a: null, b: 7, c: null }, longest: 3, storeCh: 'b',
      caption: 'store last[b] = 7.' },

    { line: 17, i: 7, left: 7, cur: 7, last: { a: null, b: 7, c: null }, longest: 3, done: true,
      caption: 'the loop ends. return longest = 3, the length of abc.' },
  ];

  function render(s) {
    const W = 520, H = 250;
    const kids = [];

    // title + color key
    kids.push(svg('text', { x: X0, y: 18, style: LBL + ';fill:var(--muted)' }, 's = abcabcbb'));
    kids.push(svg('rect', { x: 196, y: 9, width: 11, height: 11, rx: 2,
      style: 'fill:color-mix(in srgb, var(--accent) 15%, var(--panel));stroke:var(--accent);stroke-width:1' }));
    kids.push(svg('text', { x: 212, y: 18, style: LBL + ';fill:var(--muted)' }, 'window'));
    kids.push(svg('rect', { x: 292, y: 9, width: 11, height: 11, rx: 2,
      style: 'fill:none;stroke:var(--bad);stroke-width:1.5' }));
    kids.push(svg('text', { x: 308, y: 18, style: LBL + ';fill:var(--muted)' }, 'repeat / cleared'));

    // character cells, window shaded from left to i
    for (let idx = 0; idx < N; ++idx) {
      const inWin = s.i != null && s.left != null && idx >= s.left && idx <= s.i;
      let fill = inWin ? 'color-mix(in srgb, var(--accent) 15%, var(--panel))' : 'var(--panel)';
      let stroke = 'var(--line)', sw = 1;
      const isClear = s.clearing && s.clearing.indexOf(idx) !== -1;
      if (s.flash === idx) { stroke = 'var(--bad)'; sw = 2.5; fill = 'color-mix(in srgb, var(--bad) 16%, var(--panel))'; }
      else if (isClear) { stroke = 'var(--bad)'; sw = 2; fill = 'color-mix(in srgb, var(--bad) 8%, var(--panel))'; }
      else if (s.cur === idx) { stroke = 'var(--accent)'; sw = 2.5; }
      kids.push(svg('rect', { x: cellX(idx), y: CY, width: CW, height: CH, rx: 7,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cellC(idx), y: CY + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: LET }, S[idx]));
    }

    // i pointer above its cell, pointing down
    if (s.i != null) {
      const px = cellC(s.i);
      kids.push(svg('text', { x: px, y: 42, 'text-anchor': 'middle', style: PTR + ';fill:var(--accent)' }, 'i'));
      kids.push(svg('line', { x1: px, y1: 46, x2: px, y2: CY - 3, style: 'stroke:var(--accent);stroke-width:1.5' }));
      kids.push(svg('polygon', { points: px + ',' + CY + ' ' + (px - 5) + ',' + (CY - 6) + ' ' + (px + 5) + ',' + (CY - 6), style: 'fill:var(--accent)' }));
    }

    // left pointer below its cell, pointing up
    if (s.left != null) {
      const px = cellC(s.left);
      kids.push(svg('polygon', { points: px + ',' + (BOT + 2) + ' ' + (px - 5) + ',' + (BOT + 9) + ' ' + (px + 5) + ',' + (BOT + 9), style: 'fill:var(--muted)' }));
      kids.push(svg('line', { x1: px, y1: BOT + 9, x2: px, y2: BOT + 20, style: 'stroke:var(--muted);stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: BOT + 32, 'text-anchor': 'middle', style: PTR + ';fill:var(--muted)' }, 'left'));
    }

    // last-seen table chips for a, b, c
    kids.push(svg('text', { x: X0, y: 176, style: LBL + ';fill:var(--muted)' }, 'last'));
    LETTERS.forEach((ch, j) => {
      const v = s.last[ch];
      const has = v != null;
      const stored = s.storeCh === ch;
      const col = stored ? 'var(--ok)' : has ? 'var(--accent)' : 'var(--muted)';
      const cx = X0 + 40 + j * 96;
      kids.push(svg('rect', { x: cx, y: 160, width: 84, height: 28, rx: 6,
        style: 'fill:var(--panel);stroke:' + col + ';stroke-width:' + (stored ? 2.25 : 1.25) }));
      kids.push(svg('text', { x: cx + 13, y: 179, style: CHIP + ';fill:var(--ink)' }, ch));
      kids.push(svg('text', { x: cx + 34, y: 179, style: CHIP + ';fill:' + col }, has ? String(v) : '-'));
    });

    // longest badge, pulses on a new record
    const bw = 122;
    const bcol = s.best ? 'var(--ok)' : 'var(--line)';
    kids.push(svg('rect', { x: X0, y: 204, width: bw, height: 30, rx: 7,
      style: 'fill:color-mix(in srgb, var(--ok) 9%, var(--panel));stroke:' + bcol + ';stroke-width:' + (s.best ? 2.5 : 1.25) }));
    kids.push(svg('text', { x: X0 + 13, y: 224, style: BADGE + ';fill:var(--muted)' }, 'longest'));
    kids.push(svg('text', { x: X0 + 84, y: 224, style: BADGE + ';fill:var(--ok)' }, String(s.longest)));

    // current window length, or the final answer
    if (s.done) {
      kids.push(svg('text', { x: X0 + bw + 20, y: 224, style: BADGE + ';fill:var(--ok)' }, 'answer = 3'));
    } else if (s.i != null && s.left != null) {
      kids.push(svg('text', { x: X0 + bw + 20, y: 224, style: BADGE + ';fill:var(--ink)' }, 'window ' + (s.i - s.left + 1)));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
