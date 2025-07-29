'use strict';

// Merge [1,2,4] and [1,3,4] with a dummy-rooted result. Lists a and b are two rows;
// the merged list grows below, rooted at dummy. Compared heads go accent, the spliced
// node lands in the result (ok), the tail arrow tracks it, then the survivor is appended.
registerAnim('p19-merge', (ctx) => {
  const AV = [1, 2, 4], BV = [1, 3, 4];
  const NW = 56, NH = 38;
  const XL = [190, 320, 450];          // list a / b column centers
  const AY = 82, BY = 176;             // list a / b row centers
  const NULLX = 566;                   // null token center, right of each list
  const RY = 250, DX = 110, RDX = 82;  // result row center, dummy center, node spacing
  const DW = 54, RW = 52;              // dummy / result node widths

  const VAL = 'font:600 17px ui-monospace,monospace;fill:var(--ink)';
  const LBL = 'font:10px ui-monospace,monospace';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const NUL = 'font:italic 12px ui-monospace,monospace;fill:var(--muted)';
  const ROW = 'font:600 11px ui-monospace,monospace;fill:var(--muted)';

  const val = (r) => r.list === 'a' ? AV[r.idx] : BV[r.idx];

  // run the real algorithm, one snapshot per executed line
  function buildStates() {
    const states = [];
    let ai = 0, bi = 0, tailPos = -1, appendStart = -1;
    const result = [];
    const push = (o) => states.push(Object.assign(
      { ai, bi, tailPos, appendStart, result: result.map(r => ({ list: r.list, idx: r.idx })) }, o));

    push({ line: 4, phase: 'init',
      caption: 'dummy is a throwaway node. its next will hold the real head, so the first splice needs no special case.' });
    push({ line: 5, phase: 'init',
      caption: 'tail rides on dummy. it always points at the last node placed in the result.' });

    while (ai < AV.length && bi < BV.length) {
      const av = AV[ai], bv = BV[bi], takeA = av <= bv;
      push({ line: 7, phase: 'cmp',
        caption: 'compare heads ' + av + ' and ' + bv + '. a <= b is '
          + (takeA ? 'true, take a' : 'false, take b')
          + (av === bv ? '. ties keep a first, so the merge is stable.' : '.') });
      if (takeA) {
        result.push({ list: 'a', idx: ai });
        push({ line: 8, phase: 'splice',
          caption: 'splice a\'s node ' + av + ' onto tail->next. it joins the merged list.' });
        ai += 1;
        push({ line: 9, phase: 'advtaken',
          caption: ai < AV.length ? 'advance a to node ' + AV[ai] + ', the list we just took from.'
            : 'advance a. list a is now empty.' });
      } else {
        result.push({ list: 'b', idx: bi });
        push({ line: 11, phase: 'splice',
          caption: 'splice b\'s node ' + bv + ' onto tail->next. it joins the merged list.' });
        bi += 1;
        push({ line: 12, phase: 'advtaken',
          caption: bi < BV.length ? 'advance b to node ' + BV[bi] + ', the list we just took from.'
            : 'advance b. list b is now empty.' });
      }
      tailPos = result.length - 1;
      push({ line: 14, phase: 'advtail',
        caption: 'tail follows onto node ' + val(result[tailPos]) + ', ready for the next splice.' });
    }

    push({ line: 6, phase: 'exit',
      caption: (ai >= AV.length ? 'a' : 'b') + ' is null, so the while condition fails and the loop stops. the other list still has nodes.' });

    appendStart = result.length;
    if (ai < AV.length) { while (ai < AV.length) { result.push({ list: 'a', idx: ai }); ai += 1; } }
    else { while (bi < BV.length) { result.push({ list: 'b', idx: bi }); bi += 1; } }
    push({ line: 16, phase: 'append',
      caption: 'one list is empty. hook tail->next straight onto the survivor\'s remaining nodes, one assignment, no relinking.' });
    push({ line: 17, phase: 'return',
      caption: 'return dummy.next, the true head. the merged list reads 1 1 2 3 4 4.' });
    return states;
  }

  // one node box, returns its svg pieces
  function nodeBox(cx, cy, txt, stroke, sw, opacity, w) {
    const op = opacity == null ? '' : ';opacity:' + opacity;
    return [
      svg('rect', { x: cx - w / 2, y: cy - NH / 2, width: w, height: NH, rx: 7,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw + op }),
      svg('text', { x: cx, y: cy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + op }, txt),
    ];
  }
  // horizontal link, arrowhead at x2 (left edge of target)
  function link(x1, x2, y, col, w) {
    return [
      svg('line', { x1, y1: y, x2, y2: y, style: 'stroke:' + col + ';stroke-width:' + w }),
      svg('polygon', { points: x2 + ',' + y + ' ' + (x2 - 7) + ',' + (y - 4) + ' ' + (x2 - 7) + ',' + (y + 4), style: 'fill:' + col }),
    ];
  }
  // down arrow, tip at (x, tipY), label above
  function ptrDown(x, tipY, label, col) {
    const topY = tipY - 15;
    return [
      svg('line', { x1: x, y1: topY, x2: x, y2: tipY - 1, style: 'stroke:' + col + ';stroke-width:1.5' }),
      svg('polygon', { points: x + ',' + tipY + ' ' + (x - 5) + ',' + (tipY - 8) + ' ' + (x + 5) + ',' + (tipY - 8), style: 'fill:' + col }),
      svg('text', { x, y: topY - 3, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, label),
    ];
  }
  // up arrow, tip at (x, tipY), label below
  function ptrUp(x, tipY, label, col) {
    const botY = tipY + 15;
    return [
      svg('line', { x1: x, y1: botY, x2: x, y2: tipY + 1, style: 'stroke:' + col + ';stroke-width:1.5' }),
      svg('polygon', { points: x + ',' + tipY + ' ' + (x - 5) + ',' + (tipY + 8) + ' ' + (x + 5) + ',' + (tipY + 8), style: 'fill:' + col }),
      svg('text', { x, y: botY + 11, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, label),
    ];
  }

  function render(s) {
    const W = 700, H = 312;
    const kids = [];
    const rCx = (i) => DX + (i + 1) * RDX;   // result node i center

    // legend
    const leg = [['comparing', 'var(--accent)'], ['merged', 'var(--ok)'], ['waiting', 'var(--muted)']];
    let lx = 12;
    leg.forEach(([t, c]) => {
      kids.push(svg('rect', { x: lx, y: 10, width: 12, height: 12, rx: 3, style: 'fill:none;stroke:' + c + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 18, y: 20, style: LBL + ';fill:var(--muted)' }, t));
      lx += 100;
    });

    // row labels
    kids.push(svg('text', { x: 10, y: AY + 4, style: ROW }, 'a'));
    kids.push(svg('text', { x: 10, y: BY + 4, style: ROW }, 'b'));
    kids.push(svg('text', { x: 10, y: RY + 4, style: ROW }, 'out'));

    // null tokens right of each list
    [[NULLX, AY], [NULLX, BY]].forEach(([x, y]) => {
      kids.push(svg('rect', { x: x - 22, y: y - 15, width: 44, height: 30, rx: 6,
        style: 'fill:none;stroke:var(--line);stroke-width:1;stroke-dasharray:3 3' }));
      kids.push(svg('text', { x, y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));
    });

    // list a / b: remaining chain links, then nodes
    const drawList = (VALS, ptr, rowY, isCmp) => {
      for (let i = ptr; i < VALS.length; i++) {
        const dst = i < VALS.length - 1 ? XL[i + 1] - NW / 2 : NULLX - 22;
        link(XL[i] + NW / 2, dst, rowY, 'var(--muted)', 1.3).forEach(n => kids.push(n));
      }
      VALS.forEach((v, i) => {
        const consumed = i < ptr, isHead = i === ptr;
        const cmpHi = isCmp && isHead;
        const stroke = cmpHi ? 'var(--accent)' : consumed ? 'var(--line)' : isHead ? 'var(--ink)' : 'var(--muted)';
        const sw = cmpHi ? 2.5 : isHead ? 2 : 1;
        nodeBox(XL[i], rowY, v, stroke, sw, consumed ? 0.3 : null, NW).forEach(n => kids.push(n));
      });
    };
    drawList(AV, s.ai, AY, s.phase === 'cmp');
    drawList(BV, s.bi, BY, s.phase === 'cmp');

    // a / b pointers (accent on the compared head, else muted)
    const aX = s.ai < AV.length ? XL[s.ai] : NULLX;
    const bX = s.bi < BV.length ? XL[s.bi] : NULLX;
    ptrDown(aX, AY - NH / 2, 'a', s.phase === 'cmp' ? 'var(--accent)' : 'var(--muted)').forEach(n => kids.push(n));
    ptrDown(bX, BY - NH / 2, 'b', s.phase === 'cmp' ? 'var(--accent)' : 'var(--muted)').forEach(n => kids.push(n));

    // dummy node
    kids.push(svg('text', { x: DX, y: RY - NH / 2 - 8, 'text-anchor': 'middle', style: LBL + ';fill:var(--muted)' }, 'dummy'));
    nodeBox(DX, RY, '', 'var(--line)', 1.4, null, DW).forEach(n => kids.push(n));
    kids.push(svg('line', { x1: DX - 8, y1: RY - 8, x2: DX + 8, y2: RY + 8, style: 'stroke:var(--line);stroke-width:1.4' }));

    // result chain links, dummy -> r0 -> r1 -> ...
    for (let j = 0; j < s.result.length; j++) {
      const srcCx = j === 0 ? DX : rCx(j - 1);
      const srcHalf = j === 0 ? DW / 2 : RW / 2;
      let col = 'var(--ok)', w = 1.8;
      if (s.phase === 'splice' && j === s.result.length - 1) { col = 'var(--accent)'; w = 2.5; }
      else if (s.phase === 'append' && j === s.appendStart) { col = 'var(--accent)'; w = 2.5; }
      else if (s.phase === 'return' && j === 0) { col = 'var(--accent)'; w = 2.5; }
      link(srcCx + srcHalf, rCx(j) - RW / 2, RY, col, w).forEach(n => kids.push(n));
    }

    // result nodes
    s.result.forEach((r, i) => {
      const isNew = i === s.result.length - 1;
      const appended = s.appendStart >= 0 && i >= s.appendStart;
      let stroke = 'var(--ok)', sw = 2;
      if (s.phase === 'splice' && isNew) sw = 2.5;
      if (s.phase === 'append' && appended) { stroke = 'var(--accent)'; sw = 2.5; }
      nodeBox(rCx(i), RY, val(r), stroke, sw, null, RW).forEach(n => kids.push(n));
    });

    // 'head' label on the returned head
    if (s.phase === 'return' && s.result.length) {
      kids.push(svg('text', { x: rCx(0), y: RY - NH / 2 - 8, 'text-anchor': 'middle',
        style: 'font:600 11px ui-monospace,monospace;fill:var(--ok)' }, 'head'));
    }

    // tail pointer under the result
    const tailCx = s.tailPos < 0 ? DX : rCx(s.tailPos);
    ptrUp(tailCx, RY + NH / 2, 'tail', 'var(--ink)').forEach(n => kids.push(n));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
