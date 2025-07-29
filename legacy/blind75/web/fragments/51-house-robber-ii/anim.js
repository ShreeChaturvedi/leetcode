'use strict';

// House Robber II on [1, 2, 3, 1]. The circle forbids robbing both ends, so it splits into
// two straight rows: drop the last house, or drop the first. The linear robber runs on each
// (two rolling sums prev/cur), the totals are compared, and the larger wins in --ok.
registerAnim('p51-circle', (ctx) => {
  const NUMS = [1, 2, 3, 1];
  const N = NUMS.length;

  // ----- states, built by running the real two-pass algorithm -----
  function houseCaption(i, prevB, val, take, curB, cur, better) {
    const base = 'house ' + i + ': take = prev ' + prevB + ' + ' + val + ' = ' + take;
    return better
      ? base + ', better than the skip value ' + curB + '. cur = ' + cur + '.'
      : base + ', a tie with ' + curB + ', no gain. cur = ' + cur + '.';
  }

  function buildStates() {
    const states = [];
    const push = (o) => states.push(o);

    push({ view: 'ring', line: 14, emph: false,
      caption: 'four houses on a circle. each holds what I would steal there: 1, 2, 3, 1.' });
    push({ view: 'ring', line: 14, emph: true,
      caption: 'the circle adds one rule over a straight street: house 0 and house 3 are neighbors, so I can never rob both ends.' });
    push({ view: 'ring', line: 16, emph: true, guard: true,
      caption: 'n is 4, not 1, so skip the lone-house shortcut. a single house has no neighbor, its answer is just nums[0].' });

    // one linear pass over original indices lo..hi, dropping `dropped`
    function pass(tag, enterLine, lo, hi, dropped, robbed, resultA) {
      push({ view: 'row', line: enterLine, tag, lo, hi, dropped, prev: 0, cur: 0, resultA,
        caption: tag === 'A'
          ? 'pass 1: drop the last house. houses 0..2 are now the plain row [1, 2, 3], no wraparound.'
          : 'pass 2: drop the first house instead. houses 1..3 are the row [2, 3, 1].' });
      push({ view: 'row', line: 3, tag, lo, hi, dropped, prev: 0, cur: 0, resultA,
        formula: 'prev = 0,  cur = 0',
        caption: 'seed prev = 0, the best total ending two houses back. cur starts at 0 on the next line.' });
      let prev = 0, cur = 0;
      for (let i = lo; i <= hi; ++i) {
        const take = prev + NUMS[i];
        const prevB = prev, curB = cur;
        prev = cur;
        cur = Math.max(cur, take);
        push({ view: 'row', line: 8, tag, lo, hi, dropped, house: i, prev, cur, resultA,
          formula: 'take = ' + prevB + ' + ' + NUMS[i] + ' = ' + take + '   →   cur = max(' + curB + ', ' + take + ') = ' + cur,
          caption: houseCaption(i, prevB, NUMS[i], take, curB, cur, take > curB) });
      }
      push({ view: 'row', line: 10, tag, lo, hi, dropped, prev, cur, result: cur, robbed, resultA,
        caption: tag === 'A'
          ? 'pass 1 returns 4: the best haul without the last house is rob house 0 and house 2.'
          : 'pass 2 returns 3: the best haul without the first house is just rob house 2.' });
      return cur;
    }

    const a = pass('A', 17, 0, N - 2, N - 1, [0, 2], null);
    const b = pass('B', 18, 1, N - 1, 0, [2], a);
    push({ view: 'row', line: 19, tag: 'F', lo: 0, hi: N - 1, dropped: -1, robbed: [0, 2],
      resultA: a, resultB: b,
      caption: 'the circle answer is the better pass: max(' + a + ', ' + b + ') = ' + Math.max(a, b) + '. drop the last house, rob house 0 and house 2.' });
    return states;
  }

  // ----- rendering -----
  const W = 640, H = 300;
  const F_LAB = 'font:11px ui-monospace,monospace';
  const F_VAL = 'font:600 20px ui-monospace,monospace';
  const F_IDX = 'font:600 11px ui-monospace,monospace';
  const F_HEAD = 'font:600 12px ui-monospace,monospace';
  const F_CHIP = 'font:600 15px ui-monospace,monospace';
  const F_FORM = 'font:13px ui-monospace,monospace';

  const RCX = 320, RCY = 158, R = 92, RB_W = 72, RB_H = 48;
  const ringPos = (i) => {
    const th = (-90 + i * (360 / N)) * Math.PI / 180;
    return [RCX + R * Math.cos(th), RCY + R * Math.sin(th)];
  };

  function box(cx, cy, w, hgt, val, o) {
    return [
      svg('rect', { x: cx - w / 2, y: cy - hgt / 2, width: w, height: hgt, rx: 9,
        style: 'fill:' + o.fill + ';stroke:' + o.stroke + ';stroke-width:' + o.sw + (o.dash || '') }),
      svg('text', { x: cx, y: cy + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: F_VAL + ';fill:' + o.tcol }, val),
    ];
  }

  function renderRing(s) {
    const kids = [];
    const pos = NUMS.map((_, i) => ringPos(i));
    // adjacency edges behind the boxes. the wrap edge (last -> 0) is the circle's extra rule.
    for (let i = 0; i < N; ++i) {
      const j = (i + 1) % N;
      const wrap = i === N - 1;
      const col = wrap ? 'var(--bad)' : 'var(--line)';
      const wdt = wrap ? (s.emph ? 3.5 : 2.5) : 2;
      const dash = wrap ? ';stroke-dasharray:6 4' : '';
      kids.push(svg('line', { x1: pos[i][0], y1: pos[i][1], x2: pos[j][0], y2: pos[j][1],
        style: 'stroke:' + col + ';stroke-width:' + wdt + dash }));
    }
    const mid = [(pos[N - 1][0] + pos[0][0]) / 2, (pos[N - 1][1] + pos[0][1]) / 2];
    kids.push(svg('text', { x: mid[0] - 34, y: mid[1] - 6, 'text-anchor': 'middle',
      style: F_LAB + ';fill:var(--bad)' }, 'wrap: not both'));
    kids.push(svg('text', { x: RCX, y: RCY - 5, 'text-anchor': 'middle', style: F_LAB + ';fill:var(--muted)' }, 'no two'));
    kids.push(svg('text', { x: RCX, y: RCY + 10, 'text-anchor': 'middle', style: F_LAB + ';fill:var(--muted)' }, 'adjacent'));
    // houses with index labels pushed outward from the ring center
    NUMS.forEach((v, i) => {
      kids.push(...box(pos[i][0], pos[i][1], RB_W, RB_H, v,
        { fill: 'var(--panel)', stroke: 'var(--line)', sw: 1.4, tcol: 'var(--ink)' }));
      const th = (-90 + i * (360 / N)) * Math.PI / 180;
      kids.push(svg('text', { x: pos[i][0] + Math.cos(th) * 42, y: pos[i][1] + Math.sin(th) * 42 + 4,
        'text-anchor': 'middle', style: F_IDX + ';fill:var(--muted)' }, 'h' + i));
    });
    if (s.guard) {
      kids.push(svg('text', { x: 560, y: 154, 'text-anchor': 'middle', style: 'font:600 14px ui-monospace,monospace;fill:var(--muted)' }, 'n = 4 ≠ 1'));
    }
    return kids;
  }

  function resultBadge(x, y, label, val, win) {
    const col = win ? 'var(--ok)' : 'var(--muted)';
    const fill = win ? 'color-mix(in srgb, var(--ok) 14%, transparent)' : 'var(--panel)';
    return [
      svg('rect', { x, y, width: 132, height: 26, rx: 6, style: 'fill:' + fill + ';stroke:' + col + ';stroke-width:' + (win ? 2 : 1.2) }),
      svg('text', { x: x + 10, y: y + 17, style: F_LAB + ';fill:' + col }, label + ' ='),
      svg('text', { x: x + 118, y: y + 18, 'text-anchor': 'end', style: F_CHIP + ';fill:' + col }, val),
    ];
  }

  function rollChip(cx, y, w, hgt, label, val, isCur) {
    const col = isCur ? 'var(--accent)' : 'var(--muted)';
    const fill = isCur ? 'color-mix(in srgb, var(--accent) 12%, transparent)' : 'var(--panel)';
    return [
      svg('text', { x: cx, y: y - 6, 'text-anchor': 'middle', style: F_LAB + ';fill:' + col }, label),
      svg('rect', { x: cx - w / 2, y, width: w, height: hgt, rx: 8, style: 'fill:' + fill + ';stroke:' + col + ';stroke-width:' + (isCur ? 2.2 : 1.4) }),
      svg('text', { x: cx, y: y + hgt / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:600 19px ui-monospace,monospace;fill:' + col }, val),
    ];
  }

  function renderRow(s) {
    const kids = [];
    const boxW = 74, boxH = 54, gap = 24, y = 92;
    const startX = (W - (N * boxW + (N - 1) * gap)) / 2;
    const cx = (i) => startX + i * (boxW + gap) + boxW / 2;

    const head = s.tag === 'A' ? 'pass 1 · drop the last house'
      : s.tag === 'B' ? 'pass 2 · drop the first house'
        : 'compare the two passes';
    kids.push(svg('text', { x: 18, y: 26, style: F_HEAD + ';fill:var(--ink)' }, head));

    // pass-1 result reminder (pass 2 and final), then pass-2 badge on final
    if (s.resultA != null) {
      kids.push(...resultBadge(W - 152, 12, 'drop last', s.resultA, s.tag === 'F' && s.resultA >= s.resultB));
    }
    if (s.tag === 'F') {
      kids.push(...resultBadge(W - 152, 44, 'drop first', s.resultB, s.resultB > s.resultA));
    }

    // house row (all four kept in frame, the dropped end struck out)
    NUMS.forEach((v, i) => {
      const dropped = i === s.dropped;
      const current = s.house === i;
      const robbed = s.robbed && s.robbed.includes(i);
      let fill = 'var(--panel)', stroke = 'var(--line)', tcol = 'var(--ink)', sw = 1.4, dash = '';
      if (dropped) { tcol = 'var(--muted)'; dash = ';stroke-dasharray:4 3'; }
      else if (robbed) { fill = 'color-mix(in srgb, var(--ok) 16%, transparent)'; stroke = 'var(--ok)'; tcol = 'var(--ok)'; sw = 2.4; }
      else if (current) { fill = 'color-mix(in srgb, var(--accent) 14%, transparent)'; stroke = 'var(--accent)'; tcol = 'var(--accent)'; sw = 2.4; }
      kids.push(...box(cx(i), y + boxH / 2, boxW, boxH, v, { fill, stroke, sw, tcol, dash }));
      const idxCol = current ? 'var(--accent)' : robbed ? 'var(--ok)' : 'var(--muted)';
      kids.push(svg('text', { x: cx(i), y: y + boxH + 16, 'text-anchor': 'middle', style: F_IDX + ';fill:' + idxCol }, 'h' + i));
      if (dropped) {
        kids.push(svg('line', { x1: cx(i) - boxW / 2 + 8, y1: y + boxH / 2, x2: cx(i) + boxW / 2 - 8, y2: y + boxH / 2,
          style: 'stroke:var(--bad);stroke-width:2' }));
        kids.push(svg('text', { x: cx(i), y: y - 8, 'text-anchor': 'middle', style: F_LAB + ';fill:var(--bad)' }, 'drop'));
      }
    });

    if (s.tag !== 'F') {
      kids.push(...rollChip(W / 2 - 72, 180, 92, 42, 'prev', s.prev, false));
      kids.push(...rollChip(W / 2 + 72, 180, 92, 42, 'cur', s.cur, true));
    }

    if (s.tag === 'F') {
      kids.push(svg('text', { x: W / 2, y: 200, 'text-anchor': 'middle', style: 'font:600 17px ui-monospace,monospace;fill:var(--ok)' },
        'max(' + s.resultA + ', ' + s.resultB + ') = ' + Math.max(s.resultA, s.resultB)));
      kids.push(svg('text', { x: W / 2, y: 232, 'text-anchor': 'middle', style: F_LAB + ';fill:var(--muted)' }, 'rob house 0 and house 2'));
    } else if (s.line === 10) {
      kids.push(svg('text', { x: W / 2, y: 258, 'text-anchor': 'middle', style: F_FORM + ';fill:var(--ok)' }, 'return cur = ' + s.result));
    } else if (s.formula) {
      kids.push(svg('text', { x: W / 2, y: 258, 'text-anchor': 'middle', style: F_FORM + ';fill:var(--muted)' }, s.formula));
    }

    return kids;
  }

  function render(s) {
    const kids = s.view === 'ring' ? renderRing(s) : renderRow(s);
    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
