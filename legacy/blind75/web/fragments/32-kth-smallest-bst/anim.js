'use strict';

// Inorder countdown on [5,3,6,2,4,null,null,1], k = 3. Inorder emits 1,2,3,4,5,6,
// so the walk dives down the left spine, and the k badge ticks 3 -> 2 -> 1 -> 0 as
// each value is visited. At k = 0 node 3 freezes in --ok and the recursion
// short-circuits: nodes 4, 5, 6 are never visited. Line sync tracks the state.
registerAnim('p32-inorder', (ctx) => {
  const TREE = {
    5: { l: 3, r: 6 },
    3: { l: 2, r: 4 },
    6: { l: null, r: null },
    2: { l: 1, r: null },
    4: { l: null, r: null },
    1: { l: null, r: null },
  };
  const ROOT = 5;

  const VAL = 'font:600 17px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const LAB = 'font:600 11px ui-monospace,monospace';
  const BADGE = 'font:700 15px ui-monospace,monospace';

  // walk the recursion in execution order, one snapshot per displayed line
  function buildStates() {
    const states = [];
    let k = 3;
    let active = null;
    let answerId = null, answer = null;
    const visited = [];
    const skipped = [];
    const push = (o) => states.push(Object.assign({
      k, active, answerId, answer,
      visited: visited.slice(), skipped: skipped.slice(),
    }, o));

    push({ line: 19, caption: 'The answer starts at 0. Inorder visits values in sorted order and ticks k down to it.' });
    active = 5;
    push({ line: 20, caption: 'Call inorder(root 5, k = 3). The walk dives left first, toward the smallest value.' });
    active = 3;
    push({ line: 7, caption: 'At node 5, recurse left to node 3. Everything larger waits its turn.' });
    active = 2;
    push({ line: 7, caption: 'At node 3, recurse left to node 2.' });
    active = 1;
    push({ line: 7, caption: 'At node 2, recurse left to node 1, the leftmost node, so the smallest value.' });
    push({ line: 5, caption: 'Left of node 1 is null. The base case returns, nothing sits below 1.' });
    push({ line: 8, caption: 'Back at node 1, k is 3, not 0, so no answer is pending. Keep going.' });
    visited.push(1); k = 2;
    push({ line: 11, caption: 'Visit node 1 in sorted order. Tick k, 3 to 2.' });
    push({ line: 12, caption: 'With k at 2, not 0, node 1 is not the kth. Its right child is null, unwind.' });
    active = 2;
    push({ line: 8, caption: 'Unwind to node 2, k is 2, not 0.' });
    visited.push(2); k = 1;
    push({ line: 11, caption: 'Visit node 2. Tick k, 2 to 1.' });
    push({ line: 12, caption: 'With k at 1, not 0, node 2 is not the kth. Its right child is null, unwind.' });
    active = 3;
    push({ line: 8, caption: 'Unwind to node 3, k is 1, not 0.' });
    k = 0;
    push({ line: 11, caption: 'Visit node 3. Tick k, 1 to 0.' });
    push({ line: 12, caption: 'With k at 0, node 3 is the kth smallest value.' });
    answerId = 3; answer = 3; active = null;
    push({ line: 13, caption: 'Set answer = node 3 value = 3. Freeze it.' });
    skipped.push(4);
    push({ line: 14, caption: 'Return at once. Node 3 never recurses right, so node 4 is skipped.' });
    active = 5;
    push({ line: 8, caption: 'Unwind to node 5, k is 0, the found flag, so this guard fires.' });
    active = null; skipped.push(5); skipped.push(6);
    push({ line: 9, caption: 'Return immediately. Node 5 and node 6 are never visited. That is the O(h + k) short-circuit.' });
    push({ line: 21, caption: 'Back in kth_smallest, return answer = 3.' });
    return states;
  }

  function render(s) {
    const W = 628, H = 348, R = 22;
    const X0 = 62, XSTEP = 100, Y0 = 84, YSTEP = 72;
    const out = [];
    const visited = new Set(s.visited || []);
    const skipped = new Set(s.skipped || []);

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
    const leg = [['visiting', 'var(--accent)'], ['visited', 'var(--muted)'], ['kth found', 'var(--ok)']];
    let lx = 14;
    leg.forEach(([txt, c]) => {
      out.push(svg('circle', { cx: lx, cy: 20, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 12, y: 24, style: LEG + ';fill:var(--muted)' }, txt));
      lx += 118;
    });

    // k countdown badge, top-right, the star of the walk
    const found = s.k === 0;
    const kcol = found ? 'var(--ok)' : 'var(--accent)';
    const bw = 180, bx = W - bw - 16, by = 8, bh = 34;
    out.push(svg('rect', { x: bx, y: by, width: bw, height: bh, rx: 9, style: 'fill:var(--panel);stroke:' + kcol + ';stroke-width:2.4' }));
    const kText = found ? 'k = 0, found' : 'k = ' + s.k;
    out.push(svg('text', { x: bx + bw / 2, y: by + bh / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: BADGE + ';fill:' + kcol }, kText));

    // edges parent -> child, drawn under the nodes
    for (const idStr in TREE) {
      const p = Number(idStr);
      if (!(p in pos)) continue;
      ['l', 'r'].forEach((side) => {
        const c = TREE[p][side];
        if (c == null || !(c in pos)) return;
        let col2 = 'var(--line)', w = 1.6, op = 1;
        if (c === s.answerId) { col2 = 'var(--ok)'; w = 3; }
        else if (skipped.has(c)) { op = 0.35; }
        else if (c === s.active) { col2 = 'var(--accent)'; w = 3; }
        else if (visited.has(c)) { col2 = 'var(--muted)'; w = 2.2; }
        out.push(svg('line', { x1: pos[p].x, y1: pos[p].y, x2: pos[c].x, y2: pos[c].y, style: 'stroke:' + col2 + ';stroke-width:' + w + ';opacity:' + op }));
      });
    }

    // nodes on top: answer > active > visited > skipped > default
    for (const idStr in pos) {
      const id = Number(idStr), p = pos[id];
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.8, op = 1;
      if (id === s.answerId) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 3.2; }
      else if (id === s.active) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 3; }
      else if (visited.has(id)) { stroke = 'var(--muted)'; tcol = 'var(--muted)'; w = 2.2; }
      else if (skipped.has(id)) { tcol = 'var(--muted)'; op = 0.35; }
      out.push(svg('circle', { cx: p.x, cy: p.y, r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w + ';opacity:' + op }));
      out.push(svg('text', { x: p.x, y: p.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol + ';opacity:' + op }, id));
    }

    // crown the frozen answer node
    if (s.answerId != null && s.answerId in pos) {
      const p = pos[s.answerId];
      out.push(svg('text', { x: p.x, y: p.y - R - 8, 'text-anchor': 'middle', style: LAB + ';fill:var(--ok)' }, 'kth smallest'));
    }
    // mark the short-circuited nodes
    skipped.forEach((id) => {
      if (!(id in pos)) return;
      const p = pos[id];
      out.push(svg('text', { x: p.x, y: p.y + R + 15, 'text-anchor': 'middle', style: LEG + ';fill:var(--muted);opacity:0.7' }, 'skipped'));
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
