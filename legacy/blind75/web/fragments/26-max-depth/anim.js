'use strict';

// Recursive max depth of [3,9,20,null,null,15,7]. Post-order DFS: depth values
// bubble up from the leaves as small badges. The node currently returning is drawn
// in --accent, resolved subtrees settle to --ok, and the root's final answer lands
// in --ok. Layout is a live inorder walk: x from inorder index, y from depth.
registerAnim('p26-depth', (ctx) => {
  const TREE = {
    3: { l: 9, r: 20 }, 9: { l: null, r: null }, 20: { l: 15, r: 7 },
    15: { l: null, r: null }, 7: { l: null, r: null },
  };
  const ROOT = 3;

  const VAL = 'font:600 17px ui-monospace,monospace';
  const BADGE = 'font:700 13px ui-monospace,monospace';
  const NUL = 'font:italic 11px ui-monospace,monospace;fill:var(--muted)';
  const LEG = 'font:11px ui-monospace,monospace';

  // run the recursion in post order, snapshotting one state per executed line
  function buildStates() {
    const states = [];
    const depth = {};              // resolved node -> its subtree depth
    let active = null, from = null, phase = null;
    const push = (o) => states.push(Object.assign(
      { depth: Object.assign({}, depth), active, from, phase }, o));

    // node 3
    active = 3; from = null;
    push({ phase: 'enter', line: 4, caption: 'max_depth(node 3): root is not null, so its depth is 1 plus its deeper subtree.' });

    // left of 3 -> node 9
    active = 9; from = 3;
    push({ phase: 'descendL', line: 7, caption: 'line 7: recurse into the left child, node 9, to measure the left subtree.' });
    from = null;
    push({ phase: 'enter', line: 4, caption: 'max_depth(node 9): not null, and both of its children are null.' });
    push({ phase: 'basenull', line: 5, caption: 'each null child hits the base case and returns 0. left = 0, right = 0.' });
    depth[9] = 1;
    push({ phase: 'ret', line: 9, caption: 'return 1 + max(0, 0) = 1. node 9 has depth 1.' });

    // right of 3 -> node 20
    active = 20; from = 3;
    push({ phase: 'descendR', line: 8, caption: 'back in node 3, line 8: recurse into the right child, node 20.' });
    from = null;
    push({ phase: 'enter', line: 4, caption: 'max_depth(node 20): not null.' });

    // left of 20 -> node 15
    active = 15; from = 20;
    push({ phase: 'descendL', line: 7, caption: "line 7: recurse into node 20's left child, node 15." });
    from = null;
    push({ phase: 'enter', line: 4, caption: 'max_depth(node 15): not null, a leaf.' });
    depth[15] = 1;
    push({ phase: 'ret', line: 9, caption: 'both null children return 0, so node 15 returns 1 + max(0, 0) = 1.' });

    // right of 20 -> node 7
    active = 7; from = 20;
    push({ phase: 'descendR', line: 8, caption: "line 8: recurse into node 20's right child, node 7." });
    from = null;
    push({ phase: 'enter', line: 4, caption: 'max_depth(node 7): a leaf as well.' });
    depth[7] = 1;
    push({ phase: 'ret', line: 9, caption: 'node 7 also returns 1. depth 1.' });

    // node 20 returns
    active = 20;
    depth[20] = 2;
    push({ phase: 'ret', line: 9, caption: 'node 20: 1 + max(left 1, right 1) = 2. its subtree is two deep.' });

    // node 3 returns, final answer
    active = 3;
    depth[3] = 3;
    push({ phase: 'final', line: 9, caption: 'node 3: 1 + max(left 1, right 2) = 3. the maximum depth is 3.' });

    return states;
  }

  function render(s) {
    const W = 640, H = 300, R = 22;
    const X0 = 70, XSTEP = 125, Y0 = 64, YSTEP = 80;
    const depth = s.depth || {};
    const out = [];

    // layout: inorder index -> column, tree depth -> row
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
    const leg = [['returning', 'var(--accent)'], ['depth found', 'var(--ok)'], ['null = 0', 'var(--muted)']];
    let lx = 14;
    leg.forEach(([txt, c]) => {
      out.push(svg('circle', { cx: lx, cy: 20, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 12, y: 24, style: LEG + ';fill:var(--muted)' }, txt));
      lx += 150;
    });

    // edges parent -> child, under the nodes
    for (const id in TREE) {
      if (!(id in pos)) continue;
      const p = Number(id);
      ['l', 'r'].forEach((side) => {
        const c = TREE[id][side];
        if (c == null || !(c in pos)) return;
        let col2 = 'var(--line)', w = 1.6;
        if (c in depth) { col2 = 'var(--ok)'; w = 2.6; }
        else if ((s.phase === 'descendL' || s.phase === 'descendR') && s.active === c && s.from === p) { col2 = 'var(--accent)'; w = 3; }
        out.push(svg('line', { x1: pos[id].x, y1: pos[id].y, x2: pos[c].x, y2: pos[c].y, style: 'stroke:' + col2 + ';stroke-width:' + w }));
      });
    }

    // base case: the two null children the active leaf falls into, each returning 0
    if (s.phase === 'basenull' && s.active != null && s.active in pos) {
      const p = pos[s.active];
      [-1, 1].forEach((dir) => {
        const sx = p.x + dir * 36, sy = p.y + 52;
        out.push(svg('line', { x1: p.x, y1: p.y, x2: sx, y2: sy, style: 'stroke:var(--line);stroke-width:1.4;stroke-dasharray:3 3' }));
        out.push(svg('rect', { x: sx - 17, y: sy - 11, width: 34, height: 22, rx: 5, style: 'fill:none;stroke:var(--line);stroke-width:1.2;stroke-dasharray:3 3' }));
        out.push(svg('text', { x: sx, y: sy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));
        out.push(svg('circle', { cx: sx + 24, cy: sy - 13, r: 10, style: 'fill:var(--panel);stroke:var(--muted);stroke-width:2' }));
        out.push(svg('text', { x: sx + 24, y: sy - 13, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: BADGE + ';fill:var(--muted)' }, '0'));
      });
    }

    // nodes on top
    for (const id in pos) {
      const p = pos[id], nid = Number(id);
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.6;
      if (s.phase === 'final' && nid === ROOT) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 3; }
      else if (s.active === nid) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 3; }
      else if (nid in depth) { stroke = 'var(--ok)'; tcol = 'var(--ink)'; w = 2; }
      out.push(svg('circle', { cx: p.x, cy: p.y, r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: p.x, y: p.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, nid));
    }

    // depth badges bubbling up, at the top-right of each resolved node
    for (const id in depth) {
      if (!(id in pos)) continue;
      const p = pos[id], nid = Number(id);
      const isRoot = s.phase === 'final' && nid === ROOT;
      const justRet = s.active === nid && s.phase === 'ret' && !isRoot;
      const c = justRet ? 'var(--accent)' : 'var(--ok)';
      const bx = p.x + R - 2, by = p.y - R + 2;
      out.push(svg('circle', { cx: bx, cy: by, r: isRoot ? 13 : 11, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:' + (justRet || isRoot ? 3 : 2) }));
      out.push(svg('text', { x: bx, y: by, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: BADGE + ';fill:' + c }, depth[id]));
    }

    // final answer banner
    if (s.phase === 'final') {
      out.push(svg('text', { x: W / 2, y: H - 12, 'text-anchor': 'middle', style: 'font:600 13px ui-monospace,monospace;fill:var(--ok)' }, 'max depth = ' + depth[ROOT]));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
