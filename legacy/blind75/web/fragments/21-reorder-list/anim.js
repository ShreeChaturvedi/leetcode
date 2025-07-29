'use strict';

// Reorder 1 -> 2 -> 3 -> 4 -> 5 into 1 -> 5 -> 2 -> 4 -> 3 through three phases:
// slow/fast find the middle, the back half reverses, then the zipper interleaves.
// Nodes hold fixed positions, only the next links (drawn as arcs below) and the
// pointer arrows move. That movement is the lesson.
registerAnim('p21-reorder', (ctx) => {
  const VALS = [1, 2, 3, 4, 5];
  const CX = [96, 216, 336, 456, 576];   // node center x by slot
  const NULLX = 680;                      // null token center
  const NW = 66, NH = 44, NY = 108;       // node box width / height / top
  const NB = NY + NH;                      // node bottom = 152
  const NC = NY + NH / 2;                  // node vertical center = 130
  const INIT = [1, 2, 3, 4, 'N'];          // initial next of each slot: index or 'N' (null)

  const VAL = 'font:600 18px ui-monospace,monospace;fill:var(--ink)';
  const LBL = 'font:10px ui-monospace,monospace';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const NUL = 'font:italic 12px ui-monospace,monospace;fill:var(--muted)';

  // run the real algorithm, one snapshot per executed line
  function buildStates() {
    const S = [];
    const nxt = INIT.slice();
    let slow, fast, second, prev, np, first, fnext, snext;
    const push = (o) => S.push(Object.assign(
      { nxt: nxt.slice(), slow, fast, second, prev, np, first, fnext, snext }, o));

    // phase 1: slow/fast find the middle
    slow = 0;
    push({ line: 5, phase: 1, caption: 'phase 1, find middle: slow starts at head, node 1.' });
    fast = 0;
    push({ line: 6, phase: 1, caption: 'phase 1: fast starts at head too, it moves two nodes for every one of slow\'s.' });
    slow = 1;
    push({ line: 8, phase: 1, caption: 'phase 1: fast has two nodes ahead, so enter the loop. slow steps one, to node 2.' });
    fast = 2;
    push({ line: 9, phase: 1, caption: 'phase 1: fast steps two, to node 3.' });
    slow = 2;
    push({ line: 8, phase: 1, caption: 'phase 1: still two ahead, loop again. slow steps to node 3.' });
    fast = 4;
    push({ line: 9, phase: 1, caption: 'phase 1: fast steps two, to node 5, the last node.' });
    push({ line: 7, phase: 1, caption: 'phase 1: fast->next->next is null now, stop. slow rests on node 3, the middle.' });

    // phase 2: reverse the back half
    fast = undefined;
    second = 3;
    push({ line: 11, phase: 2, caption: 'phase 2, reverse back: second heads the back half at node 4.' });
    nxt[2] = 'N';
    push({ line: 12, phase: 2, hotLink: 2, caption: 'phase 2: cut node 3\'s next to null. the front half 1->2->3 now terminates, no cycle.' });
    slow = undefined;
    prev = 'N';
    push({ line: 13, phase: 2, caption: 'phase 2: prev is null, the future tail of the reversed back half.' });
    np = 4;
    push({ line: 15, phase: 2, caption: 'phase 2: save next = node 5 before rewiring node 4.' });
    nxt[3] = 'N';
    push({ line: 16, phase: 2, hotLink: 3, caption: 'phase 2: flip node 4\'s next onto null.' });
    prev = 3; second = 4; np = undefined;
    push({ line: 17, phase: 2, caption: 'phase 2: advance prev to node 4, second to node 5.' });
    np = 'N';
    push({ line: 15, phase: 2, caption: 'phase 2: save next = null, node 5 is the last node.' });
    nxt[4] = 3;
    push({ line: 16, phase: 2, hotLink: 4, caption: 'phase 2: flip node 5\'s next onto node 4. the back half is now 5->4.' });
    prev = 4; second = 'N'; np = undefined;
    push({ line: 14, phase: 2, caption: 'phase 2: advance second to null, the loop ends. prev heads the reversed 5->4.' });

    // phase 3: zipper the two halves
    second = undefined;
    first = 0;
    push({ line: 20, phase: 3, caption: 'phase 3, zipper: first heads the front at node 1, prev heads the back at node 5.' });
    fnext = 1; snext = 3;
    push({ line: 22, phase: 3, caption: 'phase 3: save both successors first, fnext = node 2 and snext = node 4.' });
    nxt[0] = 4;
    push({ line: 24, phase: 3, hotLink: 0, caption: 'phase 3: point node 1 at node 5.' });
    nxt[4] = 1;
    push({ line: 25, phase: 3, hotLink: 4, caption: 'phase 3: point node 5 at node 2, the saved front successor.' });
    first = 1; prev = 3; fnext = undefined; snext = undefined;
    push({ line: 26, phase: 3, caption: 'phase 3: advance first to node 2, prev to node 4.' });
    fnext = 2; snext = 'N';
    push({ line: 22, phase: 3, caption: 'phase 3: save again, fnext = node 3 and snext = null.' });
    nxt[1] = 3;
    push({ line: 24, phase: 3, hotLink: 1, caption: 'phase 3: point node 2 at node 4.' });
    nxt[3] = 2;
    push({ line: 25, phase: 3, hotLink: 3, caption: 'phase 3: point node 4 at node 3.' });
    first = 2; prev = 'N'; fnext = undefined; snext = undefined;
    push({ line: 21, phase: 3, caption: 'phase 3: prev is null, stop. the list now reads 1 -> 5 -> 2 -> 4 -> 3.' });
    return S;
  }

  function render(s) {
    const W = 720, H = 250;
    const kids = [];

    // phase banner across the top
    const phases = [['1', 'find middle'], ['2', 'reverse back'], ['3', 'zipper']];
    let bx = 12;
    phases.forEach(([n, label], idx) => {
      const on = s.phase === idx + 1;
      const col = on ? 'var(--accent)' : 'var(--muted)';
      kids.push(svg('text', { x: bx, y: 24, style: 'font:700 12px ui-monospace,monospace;fill:' + col }, n + ' ' + label));
      bx += label.length * 7 + 30;
    });

    // link legend, top right
    const leg = [['rewiring', 'var(--accent)'], ['changed', 'var(--ok)'], ['original', 'var(--muted)']];
    let lx = 402;
    leg.forEach(([t, c]) => {
      kids.push(svg('line', { x1: lx, y1: 20, x2: lx + 16, y2: 20, style: 'stroke:' + c + ';stroke-width:2.6' }));
      kids.push(svg('text', { x: lx + 21, y: 24, style: LBL + ';fill:var(--muted)' }, t));
      lx += t.length * 6 + 42;
    });

    // null token
    kids.push(svg('rect', { x: NULLX - 22, y: NC - 16, width: 44, height: 32, rx: 6,
      style: 'fill:none;stroke:var(--line);stroke-width:1;stroke-dasharray:3 3' }));
    kids.push(svg('text', { x: NULLX, y: NC, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));

    // next links: quadratic arcs below the row, arrowhead entering the target's bottom edge
    s.nxt.forEach((t, i) => {
      if (t === undefined) return;
      const sx = CX[i];
      const dx = t === 'N' ? NULLX : CX[t];
      const changed = t !== INIT[i];
      const hot = s.hotLink === i;
      const col = hot ? 'var(--accent)' : changed ? 'var(--ok)' : 'var(--muted)';
      const w = hot ? 3 : changed ? 2.4 : 1.6;
      const dist = Math.max(1, Math.round(Math.abs(dx - sx) / 120));
      const arcH = 22 + 16 * dist;
      const mx = (sx + dx) / 2;
      kids.push(svg('path', { d: 'M ' + sx + ' ' + NB + ' Q ' + mx + ' ' + (NB + arcH) + ' ' + dx + ' ' + NB,
        style: 'fill:none;stroke:' + col + ';stroke-width:' + w }));
      kids.push(svg('polygon', { points: dx + ',' + NB + ' ' + (dx - 5) + ',' + (NB + 9) + ' ' + (dx + 5) + ',' + (NB + 9),
        style: 'fill:' + col }));
    });

    // nodes (drawn over the arc endpoints)
    VALS.forEach((v, i) => {
      const accent = s.hotLink === i || s.fast === i || s.second === i || s.first === i;
      const okb = s.slow === i || s.prev === i;
      const stroke = accent ? 'var(--accent)' : okb ? 'var(--ok)' : 'var(--line)';
      const sw = accent ? 2.4 : okb ? 2 : 1.5;
      kids.push(svg('rect', { x: CX[i] - NW / 2, y: NY, width: NW, height: NH, rx: 8,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: CX[i], y: NC, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL }, v));
    });

    // pointer arrows above the nodes, pointing down. same-target pointers fan out.
    const ptrs = [];
    const add = (label, val, col) => { if (val === undefined) return; ptrs.push({ label, pos: val, col }); };
    add('slow', s.slow, 'var(--ok)');
    add('fast', s.fast, 'var(--accent)');
    add('second', s.second, 'var(--accent)');
    add('prev', s.prev, 'var(--ok)');
    add('next', s.np, 'var(--muted)');
    add('first', s.first, 'var(--accent)');
    add('fnext', s.fnext, 'var(--muted)');
    add('snext', s.snext, 'var(--muted)');

    const groups = {};
    ptrs.forEach(p => { (groups[p.pos] = groups[p.pos] || []).push(p); });
    Object.keys(groups).forEach(pos => {
      const g = groups[pos];
      const baseX = pos === 'N' ? NULLX : CX[Number(pos)];
      g.forEach((p, k) => {
        const x = baseX + (k - (g.length - 1) / 2) * 34;
        const tipY = NY - 3;
        kids.push(svg('line', { x1: x, y1: NY - 22, x2: x, y2: tipY - 1, style: 'stroke:' + p.col + ';stroke-width:1.5' }));
        kids.push(svg('polygon', { points: x + ',' + tipY + ' ' + (x - 5) + ',' + (tipY - 8) + ' ' + (x + 5) + ',' + (tipY - 8),
          style: 'fill:' + p.col }));
        kids.push(svg('text', { x, y: NY - 26, 'text-anchor': 'middle', style: PTR + ';fill:' + p.col }, p.label));
      });
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
