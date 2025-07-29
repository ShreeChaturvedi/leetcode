'use strict';

// Merge 3 sorted lists with a min-heap of heads. The heap is a small pool of
// candidate heads; each step pops the smallest onto the growing result (--ok)
// and pushes that node's successor (--accent). Line-synced to the heap snippet.
registerAnim('p23-heap', (ctx) => {
  const LISTS = { A: [1, 4, 5], B: [1, 3, 4], C: [2, 6] };
  const ORDER = ['A', 'B', 'C'];

  const NW = 42, NH = 30;                       // source & result node box
  const ROW = { A: 44, B: 90, C: 136 };         // source row box-top y
  const SRCX = (i) => 64 + i * 58;              // source box left x
  const CW = 48, CH = 36, CTOP = 108;           // heap candidate box
  const CANDX = (slot) => 404 + slot * 88;      // candidate box left x
  const HX = 372, HY = 40, HW = 316, HH = 150;  // heap container
  const RTOP = 218, RESX = (i) => 64 + i * 54;  // result row

  const LBL = 'font:10px ui-monospace,monospace';
  const SUB = 'font:9px ui-monospace,monospace;fill:var(--muted)';
  const PTR = 'font:700 12px ui-monospace,monospace';
  const TAG = 'font:600 10px ui-monospace,monospace';

  // run the real min-heap merge, one snapshot per executed line
  function buildStates() {
    const states = [];
    let heap = [];        // candidates, each { list, idx }, in push order
    let result = [];      // placed nodes, in output order
    const V = (e) => LISTS[e.list][e.idx];
    const snap = (o) => states.push(Object.assign({
      heap: heap.map((x) => ({ list: x.list, idx: x.idx })),
      result: result.map((x) => ({ list: x.list, idx: x.idx })),
    }, o));

    snap({ line: 5, phase: 'declare',
      caption: 'a min-heap of node pointers, ordered by val so heap.top() is always the smallest.' });

    ORDER.forEach((L) => { if (LISTS[L].length > 0) heap.push({ list: L, idx: 0 }); });
    snap({ line: 7, phase: 'seed',
      caption: 'seed the heap with each list head: 1 from A, 1 from B, 2 from C. an empty list would push nothing.' });

    const minIndex = () => {
      let m = 0;
      for (let i = 1; i < heap.length; ++i) if (V(heap[i]) < V(heap[m])) m = i;
      return m;
    };

    while (heap.length) {
      const mi = minIndex();
      const top = heap[mi];
      heap.splice(mi, 1);
      result.push(top);
      snap({ line: 14, phase: 'splice', active: { list: top.list, idx: top.idx },
        caption: 'heap.top() is node ' + V(top) + ' from list ' + top.list
          + ', the global minimum. pop it and splice onto the result.' });

      const ni = top.idx + 1;
      if (ni < LISTS[top.list].length) {
        heap.push({ list: top.list, idx: ni });
        snap({ line: 16, phase: 'push', active: { list: top.list, idx: top.idx },
          pushed: { list: top.list, idx: ni },
          caption: 'push its successor, node ' + LISTS[top.list][ni] + ' from list ' + top.list
            + ', so the heap keeps one candidate per live list.' });
      } else {
        snap({ line: 16, phase: 'push', active: { list: top.list, idx: top.idx },
          caption: 'list ' + top.list + ' is exhausted, node->next is null, so the guard skips the push and the heap shrinks.' });
      }
    }

    snap({ line: 18, phase: 'return',
      caption: 'heap empty, all 8 nodes placed. return dummy.next: 1 1 2 3 4 4 5 6.' });
    return states;
  }

  function box(kids, x, y, w, h, val, stroke, sw, txt, op) {
    op = op == null ? 1 : op;
    kids.push(svg('rect', { x, y, width: w, height: h, rx: 6,
      style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + sw + ';opacity:' + op }));
    kids.push(svg('text', { x: x + w / 2, y: y + h / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
      style: 'font:600 16px ui-monospace,monospace;fill:' + txt + ';opacity:' + op }, val));
  }

  function arrowH(kids, xr, cy, xnl, color) {
    const x1 = xr + 2, x2 = xnl - 3;
    kids.push(svg('line', { x1, y1: cy, x2, y2: cy, style: 'stroke:' + color + ';stroke-width:1.5' }));
    kids.push(svg('polygon', { points: x2 + ',' + cy + ' ' + (x2 - 6) + ',' + (cy - 4) + ' ' + (x2 - 6) + ',' + (cy + 4),
      style: 'fill:' + color }));
  }

  function render(s) {
    const W = 720, H = 258, kids = [];
    const K = (e) => e.list + e.idx;
    const getV = (e) => LISTS[e.list][e.idx];
    const resultKeys = new Set(s.result.map(K));
    const heapKeys = new Set(s.heap.map(K));
    const activeK = s.active ? K(s.active) : null;
    const pushedK = s.pushed ? K(s.pushed) : null;

    // legend
    [['candidate', 'var(--accent)'], ['placed', 'var(--ok)'], ['consumed', 'var(--muted)']].forEach((it, idx) => {
      const lx = 12 + idx * 96;
      kids.push(svg('rect', { x: lx, y: 9, width: 12, height: 11, rx: 2, style: 'fill:none;stroke:' + it[1] + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LBL + ';fill:var(--muted)' }, it[0]));
    });

    // section labels
    kids.push(svg('text', { x: 12, y: HY - 6, style: TAG + ';fill:var(--muted)' }, 'lists'));
    kids.push(svg('text', { x: HX + 8, y: HY - 6, style: TAG + ';fill:var(--muted)' }, 'min-heap, top = smallest'));

    // source lists: arrows then boxes
    ORDER.forEach((L) => {
      const top = ROW[L], cy = top + NH / 2, arr = LISTS[L];
      kids.push(svg('text', { x: 44, y: cy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: PTR + ';fill:var(--muted)' }, L));
      arr.forEach((v, i) => { if (i < arr.length - 1) arrowH(kids, SRCX(i) + NW, cy, SRCX(i + 1), 'var(--line)'); });
      arr.forEach((v, i) => {
        const key = L + i, x = SRCX(i);
        const consumed = resultKeys.has(key), inHeap = heapKeys.has(key);
        const departing = s.phase === 'splice' && activeK === key;
        let stroke = 'var(--line)', sw = 1, txt = 'var(--ink)', op = 1;
        if (departing) { stroke = 'var(--ok)'; sw = 2.6; }
        else if (consumed) { txt = 'var(--muted)'; op = 0.4; }
        else if (inHeap) { stroke = 'var(--accent)'; sw = 2; }
        box(kids, x, top, NW, NH, v, stroke, sw, txt, op);
      });
    });

    // heap container
    kids.push(svg('rect', { x: HX, y: HY, width: HW, height: HH, rx: 10,
      style: 'fill:none;stroke:var(--line);stroke-width:1.2;stroke-dasharray:4 4' }));

    let minSlot = -1;
    s.heap.forEach((e, i) => { if (minSlot < 0 || getV(e) < getV(s.heap[minSlot])) minSlot = i; });

    if (s.heap.length === 0) {
      kids.push(svg('text', { x: HX + HW / 2, y: HY + HH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:italic 13px ui-monospace,monospace;fill:var(--muted)' }, 'empty'));
    }
    s.heap.forEach((e, slot) => {
      const x = CANDX(slot), isMin = slot === minSlot, isNew = pushedK === K(e);
      kids.push(svg('rect', { x, y: CTOP, width: CW, height: CH, rx: 6,
        style: 'fill:var(--panel);stroke:var(--accent);stroke-width:' + (isMin ? 2.8 : 1.6) }));
      kids.push(svg('text', { x: x + CW / 2, y: CTOP + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:600 17px ui-monospace,monospace;fill:var(--ink)' }, getV(e)));
      kids.push(svg('text', { x: x + CW - 6, y: CTOP + 11, 'text-anchor': 'end', style: SUB }, e.list));
      if (isMin) {
        const mx = x + CW / 2;
        kids.push(svg('polygon', { points: mx + ',' + (CTOP - 4) + ' ' + (mx - 6) + ',' + (CTOP - 13) + ' ' + (mx + 6) + ',' + (CTOP - 13),
          style: 'fill:var(--accent)' }));
        kids.push(svg('text', { x: mx, y: CTOP - 18, 'text-anchor': 'middle', style: TAG + ';fill:var(--accent)' }, 'top'));
      }
      if (isNew) kids.push(svg('text', { x: x + 6, y: CTOP + CH + 14, style: TAG + ';fill:var(--accent)' }, 'new'));
    });

    // result row
    kids.push(svg('text', { x: 10, y: RTOP + NH / 2, 'dominant-baseline': 'central', style: TAG + ';fill:var(--muted)' }, 'result'));
    if (s.result.length === 0) {
      kids.push(svg('text', { x: 64, y: RTOP + NH / 2, 'dominant-baseline': 'central',
        style: 'font:italic 12px ui-monospace,monospace;fill:var(--muted)' }, '(empty)'));
    }
    s.result.forEach((e, i) => { if (i < s.result.length - 1) arrowH(kids, RESX(i) + NW, RTOP + NH / 2, RESX(i + 1), 'var(--ok)'); });
    s.result.forEach((e, i) => {
      const hot = s.phase === 'splice' && i === s.result.length - 1;
      box(kids, RESX(i), RTOP, NW, NH, getV(e), 'var(--ok)', hot ? 2.8 : 1.6, 'var(--ink)', 1);
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
