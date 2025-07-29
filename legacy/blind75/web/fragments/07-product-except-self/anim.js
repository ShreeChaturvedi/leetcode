'use strict';

// Product of array except self on nums = [1, 2, 3, 4].
// Prefix pass fills out[i] with the product of everything LEFT of i (forward).
// Suffix pass walks right to left, multiplying in a running product of everything
// RIGHT of i. The running value (out.back(), then right) rides along as a badge.
// No division, O(1) extra space. Cell fills and the moving index ARE the lesson.
registerAnim('p07-prefix', (ctx) => {
  const NUMS = [1, 2, 3, 4];
  const N = NUMS.length;
  const CX = [130, 246, 362, 478];       // column centers
  const CW = 86, CH = 46;                // cell width / height
  const NUMS_Y = 60, OUT_Y = 150;        // row tops
  const numsMid = NUMS_Y + CH / 2;       // 83
  const outMid = OUT_Y + CH / 2;         // 173

  const LBL = 'font:10px ui-monospace,monospace';
  const VAL = 'font:600 18px ui-monospace,monospace';
  const ROWLAB = 'font:600 12px ui-monospace,monospace;fill:var(--muted)';
  const IDX = 'font:700 12px ui-monospace,monospace';
  const BLAB = 'font:600 11px ui-monospace,monospace';
  const BVAL = 'font:700 15px ui-monospace,monospace';

  // run the real algorithm, one snapshot per line executed
  function buildStates() {
    const states = [];
    const out = [null, null, null, null];
    let right = 1;
    const push = (o) => states.push(Object.assign({ out: out.slice(), right }, o));

    push({ line: 4, phase: 'init', i: null, src: null, write: null, badge: null, finalFrom: N,
      caption: 'Build an empty output array. The prefix pass fills it with products of everything to the left.' });

    out[0] = 1;
    push({ line: 6, phase: 'prefix', i: 0, src: null, write: 0, badge: { k: 'left', v: 1 }, finalFrom: N,
      caption: 'Nothing sits left of index 0, so out[0] = 1.' });

    for (let i = 1; i < N; ++i) {
      const back = out[i - 1];
      out[i] = NUMS[i - 1] * back;
      const done = i === N - 1 ? ' The left pass is done, out is [' + out.join(', ') + '].' : '';
      push({ line: 8, phase: 'prefix', i, src: i - 1, write: i, badge: { k: 'left', v: out[i] }, finalFrom: N,
        caption: 'out[' + i + '] = nums[' + (i - 1) + '] * out.back() = ' + NUMS[i - 1] + ' * ' + back + ' = ' + out[i] + '.' + done });
    }

    push({ line: 10, phase: 'sinit', i: null, src: null, write: null, badge: { k: 'right', v: 1 }, finalFrom: N,
      caption: 'Seed right = 1, a running product of everything to the right, and walk backward from the end.' });

    for (let i = N; i-- > 0; ) {
      const before = out[i];
      out[i] *= right;
      let mnote = '';
      if (i === N - 1) mnote = ' Nothing lies right of the last index.';
      if (i === 0) mnote = ' Every cell now holds the product of the others.';
      push({ line: 12, phase: 'smul', i, src: null, write: i, badge: { k: 'right', v: right }, finalFrom: i,
        caption: 'out[' + i + '] *= right = ' + before + ' * ' + right + ' = ' + out[i] + '.' + mnote });

      const prevRight = right;
      right *= NUMS[i];
      const enote = i === 0 ? ' Index 0 is already finished, so this value is never read again.' : '';
      push({ line: 13, phase: 'sext', i, src: i, write: null, badge: { k: 'right', v: right }, finalFrom: i,
        caption: 'Extend right through nums[' + i + ']: right = ' + prevRight + ' * ' + NUMS[i] + ' = ' + right + '.' + enote });
    }

    push({ line: 15, phase: 'done', i: null, src: null, write: null, badge: null, finalFrom: 0,
      caption: 'return [' + out.join(', ') + ']. Two linear passes, no division, O(1) extra space.' });

    return states;
  }

  function render(s) {
    const W = 600, H = 250;
    const kids = [];

    // legend
    const legend = [['writing', 'var(--accent)'], ['final', 'var(--ok)'], ['factor', 'var(--warn)']];
    let lx = 16;
    legend.forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 14, width: 11, height: 11, rx: 2, style: 'fill:' + col }));
      kids.push(svg('text', { x: lx + 17, y: 23, style: LBL + ';fill:var(--muted)' }, txt));
      lx += 92;
    });

    // running-value badge (top right), the value carried between cells
    if (s.badge) {
      const bx = 372, bw = 212, by = 10, bh = 30;
      kids.push(svg('rect', { x: bx, y: by, width: bw, height: bh, rx: 7,
        style: 'fill:var(--panel);stroke:var(--accent);stroke-width:1.5' }));
      kids.push(svg('text', { x: bx + 12, y: by + 20, style: BLAB + ';fill:var(--muted)' },
        s.badge.k === 'left' ? 'left product' : 'running right'));
      kids.push(svg('text', { x: bx + bw - 12, y: by + 20, 'text-anchor': 'end', style: BVAL + ';fill:var(--accent)' }, s.badge.v));
    }

    // row labels
    kids.push(svg('text', { x: 16, y: numsMid + 4, style: ROWLAB }, 'nums'));
    kids.push(svg('text', { x: 16, y: outMid + 4, style: ROWLAB }, 'out'));

    // nums row: static input, the current factor ringed in warn
    NUMS.forEach((v, i) => {
      const isFactor = s.src === i;
      kids.push(svg('rect', { x: CX[i] - CW / 2, y: NUMS_Y, width: CW, height: CH, rx: 7,
        style: 'fill:var(--panel);stroke:' + (isFactor ? 'var(--warn)' : 'var(--line)') + ';stroke-width:' + (isFactor ? 2.5 : 1) }));
      kids.push(svg('text', { x: CX[i], y: numsMid, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: VAL + ';fill:' + (isFactor ? 'var(--warn)' : 'var(--ink)') }, v));
    });

    // out row: write cell accent, finalized cells ok, filled cells muted, empty dashed
    s.out.forEach((v, i) => {
      let stroke, sw, txtCol, dash = null, showVal = v !== null, weight = 600;
      if (s.write === i) { stroke = 'var(--accent)'; sw = 2.5; txtCol = 'var(--accent)'; weight = 700; }
      else if (i >= s.finalFrom) { stroke = 'var(--ok)'; sw = 2; txtCol = 'var(--ok)'; }
      else if (v !== null) { stroke = 'var(--line)'; sw = 1; txtCol = 'var(--muted)'; }
      else { stroke = 'var(--line)'; sw = 1; txtCol = 'var(--muted)'; dash = '4 3'; showVal = false; }
      kids.push(svg('rect', { x: CX[i] - CW / 2, y: OUT_Y, width: CW, height: CH, rx: 7,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw + (dash ? ';stroke-dasharray:' + dash : '') }));
      if (showVal)
        kids.push(svg('text', { x: CX[i], y: outMid, 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: VAL + ';fill:' + txtCol + ';font-weight:' + weight }, v));
    });

    // index pointer i, below the out row pointing up at the current column
    if (s.i != null) {
      const px = CX[s.i], tipY = OUT_Y + CH + 6;   // 202
      kids.push(svg('polygon', { points: px + ',' + tipY + ' ' + (px - 6) + ',' + (tipY + 9) + ' ' + (px + 6) + ',' + (tipY + 9),
        style: 'fill:var(--accent)' }));
      kids.push(svg('line', { x1: px, y1: tipY + 9, x2: px, y2: tipY + 22, style: 'stroke:var(--accent);stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: tipY + 34, 'text-anchor': 'middle', style: IDX + ';fill:var(--accent)' }, 'i'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
