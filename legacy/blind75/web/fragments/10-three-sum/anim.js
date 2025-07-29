'use strict';

// 3Sum on the sorted array [-4,-1,-1,0,1,2]. The anchor i is fixed, then l and r
// converge inward on the sum. Found triplets lock green. The three dedup guards
// (anchor, l, r) flash the cells they compare. That pointer movement is the lesson.
registerAnim('p10-3sum', () => {
  const NUMS = [-4, -1, -1, 0, 1, 2];   // input after std::ranges::sort
  const CELL = 46, GAP = 10, X0 = 18, TOP = 46, CH = 46;
  const BOT = TOP + CH;                  // cell bottom = 92
  const cellL = (i) => X0 + i * (CELL + GAP);
  const cellC = (i) => cellL(i) + CELL / 2;

  const LBL = 'font:10px ui-monospace,monospace;letter-spacing:.08em;fill:var(--muted)';
  const IDX = 'font:10px ui-monospace,monospace;fill:var(--muted)';
  const VAL = 'font:600 17px ui-monospace,monospace';
  const PTR = 'font:700 12px ui-monospace,monospace';
  const SUM = 'font:13px ui-monospace,monospace';
  const VRD = 'font:12px ui-monospace,monospace';
  const TRP = 'font:12px ui-monospace,monospace';

  // curated snapshots of the real run, one per line executed (see line: fields)
  function buildStates() {
    const F0 = [];
    const F1 = [[-1, -1, 2]];
    const F2 = [[-1, -1, 2], [-1, 0, 1]];
    return [
      { line: 3, phase: 'sort', i: -1, l: -1, r: -1, found: F0,
        caption: 'sort ascending to [-4, -1, -1, 0, 1, 2]. duplicates now sit adjacent and the array only climbs left to right.' },
      { line: 5, phase: 'anchor', i: 0, l: -1, r: -1, found: F0,
        caption: 'fix the anchor nums[0] = -4, then hunt for two later values that cancel it to 0.' },
      { line: 8, phase: 'init', i: 0, l: 1, r: 5, found: F0,
        caption: 'two pointers bracket the rest, l at 1 and r at 5. they only ever move inward.' },
      { line: 10, phase: 'sum', i: 0, l: 1, r: 5, sum: -3, found: F0,
        caption: 'sum = -4 + -1 + 2 = -3.' },
      { line: 11, phase: 'lt', i: 0, l: 2, r: 5, sum: -3, found: F0,
        caption: '-3 is below 0, the triplet is too small. raise the floor with ++l.' },
      { line: 9, phase: 'exhaust', i: 0, l: 5, r: 5, found: F0,
        caption: 'the sum stays negative the whole way, so l climbs until it meets r. anchor -4 finds nothing.' },
      { line: 7, phase: 'anchor', i: 1, l: -1, r: -1, cmp: [1, 0], found: F0,
        caption: 'next anchor i=1, nums[i] = -1. guard against a repeat, nums[1] vs nums[0] is -1 vs -4, they differ, so keep it.' },
      { line: 8, phase: 'init', i: 1, l: 2, r: 5, found: F0,
        caption: 'reset the pair for this anchor, l at 2 and r at 5.' },
      { line: 10, phase: 'sum', i: 1, l: 2, r: 5, sum: 0, found: F0,
        caption: 'sum = -1 + -1 + 2 = 0.' },
      { line: 14, phase: 'hit', i: 1, l: 2, r: 5, sum: 0, found: F1,
        caption: 'exactly 0. lock the triplet [-1, -1, 2].' },
      { line: 15, phase: 'advance', i: 1, l: 3, r: 4, found: F1,
        caption: 'record made, so step both pointers inward past it, ++l and --r.' },
      { line: 16, phase: 'dedup-l', i: 1, l: 3, r: 4, cmp: [3, 2], found: F1,
        caption: 'skip-l guard, is the new nums[l] a repeat of the value just used? 0 vs -1, no, l stays.' },
      { line: 17, phase: 'dedup-r', i: 1, l: 3, r: 4, cmp: [4, 5], found: F1,
        caption: 'skip-r guard, nums[r] against the value just used is 1 vs 2, no, r stays.' },
      { line: 10, phase: 'sum', i: 1, l: 3, r: 4, sum: 0, found: F1,
        caption: 'sum = -1 + 0 + 1 = 0.' },
      { line: 14, phase: 'hit', i: 1, l: 3, r: 4, sum: 0, found: F2,
        caption: 'another 0. lock [-1, 0, 1].' },
      { line: 15, phase: 'advance', i: 1, l: 4, r: 3, found: F2,
        caption: 'step both inward again, l to 4 and r to 3.' },
      { line: 9, phase: 'exhaust', i: 1, l: 4, r: 3, found: F2,
        caption: 'l has passed r, the pointers crossed. anchor -1 is finished.' },
      { line: 7, phase: 'skip-i', i: 2, l: -1, r: -1, cmp: [2, 1], found: F2,
        caption: 'anchor i=2 is another -1, equal to nums[1]. every triplet led by -1 is already recorded, so skip it or we emit them twice.' },
      { line: 8, phase: 'init', i: 3, l: 4, r: 5, found: F2,
        caption: 'anchor i=3 = 0, guard passes, reset the pair to l at 4 and r at 5.' },
      { line: 10, phase: 'sum', i: 3, l: 4, r: 5, sum: 3, found: F2,
        caption: 'sum = 0 + 1 + 2 = 3.' },
      { line: 12, phase: 'gt', i: 3, l: 4, r: 4, sum: 3, found: F2,
        caption: '3 is above 0, too big. lower the ceiling with --r, and now l meets r, so anchor 0 is done.' },
      { line: 6, phase: 'break', i: 4, l: -1, r: -1, found: F2,
        caption: 'anchor nums[4] = 1 is greater than 0. every value left is positive, no triple can reach 0, so break out entirely.' },
      { line: 21, phase: 'return', i: -1, l: -1, r: -1, found: F2,
        caption: 'return the two unique triplets, [-1, -1, 2] and [-1, 0, 1].' },
    ];
  }

  // pure full repaint from one state
  function render(s) {
    const W = 496, H = 192, n = NUMS.length;
    const kids = [];
    const locked = s.phase === 'hit';
    const isCmp = (idx) => s.cmp && s.cmp.indexOf(idx) !== -1;

    NUMS.forEach((v, idx) => {
      const isLocked = locked && (idx === s.i || idx === s.l || idx === s.r);
      const isAnchor = idx === s.i && s.i >= 0;
      const isPair = (idx === s.l || idx === s.r) && idx >= 0;
      let stroke = 'var(--line)', w = 1, dash = null, ink = 'var(--ink)';
      if (isLocked) { stroke = 'var(--ok)'; w = 2.5; ink = 'var(--ok)'; }
      else if (isAnchor && s.phase === 'skip-i') { stroke = 'var(--bad)'; w = 2; dash = '4 3'; ink = 'var(--muted)'; }
      else if (isAnchor && s.phase === 'break') { stroke = 'var(--bad)'; w = 2; ink = 'var(--bad)'; }
      else if (isAnchor) { stroke = 'var(--accent)'; w = 2; }
      else if (isPair) { stroke = 'var(--warn)'; w = 2; }
      else if (isCmp(idx)) { stroke = 'var(--warn)'; w = 1.5; dash = '4 3'; }

      // index number above the cell
      kids.push(svg('text', { x: cellC(idx), y: 34, 'text-anchor': 'middle', style: IDX }, idx));
      kids.push(svg('rect', {
        x: cellL(idx), y: TOP, width: CELL, height: CH, rx: 7,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w + (dash ? ';stroke-dasharray:' + dash : '')
      }));
      kids.push(svg('text', {
        x: cellC(idx), y: TOP + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'middle',
        style: VAL + ';fill:' + ink
      }, v));
      if (s.phase === 'skip-i' && idx === s.i) {
        kids.push(svg('line', { x1: cellL(idx) + 6, y1: TOP + CH / 2, x2: cellL(idx) + CELL - 6, y2: TOP + CH / 2,
          style: 'stroke:var(--bad);stroke-width:2' }));
      }
    });

    // pointer arrows below the cells, pointing up
    const drawPtr = (idx, label, color, off) => {
      if (idx < 0) return;
      const px = cellC(idx) + off;
      kids.push(svg('polygon', {
        points: px + ',' + (BOT + 4) + ' ' + (px - 5) + ',' + (BOT + 12) + ' ' + (px + 5) + ',' + (BOT + 12),
        style: 'fill:' + color
      }));
      kids.push(svg('line', { x1: px, y1: BOT + 12, x2: px, y2: BOT + 22, style: 'stroke:' + color + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: BOT + 34, 'text-anchor': 'middle', style: PTR + ';fill:' + color }, label));
    };
    if (s.phase !== 'sort' && s.phase !== 'return') {
      const iCol = (s.phase === 'skip-i' || s.phase === 'break') ? 'var(--bad)' : 'var(--accent)';
      drawPtr(s.i, 'i', iCol, 0);
    }
    drawPtr(s.l, 'l', 'var(--warn)', -8);
    drawPtr(s.r, 'r', 'var(--warn)', 8);

    // running commentary line under the pointers
    const line1 = (txt, col) => kids.push(svg('text', { x: X0, y: 154, style: SUM + ';fill:' + col }, txt));
    const line2 = (txt, col) => kids.push(svg('text', { x: X0, y: 174, style: VRD + ';fill:' + col }, txt));
    if (s.phase === 'sum' || s.phase === 'hit') {
      const col = s.phase === 'hit' ? 'var(--ok)' : 'var(--ink)';
      line1(NUMS[s.i] + ' + ' + NUMS[s.l] + ' + ' + NUMS[s.r] + ' = ' + s.sum, col);
      if (s.phase === 'hit') line2('= 0, lock this triplet', 'var(--ok)');
    } else if (s.phase === 'lt') {
      line1('sum = ' + s.sum + ' < 0', 'var(--warn)');
      line2('too small, raise the floor (++l)', 'var(--warn)');
    } else if (s.phase === 'gt') {
      line1('sum = ' + s.sum + ' > 0', 'var(--warn)');
      line2('too big, lower the ceiling (--r)', 'var(--warn)');
    } else if (s.phase === 'dedup-l' || s.phase === 'dedup-r' || (s.phase === 'anchor' && s.cmp)) {
      const a = s.cmp[0], b = s.cmp[1], eq = NUMS[a] === NUMS[b];
      line1('nums[' + a + '] vs nums[' + b + '] : ' + NUMS[a] + (eq ? ' = ' : ' != ') + NUMS[b], 'var(--muted)');
      line2(eq ? 'equal, skip it' : 'differ, keep going', 'var(--muted)');
    } else if (s.phase === 'skip-i') {
      const a = s.cmp[0], b = s.cmp[1];
      line1('nums[' + a + '] = nums[' + b + '] = ' + NUMS[a], 'var(--bad)');
      line2('duplicate anchor, skip to avoid repeats', 'var(--bad)');
    } else if (s.phase === 'break') {
      line1('nums[' + s.i + '] = ' + NUMS[s.i] + ' > 0', 'var(--bad)');
      line2('everything left is positive, break', 'var(--bad)');
    } else if (s.phase === 'exhaust') {
      line2('l met r, this anchor is done', 'var(--muted)');
    }

    // found panel on the right, the output accumulator
    const FX = 360;
    kids.push(svg('text', { x: FX, y: 34, style: LBL }, 'found'));
    if (s.found.length === 0) {
      kids.push(svg('text', { x: FX, y: 58, style: TRP + ';fill:var(--muted)' }, '(none yet)'));
    } else {
      s.found.forEach((t, ti) => {
        const y = 44 + ti * 30;
        const fresh = s.phase === 'hit' && ti === s.found.length - 1;
        kids.push(svg('rect', { x: FX, y, width: 116, height: 24, rx: 5,
          style: 'fill:var(--panel);stroke:var(--ok);stroke-width:' + (fresh ? 2 : 1.2) }));
        kids.push(svg('text', { x: FX + 10, y: y + 12, 'dominant-baseline': 'middle', style: TRP + ';fill:var(--ok)' },
          '[' + t.join(', ') + ']'));
      });
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
