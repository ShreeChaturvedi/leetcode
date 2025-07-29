'use strict';

// Level-order BFS of [3,9,20,null,null,15,7]. The tree sits on top (x from inorder
// index, y from depth). The queue is a horizontal strip below it: the frozen level
// shows as an --accent band, children pushed mid-drain sit in a faded --next band,
// and finished rows pile up as --ok pills. The whole point: q.size() is read ONCE
// per level, so a node's children always land in the next round, never this one.
registerAnim('p30-bfs', (ctx) => {
  const TREE = {
    3: { l: 9, r: 20 }, 9: { l: null, r: null }, 20: { l: 15, r: 7 },
    15: { l: null, r: null }, 7: { l: null, r: null },
  };
  const ROOT = 3;

  const VAL = 'font:600 17px ui-monospace,monospace';
  const QVAL = 'font:600 16px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const LAB = 'font:600 11px ui-monospace,monospace';
  const BADGE = 'font:700 12px ui-monospace,monospace';
  const PILL = 'font:600 15px ui-monospace,monospace';
  const NUL = 'font:italic 12px ui-monospace,monospace';

  // run the real algorithm, one snapshot per executed line
  function buildStates() {
    const states = [];
    let q = [];
    let rows = [];
    let row = [];
    let level = null;
    let curCount = 0;          // front items still owed to the frozen level
    let active = null;
    let pushed = null;
    const emitted = new Set(); // ids whose value is already written into some row
    const snap = (o) => states.push(Object.assign({
      q: q.slice(), rows: rows.map((r) => r.slice()), row: row.slice(),
      level, curCount, active, pushed, emitted: [...emitted],
    }, o));

    snap({ line: 4, phase: 'init',
      caption: 'rows collects one value list per level. it starts empty.' });
    snap({ line: 5, phase: 'init',
      caption: 'root is node 3, not null, so there is at least one level to visit.' });
    q.push(ROOT);
    snap({ line: 9, phase: 'seed',
      caption: 'seed the queue with the root, node 3. the walk starts here.' });

    while (q.length > 0) {
      level = q.length;
      curCount = level;
      row = [];
      pushed = null;
      snap({ line: 11, phase: 'freeze',
        caption: 'freeze level = q.size() = ' + level + '. read once, so children pushed mid-loop join the next round, not this one.' });

      for (let i = 0; i < level; ++i) {
        active = q[0];
        pushed = null;
        q = q.slice(1);
        curCount -= 1;
        row.push(active);
        emitted.add(active);
        snap({ line: 16, phase: 'consume',
          caption: 'q.front() is node ' + active + '. q.pop() removes it, and row.push_back records ' + active + '.' });

        const kids = TREE[active];
        if (kids.l == null && kids.r == null) {
          pushed = null;
          snap({ line: 17, phase: 'leaf',
            caption: 'node ' + active + ' is a leaf. both child pointers are null, so the guards push nothing.' });
        } else {
          if (kids.l != null) {
            q.push(kids.l);
            pushed = kids.l;
            snap({ line: 17, phase: 'push',
              caption: 'node ' + active + ' has a left child ' + kids.l + '. the guard passes, push it to the back of the queue.' });
          }
          if (kids.r != null) {
            q.push(kids.r);
            pushed = kids.r;
            snap({ line: 18, phase: 'push',
              caption: 'node ' + active + ' has a right child ' + kids.r + '. push it after the left child.' });
          }
        }
      }

      const done = row.slice();
      rows.push(done);
      row = [];
      active = null;
      pushed = null;
      snap({ line: 20, phase: 'commit',
        caption: 'the frozen count is spent, the level is drained. append the finished row [' + done.join(', ') + '] to rows.' });
    }

    level = null;
    curCount = 0;
    snap({ line: 10, phase: 'empty',
      caption: 'the queue is empty, so the while condition fails. every level has been visited.' });
    snap({ line: 22, phase: 'return',
      caption: 'return rows = [[3], [9, 20], [15, 7]], one list per level top to bottom.' });
    return states;
  }

  function render(s) {
    const W = 660, H = 356, R = 21;
    const X0 = 64, XSTEP = 118, Y0 = 52, YSTEP = 68;
    const out = [];
    const emitted = new Set(s.emitted || []);
    const inQ = new Set(s.q || []);

    // layout: x from inorder index, y from tree depth
    const pos = {};
    let col = 0;
    (function walk(id, d) {
      if (id == null) return;
      walk(TREE[id].l, d + 1);
      pos[id] = { x: X0 + col * XSTEP, y: Y0 + d * YSTEP };
      col += 1;
      walk(TREE[id].r, d + 1);
    })(ROOT, 0);

    // legend
    const leg = [['unvisited', 'var(--line)'], ['in queue', 'var(--muted)'], ['visiting', 'var(--accent)'], ['emitted', 'var(--ok)']];
    let lx = 14;
    leg.forEach(([txt, c]) => {
      out.push(svg('circle', { cx: lx, cy: 16, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 12, y: 20, style: LEG + ';fill:var(--muted)' }, txt));
      lx += 118;
    });

    // tree edges parent -> child, under the nodes
    for (const idStr in TREE) {
      const p = Number(idStr);
      if (!(p in pos)) continue;
      ['l', 'r'].forEach((side) => {
        const c = TREE[p][side];
        if (c == null || !(c in pos)) return;
        let col2 = 'var(--line)', w = 1.6;
        if (s.pushed === c) { col2 = 'var(--accent)'; w = 3; }
        else if (emitted.has(c)) { col2 = 'var(--ok)'; w = 2.4; }
        else if (inQ.has(c)) { col2 = 'var(--muted)'; w = 2; }
        out.push(svg('line', { x1: pos[p].x, y1: pos[p].y, x2: pos[c].x, y2: pos[c].y, style: 'stroke:' + col2 + ';stroke-width:' + w }));
      });
    }

    // tree nodes on top
    for (const idStr in pos) {
      const id = Number(idStr), p = pos[id];
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.6;
      if (s.active === id) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 3; }
      else if (emitted.has(id)) { stroke = 'var(--ok)'; tcol = 'var(--ink)'; w = 2.4; }
      else if (inQ.has(id)) { stroke = 'var(--muted)'; tcol = 'var(--ink)'; w = 2; }
      out.push(svg('circle', { cx: p.x, cy: p.y, r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: p.x, y: p.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, id));
    }

    // ---- queue strip ----
    const qy = 238, cellH = 32, cellW = 42, gap = 7, xQ = 104;
    const cy = qy + cellH / 2;
    out.push(svg('text', { x: 14, y: cy, 'dominant-baseline': 'central', style: LAB + ';fill:var(--muted)' }, 'queue'));

    // frozen-level readout, above the strip, during a round
    const inRound = s.level != null && (s.phase === 'freeze' || s.phase === 'consume' || s.phase === 'push' || s.phase === 'leaf');
    if (inRound) {
      out.push(svg('text', { x: xQ, y: qy - 12, style: BADGE + ';fill:var(--accent)' }, 'frozen level size = ' + s.level));
    }

    const qlist = s.q || [];
    if (qlist.length === 0) {
      out.push(svg('text', { x: xQ + 4, y: cy, 'dominant-baseline': 'central', style: NUL + ';fill:var(--muted)' }, 'empty'));
    }
    qlist.forEach((id, idx) => {
      const cx = xQ + idx * (cellW + gap);
      const current = idx < (s.curCount || 0);   // owed to the frozen level
      const stroke = current ? 'var(--accent)' : 'var(--muted)';
      const tcol = current ? 'var(--accent)' : 'var(--ink)';
      out.push(svg('rect', { x: cx, y: qy, width: cellW, height: cellH, rx: 6, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (current ? 2.4 : 1.6) }));
      out.push(svg('text', { x: cx + cellW / 2, y: cy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: QVAL + ';fill:' + tcol }, id));
    });

    // band bracket under the cells still owed to this level
    if (s.level != null && (s.curCount || 0) > 0) {
      const bandW = s.curCount * cellW + (s.curCount - 1) * gap;
      const by = qy + cellH + 7;
      out.push(svg('line', { x1: xQ, y1: by, x2: xQ + bandW, y2: by, style: 'stroke:var(--accent);stroke-width:2' }));
      out.push(svg('line', { x1: xQ, y1: by - 4, x2: xQ, y2: by, style: 'stroke:var(--accent);stroke-width:2' }));
      out.push(svg('line', { x1: xQ + bandW, y1: by - 4, x2: xQ + bandW, y2: by, style: 'stroke:var(--accent);stroke-width:2' }));
      out.push(svg('text', { x: xQ + bandW / 2, y: by + 14, 'text-anchor': 'middle', style: LEG + ';fill:var(--accent)' }, 'this level'));
    }

    // ---- emitted rows ----
    const ry = 314, pillH = 30;
    out.push(svg('text', { x: 14, y: ry + pillH / 2, 'dominant-baseline': 'central', style: LAB + ';fill:var(--muted)' }, 'rows'));
    let rx = 104;
    const drawPill = (vals, color, dashed) => {
      const label = '[' + vals.join(', ') + ']';
      const wpx = 18 + label.length * 9;
      out.push(svg('rect', { x: rx, y: ry, width: wpx, height: pillH, rx: 7, style: 'fill:var(--panel);stroke:' + color + ';stroke-width:2' + (dashed ? ';stroke-dasharray:4 3' : '') }));
      out.push(svg('text', { x: rx + wpx / 2, y: ry + pillH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: PILL + ';fill:' + color }, label));
      rx += wpx + 10;
    };
    (s.rows || []).forEach((r) => drawPill(r, 'var(--ok)', false));
    if ((s.row || []).length) drawPill(s.row, 'var(--accent)', true);   // level in progress
    if (!(s.rows || []).length && !(s.row || []).length) {
      out.push(svg('text', { x: 108, y: ry + pillH / 2, 'dominant-baseline': 'central', style: NUL + ';fill:var(--muted)' }, 'empty'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
