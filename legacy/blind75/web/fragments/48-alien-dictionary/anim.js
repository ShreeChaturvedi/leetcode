'use strict';

// Alien Dictionary on ["wrt","wrf","er","ett","rftt"]. Each adjacent pair is compared,
// the first differing char is boxed in --accent, and the resulting precedence edge appears
// in the letter graph. Then Kahn peels the zero-indegree letters, emitting "wertf". The two
// panels light the diff char and its new edge in the same accent, linking the lesson.
registerAnim('p48-alien', (ctx) => {
  const WORDS = ['wrt', 'wrf', 'er', 'ett', 'rftt'];
  const LET = ['w', 'e', 'r', 't', 'f'];          // node order == hand-placed positions
  const IDX = { w: 0, e: 1, r: 2, t: 3, f: 4 };
  const POS = [[410, 96], [620, 96], [620, 214], [410, 214], [515, 300]];
  const R = 27;

  function buildStates() {
    const indeg = [0, 0, 0, 0, 0];
    const status = ['wait', 'wait', 'wait', 'wait', 'wait'];   // wait | ready | active | done
    const edges = [];
    let queue = [];
    let order = '';
    const states = [];
    const snap = (o) => states.push(Object.assign({
      indeg: indeg.slice(), status: status.slice(), edges: edges.map(e => e.slice()),
      queue: queue.slice(), order,
      activePair: null, matchLen: 0, diffIdx: null,
      newEdge: null, relaxEdge: null, pulse: [], showBadges: true, done: false,
    }, o));

    const CMP_CAP = [
      'compare wrt and wrf. the first two chars wr match, then they split: t vs f.',
      'compare wrf and er. no shared prefix, they differ at the very first char: w vs e.',
      'compare er and ett. the first char e matches, then r vs t.',
      'compare ett and rftt. no shared prefix, they split at once: e vs r.',
    ];
    const EDGE_CAP = [
      'the first difference is t before f, so add the edge t -> f. indeg[f] rises to 1.',
      'w before e, so add the edge w -> e. indeg[e] rises to 1.',
      'r before t, so add the edge r -> t. indeg[t] rises to 1.',
      'e before r, so add the edge e -> r. only the FIRST diff is a constraint, later chars add nothing.',
    ];

    snap({ line: 2, showBadges: false,
      caption: 'five words, already sorted by the alien alphabet. only adjacent pairs reveal letter order.' });
    snap({ line: 7, showBadges: false,
      caption: 'the letters w e r t f each appear, so each is a node. no pair read yet, so every indegree is 0.' });

    for (let i = 0; i + 1 < WORDS.length; ++i) {
      const a = WORDS[i], b = WORDS[i + 1];
      let j = 0;
      while (j < a.length && j < b.length && a[j] === b[j]) ++j;
      const u = IDX[a[j]], v = IDX[b[j]];
      snap({ line: 12, activePair: [i, i + 1], matchLen: j, diffIdx: j, caption: CMP_CAP[i] });
      if (i === 0) {
        snap({ line: 13, activePair: [i, i + 1], matchLen: j, diffIdx: j,
          caption: 'guard the prefix trap first: if the later word were a prefix of the earlier, like ab after abc, there is no differing char and no order exists. not the case here.' });
      }
      edges.push([u, v]); ++indeg[v];
      snap({ line: 16, activePair: [i, i + 1], matchLen: j, diffIdx: j, newEdge: [u, v], pulse: [v], caption: EDGE_CAP[i] });
    }

    for (let c = 0; c < 5; ++c) {
      if (indeg[c] === 0) { queue.push(c); status[c] = 'ready'; }
    }
    snap({ line: 23, caption: 'sweep all five letters. only w has indegree 0, so it alone seeds the ready queue.' });

    const TAKE_CAP = [
      'take w off the front, append it to order. order is now "w".',
      'take e, append it. order is now "we".',
      'take r, append it. order is now "wer".',
      'take t, append it. order is now "wert".',
      'take f, the last ready letter. order is now "wertf". f has no outgoing edge, nothing to unlock.',
    ];
    const RELAX_CAP = [
      'w points to e. drop indeg[e] to 0, so e joins the ready queue.',
      'e points to r. drop indeg[r] to 0, so r is ready.',
      'r points to t. drop indeg[t] to 0, so t is ready.',
      't points to f. drop indeg[f] to 0, so f is ready.',
    ];

    while (queue.length > 0) {
      const c = queue.shift();
      status[c] = 'active';
      order += LET[c];
      snap({ line: 29, caption: TAKE_CAP[c] });
      status[c] = 'done';
      const outs = edges.filter(([f]) => f === c);
      if (outs.length === 0) continue;
      for (const [, t] of outs) {
        --indeg[t];
        if (indeg[t] === 0) { queue.push(t); status[t] = 'ready'; }
      }
      snap({ line: 31, relaxEdge: outs[0], pulse: outs.map(([, t]) => t), caption: RELAX_CAP[c] });
    }

    snap({ line: 26, caption: 'the ready queue is empty, so the while loop stops.' });
    snap({ line: 33, done: true,
      caption: 'order holds all five letters, so return "wertf". a leftover letter would mean a cycle, and we return the empty string.' });
    return states;
  }

  const NODE = 'font:600 19px ui-monospace,monospace';
  const CHR = 'font:600 16px ui-monospace,monospace';
  const BADGE = 'font:600 12px ui-monospace,monospace';
  const LBL = 'font:11px ui-monospace,monospace';
  const QV = 'font:600 16px ui-monospace,monospace';

  function nodeStyle(st) {
    if (st === 'done') return { stroke: 'var(--ok)', sw: 2.6, fill: 'color-mix(in srgb, var(--ok) 15%, transparent)', tcol: 'var(--ok)' };
    if (st === 'active') return { stroke: 'var(--accent)', sw: 3, fill: 'color-mix(in srgb, var(--accent) 16%, transparent)', tcol: 'var(--ink)' };
    if (st === 'ready') return { stroke: 'var(--accent)', sw: 2, fill: 'var(--panel)', tcol: 'var(--ink)' };
    return { stroke: 'var(--line)', sw: 1.5, fill: 'var(--panel)', tcol: 'var(--muted)' };
  }

  function render(s) {
    const W = 700, H = 450;
    const kids = [];

    // legend
    const leg = [['waiting', 'var(--muted)'], ['ready', 'var(--accent)'], ['taken', 'var(--ok)']];
    let lx = 14;
    leg.forEach(([t, col]) => {
      kids.push(svg('circle', { cx: lx + 7, cy: 18, r: 7, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 19, y: 22, style: LBL + ';fill:var(--muted)' }, t));
      lx += 36 + t.length * 6.6;
    });
    kids.push(svg('text', { x: W - 12, y: 22, 'text-anchor': 'end', style: LBL + ';fill:var(--muted)' }, 'badge = indegree'));

    // words panel (left): each char in its own cell, active pair boxed, first diff in accent
    kids.push(svg('text', { x: 20, y: 62, style: LBL + ';fill:var(--muted)' }, 'words (sorted)'));
    const CBW = 24, CBH = 28, ROWH = 34, WY0 = 78, WX0 = 20;
    WORDS.forEach((word, r) => {
      const y = WY0 + r * ROWH;
      const active = s.activePair && (r === s.activePair[0] || r === s.activePair[1]);
      [...word].forEach((ch, c) => {
        const x = WX0 + c * CBW;
        let stroke = 'var(--line)', tcol = active ? 'var(--ink)' : 'var(--muted)', fill = 'var(--panel)', sw = 1;
        if (active && s.diffIdx != null) {
          if (c === s.diffIdx) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 15%, transparent)'; sw = 2.4; }
          else if (c < s.matchLen) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; }
        }
        kids.push(svg('rect', { x, y, width: CBW - 4, height: CBH, rx: 5, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
        kids.push(svg('text', { x: x + (CBW - 4) / 2, y: y + CBH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CHR + ';fill:' + tcol }, ch));
      });
    });

    // graph label
    kids.push(svg('text', { x: 515, y: 60, 'text-anchor': 'middle', style: LBL + ';fill:var(--muted)' }, 'letter graph'));

    // directed edges built so far, with arrowheads
    s.edges.forEach(([f, t]) => {
      const hot = (s.newEdge && s.newEdge[0] === f && s.newEdge[1] === t) ||
        (s.relaxEdge && s.relaxEdge[0] === f && s.relaxEdge[1] === t);
      let col = 'var(--muted)', w = 1.8;
      if (hot) { col = 'var(--accent)'; w = 3; }
      else if (s.status[f] === 'done') { col = 'var(--ok)'; w = 2; }
      const [x1, y1] = POS[f], [x2, y2] = POS[t];
      const dx = x2 - x1, dy = y2 - y1, len = Math.hypot(dx, dy);
      const ux = dx / len, uy = dy / len;
      const sx = x1 + ux * R, sy = y1 + uy * R;
      const tipx = x2 - ux * R, tipy = y2 - uy * R;         // arrowhead tip at target boundary
      const backx = tipx - ux * 11, backy = tipy - uy * 11; // base of the arrowhead
      const px = -uy, py = ux;                              // perpendicular unit
      kids.push(svg('line', { x1: sx, y1: sy, x2: backx, y2: backy, style: 'stroke:' + col + ';stroke-width:' + w }));
      kids.push(svg('polygon', {
        points: tipx + ',' + tipy + ' ' + (backx + px * 5.5) + ',' + (backy + py * 5.5) + ' ' + (backx - px * 5.5) + ',' + (backy - py * 5.5),
        style: 'fill:' + col,
      }));
    });

    // nodes with letter + indegree badge
    POS.forEach(([x, y], i) => {
      const st = s.status[i];
      const ns = nodeStyle(st);
      kids.push(svg('circle', { cx: x, cy: y, r: R, style: 'fill:' + ns.fill + ';stroke:' + ns.stroke + ';stroke-width:' + ns.sw }));
      kids.push(svg('text', { x, y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NODE + ';fill:' + ns.tcol }, LET[i]));
      if (st === 'active') {
        kids.push(svg('text', { x, y: y + R + 15, 'text-anchor': 'middle', style: LBL + ';fill:var(--accent)' }, 'taking'));
      }
      if (s.showBadges) {
        const val = s.indeg[i];
        let bcol = 'var(--muted)';
        if (st === 'done') bcol = 'var(--ok)';
        else if (val === 0) bcol = 'var(--accent)';
        const pulsed = s.pulse.includes(i);
        const bx = x + R - 4, by = y - R + 4;
        kids.push(svg('circle', { cx: bx, cy: by, r: 11, style: 'fill:var(--panel);stroke:' + bcol + ';stroke-width:' + (pulsed ? 2.6 : 1.4) }));
        kids.push(svg('text', { x: bx, y: by, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: BADGE + ';fill:' + bcol }, val));
      }
    });

    // ready queue strip
    const QY = 356, QBW = 32, QBH = 30, QGAP = 8, QX0 = 96;
    kids.push(svg('text', { x: 20, y: QY + QBH / 2 + 5, style: LBL + ';fill:var(--muted)' }, 'ready'));
    if (s.queue.length === 0) {
      kids.push(svg('text', { x: QX0, y: QY + QBH / 2 + 5, style: QV + ';fill:var(--muted)' }, '(empty)'));
    } else {
      s.queue.forEach((c, k) => {
        const bx = QX0 + k * (QBW + QGAP);
        const front = k === 0;
        kids.push(svg('rect', { x: bx, y: QY, width: QBW, height: QBH, rx: 6, style: 'fill:var(--panel);stroke:var(--accent);stroke-width:' + (front ? 2.4 : 1.6) }));
        kids.push(svg('text', { x: bx + QBW / 2, y: QY + QBH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: QV + ';fill:var(--accent)' }, LET[c]));
      });
    }

    // order being built
    const OY = 404, OBW = 30, OBH = 30, OX0 = 96;
    kids.push(svg('text', { x: 20, y: OY + OBH / 2 + 5, style: LBL + ';fill:var(--muted)' }, 'order'));
    if (s.order.length === 0) {
      kids.push(svg('text', { x: OX0, y: OY + OBH / 2 + 5, style: QV + ';fill:var(--muted)' }, '(building)'));
    } else {
      [...s.order].forEach((ch, k) => {
        const bx = OX0 + k * (OBW + 6);
        const last = k === s.order.length - 1;
        const col = last && !s.done ? 'var(--accent)' : 'var(--ok)';
        kids.push(svg('rect', { x: bx, y: OY, width: OBW, height: OBH, rx: 6, style: 'fill:color-mix(in srgb, ' + col + ' 12%, transparent);stroke:' + col + ';stroke-width:1.8' }));
        kids.push(svg('text', { x: bx + OBW / 2, y: OY + OBH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: QV + ';fill:' + col }, ch));
      });
      if (s.done) {
        const endx = OX0 + s.order.length * (OBW + 6) + 8;
        kids.push(svg('text', { x: endx, y: OY + OBH / 2 + 5, style: LBL + ';fill:var(--ok)' }, '= answer'));
      }
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
