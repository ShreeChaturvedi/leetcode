'use strict';

// Longest repeating character replacement: s = AABABBA, k = 1. One window [l, r] that grows
// rightward and, when invalid, slides left by ONE so it never shrinks. maxFreq is the running
// high count of any letter and is never lowered. The lesson: once maxFreq goes stale (higher
// than the real max in the window) it can only hold the window at a size already earned, it can
// never inflate the answer. The validity number windowLen - maxFreq vs k is shown every step.
registerAnim('p14-replace', () => {
  const S = 'AABABBA';
  const K = 1;
  const N = S.length;                       // 7

  // run the real algorithm, curated captions, real numbers.
  function buildStates() {
    const count = { A: 0, B: 0 };
    let left = 0, maxFreq = 0, result = 0;
    const states = [];
    const snap = (o) => states.push(Object.assign(
      { l: left, r: o.r, cA: count.A, cB: count.B, maxFreq, result }, o));

    states.push({ l: 0, r: null, cA: 0, cB: 0, maxFreq: 0, result: 0, line: 5, phase: 'init',
      caption: 'left, maxFreq and result all start at 0. the window is empty.' });

    for (let right = 0; right < N; ++right) {
      const ch = S[right];
      count[ch] += 1;
      const rose = count[ch] > maxFreq;
      maxFreq = Math.max(maxFreq, count[ch]);

      let exCap;
      if (right === 4) {
        exCap = 'r=4 adds B. count[B]=2, but maxFreq stays 3, the record set by AABA. it is never lowered.';
      } else {
        exCap = 'r=' + right + ' adds ' + ch + '. count[' + ch + ']=' + count[ch] +
          (rose ? ', a new high, so maxFreq=' + maxFreq + '.'
                : ', not above maxFreq, so maxFreq stays ' + maxFreq + '.');
      }
      snap({ r: right, line: 8, phase: 'expand', mark: { i: right, t: 'bump' }, caption: exCap });

      const winLen = right - left + 1;
      const diff = winLen - maxFreq;
      let slid = false;
      if (diff > K) {
        snap({ r: right, line: 9, phase: 'check',
          caption: 'windowLen ' + winLen + ' - maxFreq ' + maxFreq + ' = ' + diff +
            ' to replace, over k=1. invalid.' });
        const dropped = S[left];
        count[dropped] -= 1;
        left += 1;
        slid = true;
        const stale = maxFreq > Math.max(count.A, count.B);
        snap({ r: right, line: 10, phase: 'slide', mark: { i: left - 1, t: 'leave' },
          caption: 'slide left by one, drop the ' + dropped + ' at ' + (left - 1) +
            '. the window holds size ' + (right - left + 1) + ' and never shrinks.' +
            (stale ? ' maxFreq stays ' + maxFreq + ', now stale.' : '') });
      }

      result = Math.max(result, right - left + 1);
      const winNow = right - left + 1, diffNow = winNow - maxFreq;
      let recCap;
      if (slid) {
        if (right === 4) {
          recCap = 'the stale maxFreq is harmless: it holds the window at 4, a size the string already ' +
            'earned, but it can never claim a size no real window supports. result stays 4.';
        } else if (right === 5) {
          recCap = 'again the window holds at 4 and result stays 4. maxFreq is never lowered, so no work is redone.';
        } else {
          recCap = 'result stays 4. to grow past 4 some letter would have to reach count 4, and none does.';
        }
      } else if (right === 2) {
        recCap = 'windowLen ' + winNow + ' - maxFreq ' + maxFreq + ' = ' + diffNow +
          ', exactly k, still valid. the window grows to ' + winNow + ' with no new max. result = ' + result + '.';
      } else {
        recCap = 'windowLen ' + winNow + ' - maxFreq ' + maxFreq + ' = ' + diffNow +
          ' within k=1, valid. result = ' + result + '.';
      }
      snap({ r: right, line: 13, phase: 'record', caption: recCap });
    }

    states.push({ l: left, r: N - 1, cA: count.A, cB: count.B, maxFreq, result, line: 15, phase: 'return',
      caption: 'return result = ' + result + '. one B in AABA becomes A, giving AAAA.' });
    return states;
  }

  const X0 = 26, CW = 46, GAP = 6, STEP = CW + GAP;   // cell geometry
  const cellX = (i) => X0 + i * STEP;
  const cellC = (i) => cellX(i) + CW / 2;
  const CY = 58, CH = 48, BOT = CY + CH;              // cell top / height / bottom = 106
  const BASE = 256, SCALE = 22, BW = 40;              // count-bar baseline / units / width

  const LBL = 'font:11px ui-monospace,monospace';
  const LET = 'font:600 20px ui-monospace,monospace;fill:var(--ink)';
  const PTR = 'font:700 13px ui-monospace,monospace';
  const ROW = 'font:600 13px ui-monospace,monospace';
  const VAL = 'font:700 14px ui-monospace,monospace';

  function render(s) {
    const W = 560, H = 292;
    const kids = [];

    // header: input, k, and running best
    kids.push(svg('text', { x: X0, y: 20, style: LBL + ';fill:var(--muted)' }, 's = AABABBA'));
    kids.push(svg('text', { x: W - 14, y: 20, 'text-anchor': 'end', style: ROW + ';fill:var(--muted)' }, 'k = 1'));
    kids.push(svg('text', { x: W - 14, y: 42, 'text-anchor': 'end', style: VAL + ';fill:var(--ok)' }, 'best = ' + s.result));

    // character cells, window tinted, flagged cell outlined
    for (let i = 0; i < N; ++i) {
      const inWin = s.r != null && i >= s.l && i <= s.r;
      const fill = inWin ? 'color-mix(in srgb, var(--accent) 15%, var(--panel))' : 'var(--panel)';
      let stroke = 'var(--line)', sw = 1;
      if (s.mark && s.mark.i === i) {
        if (s.mark.t === 'bump') { stroke = 'var(--ok)'; sw = 2.5; }
        else if (s.mark.t === 'leave') { stroke = 'var(--bad)'; sw = 2.5; }
      }
      kids.push(svg('rect', { x: cellX(i), y: CY, width: CW, height: CH, rx: 7,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cellC(i), y: CY + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: LET }, S[i]));
    }

    // r pointer above its cell, pointing down
    if (s.r != null) {
      const px = cellC(s.r);
      kids.push(svg('text', { x: px, y: 38, 'text-anchor': 'middle', style: PTR + ';fill:var(--accent)' }, 'r'));
      kids.push(svg('line', { x1: px, y1: 42, x2: px, y2: CY - 2, style: 'stroke:var(--accent);stroke-width:1.5' }));
      kids.push(svg('polygon', { points: px + ',' + (CY - 2) + ' ' + (px - 5) + ',' + (CY - 10) + ' ' + (px + 5) + ',' + (CY - 10), style: 'fill:var(--accent)' }));
    }

    // l pointer below its cell, pointing up
    if (s.l != null) {
      const px = cellC(s.l);
      kids.push(svg('polygon', { points: px + ',' + (BOT + 2) + ' ' + (px - 5) + ',' + (BOT + 11) + ' ' + (px + 5) + ',' + (BOT + 11), style: 'fill:var(--muted)' }));
      kids.push(svg('line', { x1: px, y1: BOT + 11, x2: px, y2: BOT + 20, style: 'stroke:var(--muted);stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: BOT + 34, 'text-anchor': 'middle', style: PTR + ';fill:var(--muted)' }, 'l'));
    }

    // count bars for the letters in the window, with the maxFreq record line over them
    kids.push(svg('text', { x: X0, y: 172, style: LBL + ';fill:var(--muted)' }, 'window counts'));
    kids.push(svg('line', { x1: X0, y1: BASE, x2: X0 + 150, y2: BASE, style: 'stroke:var(--line);stroke-width:1' }));
    const actualMax = Math.max(s.cA, s.cB);
    [['A', s.cA], ['B', s.cB]].forEach(([ch, cnt], j) => {
      const bx = X0 + 18 + j * 72;
      const bh = cnt * SCALE;
      const isMax = cnt > 0 && cnt === actualMax;
      kids.push(svg('rect', { x: bx, y: BASE - bh, width: BW, height: bh, rx: 3,
        style: 'fill:color-mix(in srgb, var(--accent) 18%, var(--panel));stroke:' + (isMax ? 'var(--ok)' : 'var(--line)') + ';stroke-width:' + (isMax ? 2 : 1) }));
      kids.push(svg('text', { x: bx + BW / 2, y: BASE - bh - 6, 'text-anchor': 'middle', style: LBL + ';fill:var(--muted)' }, String(cnt)));
      kids.push(svg('text', { x: bx + BW / 2, y: BASE + 16, 'text-anchor': 'middle', style: ROW + ';fill:var(--ink)' }, ch));
    });
    if (s.maxFreq > 0) {
      const my = BASE - s.maxFreq * SCALE;
      const stale = s.maxFreq > actualMax;
      const col = stale ? 'var(--warn)' : 'var(--ok)';
      kids.push(svg('line', { x1: X0, y1: my, x2: X0 + 150, y2: my, style: 'stroke:' + col + ';stroke-width:2;stroke-dasharray:5 3' }));
      kids.push(svg('text', { x: X0 + 156, y: my + 4, style: LBL + ';fill:' + col }, 'maxFreq ' + s.maxFreq + (stale ? ' (stale)' : '')));
    }

    // validity panel: windowLen - maxFreq vs k, and the verdict
    const px0 = 300, pw = 246;
    kids.push(svg('rect', { x: px0, y: 150, width: pw, height: 110, rx: 8, style: 'fill:var(--panel);stroke:var(--line);stroke-width:1' }));
    if (s.r == null) {
      kids.push(svg('text', { x: px0 + pw / 2, y: 210, 'text-anchor': 'middle', style: ROW + ';fill:var(--muted)' }, 'window opens at r=0'));
    } else {
      const winLen = s.r - s.l + 1;
      const diff = winLen - s.maxFreq;
      const stale = s.maxFreq > Math.max(s.cA, s.cB);
      const invalid = diff > K;
      const lx = px0 + 16, vx = px0 + pw - 16;
      const rowY = [178, 202, 226];
      const rows = [
        ['windowLen', String(winLen), 'var(--ink)'],
        ['− maxFreq', s.maxFreq + (stale ? '  stale' : ''), stale ? 'var(--warn)' : 'var(--ink)'],
        ['= to replace', String(diff), invalid ? 'var(--bad)' : 'var(--ok)'],
      ];
      rows.forEach(([lab, val, col], j) => {
        kids.push(svg('text', { x: lx, y: rowY[j], style: ROW + ';fill:var(--muted)' }, lab));
        kids.push(svg('text', { x: vx, y: rowY[j], 'text-anchor': 'end', style: VAL + ';fill:' + col }, val));
      });
      kids.push(svg('text', { x: px0 + pw / 2, y: 250, 'text-anchor': 'middle', style: VAL + ';fill:' + (invalid ? 'var(--bad)' : 'var(--ok)') },
        invalid ? diff + ' > k=1  invalid, slide left' : diff + ' ≤ k=1  valid'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
