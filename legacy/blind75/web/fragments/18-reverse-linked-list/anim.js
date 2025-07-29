'use strict';

// Three-pointer reverse of 1 -> 2 -> 3 -> 4. Nodes hold fixed positions, only the
// links and the prev/cur/next pointer arrows move. That movement is the lesson.
registerAnim('p18-iter', (ctx) => {
  const VALS = [1, 2, 3, 4];
  const CX = [150, 278, 406, 534];      // node center x by slot
  const NULL_L = 46, NULL_R = 620;      // null anchor centers (left = reversed tail, right = walk falls off)
  const NW = 62, NH = 40, NY = 54;      // node box width / height / top
  const MID = NY + NH / 2;              // link vertical center = 74
  const BOT = NY + NH;                  // node bottom = 94

  const LBL = 'font:10px ui-monospace,monospace';
  const VAL = 'font:600 17px ui-monospace,monospace;fill:var(--ink)';
  const NUL = 'font:italic 12px ui-monospace,monospace;fill:var(--muted)';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const OFF = { prev: -18, cur: 0, next: 18 };   // horizontal lane per pointer, keeps them apart on one node

  // where a slot / null token sits horizontally
  const anchorX = (v) => v === 'L' ? NULL_L : v === 'R' ? NULL_R : CX[v];
  const nameOf = (v) => (v === 'L' || v === 'R') ? 'null' : 'node ' + VALS[v];

  // run the real algorithm, one snapshot per line executed
  function buildStates() {
    const states = [];
    let nxt = [1, 2, 3, 'R'];   // each node's next: slot index | 'L' | 'R'
    let prev = 'L';             // null, drawn at the left anchor
    let cur = 0;                // head
    const push = (o) => states.push(Object.assign({ nxt: nxt.slice(), prev, cur }, o));

    push({ cur: undefined, nextv: undefined, line: 4, phase: 'init',
      caption: 'prev starts as null, the left anchor. it becomes the tail of the reversed list.' });
    push({ nextv: undefined, line: 5, phase: 'init',
      caption: 'cur starts at head, node 1. next stays unset until the loop body.' });
    while (cur !== 'R') {
      const c = cur, nv = nxt[c];
      push({ nextv: nv, line: 7, phase: 'save',
        caption: 'save next = ' + nameOf(nv) + ', node ' + VALS[c] + "'s successor, before the link is overwritten." });
      nxt[c] = prev;
      push({ nextv: nv, line: 8, phase: 'flip',
        caption: 'flip node ' + VALS[c] + "'s next onto " + nameOf(prev) + '. that link is now reversed.' });
      prev = c;
      push({ nextv: nv, line: 9, phase: 'advprev',
        caption: 'advance prev to node ' + VALS[c] + '. it heads the reversed part now.' });
      cur = nv;
      push({ nextv: undefined, line: 10, phase: 'advcur',
        caption: cur === 'R' ? 'advance cur to null, the walk has run off the end.'
          : 'advance cur to ' + nameOf(cur) + ', the next node to flip.' });
    }
    push({ nextv: undefined, line: 6, phase: 'end',
      caption: 'cur is null, so the while condition fails and the loop stops.' });
    push({ cur: undefined, nextv: undefined, line: 12, phase: 'return',
      caption: 'return prev, node ' + VALS[prev] + '. the list now reads 4 -> 3 -> 2 -> 1.' });
    return states;
  }

  function render(s) {
    const W = 672, H = 190;
    const kids = [];

    // legend across the top (offloads the color meaning)
    const legend = [['flipping', 'var(--accent)'], ['reversed', 'var(--ok)'], ['forward', 'var(--muted)']];
    let lx = 10;
    legend.forEach(([txt, col]) => {
      kids.push(svg('line', { x1: lx, y1: 20, x2: lx + 18, y2: 20, style: 'stroke:' + col + ';stroke-width:2.5' }));
      kids.push(svg('text', { x: lx + 24, y: 24, style: LBL + ';fill:var(--muted)' }, txt));
      lx += 100;
    });

    // null anchors
    [NULL_L, NULL_R].forEach((cx) => {
      kids.push(svg('rect', { x: cx - 22, y: NY + 4, width: 44, height: NH - 8, rx: 6,
        style: 'fill:none;stroke:var(--line);stroke-width:1;stroke-dasharray:3 3' }));
      kids.push(svg('text', { x: cx, y: MID, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));
    });

    // nodes
    VALS.forEach((v, i) => {
      const isCur = s.cur === i, isPrev = s.prev === i;
      const stroke = isCur ? 'var(--accent)' : isPrev ? 'var(--ok)' : 'var(--line)';
      kids.push(svg('rect', { x: CX[i] - NW / 2, y: NY, width: NW, height: NH, rx: 7,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (isCur || isPrev ? 2 : 1) }));
      kids.push(svg('text', { x: CX[i], y: MID, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL }, v));
    });

    // each node's outgoing next link, at the vertical middle in the gaps
    s.nxt.forEach((t, i) => {
      const leftward = t === 'L' || (typeof t === 'number' && t < i);
      const flipping = s.phase === 'flip' && s.cur === i;
      const col = flipping ? 'var(--accent)' : leftward ? 'var(--ok)' : 'var(--muted)';
      const w = flipping ? 2.5 : leftward ? 2 : 1.5;
      const tx = anchorX(t);
      const sx = leftward ? CX[i] - NW / 2 : CX[i] + NW / 2;
      const ex = leftward ? tx + (t === 'L' ? 22 : NW / 2) : tx - (t === 'R' ? 22 : NW / 2);
      const dir = leftward ? 1 : -1;   // arrowhead opens back toward the source
      kids.push(svg('line', { x1: sx, y1: MID, x2: ex, y2: MID, style: 'stroke:' + col + ';stroke-width:' + w }));
      kids.push(svg('polygon', { points: ex + ',' + MID + ' ' + (ex + dir * 8) + ',' + (MID - 5) + ' ' + (ex + dir * 8) + ',' + (MID + 5),
        style: 'fill:' + col }));
    });

    // prev / cur / next pointer arrows under the nodes, pointing up
    const drawPtr = (label, v, col, laneBot, labelY) => {
      if (v === undefined || v === null) return;
      const px = anchorX(v) + OFF[label];
      kids.push(svg('polygon', { points: px + ',' + BOT + ' ' + (px - 5) + ',' + (BOT + 8) + ' ' + (px + 5) + ',' + (BOT + 8), style: 'fill:' + col }));
      kids.push(svg('line', { x1: px, y1: BOT + 8, x2: px, y2: laneBot, style: 'stroke:' + col + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: labelY, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, label));
    };
    drawPtr('prev', s.prev, 'var(--ok)', 118, 130);
    if (s.phase !== 'return') drawPtr('cur', s.cur, 'var(--accent)', 134, 146);
    if (s.phase === 'save' || s.phase === 'flip' || s.phase === 'advprev') drawPtr('next', s.nextv, 'var(--muted)', 118, 130);

    // final: mark the new head
    if (s.phase === 'return' && typeof s.prev === 'number') {
      kids.push(svg('text', { x: CX[s.prev], y: 46, 'text-anchor': 'middle', style: 'font:600 11px ui-monospace,monospace;fill:var(--ok)' }, 'new head'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
