'use strict';

// Anchor scan for sub inside root. root has two value-4 nodes: the left one matches
// sub's value and left child but has no right child (structural fail), the right one
// matches top to bottom. Each candidate anchor is outlined --accent, failed anchors
// dim to --muted, the true anchor's lockstep same_tree walk settles to --ok. The sub
// pattern is drawn on the right; a dashed link pairs the two nodes being compared.
registerAnim('p28-subtree', (ctx) => {
  const VAL = 'font:600 16px ui-monospace,monospace';
  const NUL = 'font:italic 11px ui-monospace,monospace;fill:var(--muted)';
  const LEG = 'font:11px ui-monospace,monospace';
  const TAG = 'font:700 11px ui-monospace,monospace';

  // root tree: repeated values, so ids are distinct from vals
  const RT = {
    n3:  { val: 3, l: 'n4a', r: 'n4b' },
    n4a: { val: 4, l: 'n1a', r: null },
    n1a: { val: 1, l: null, r: null },
    n4b: { val: 4, l: 'n1b', r: 'n2b' },
    n1b: { val: 1, l: null, r: null },
    n2b: { val: 2, l: null, r: null },
  };
  const ST = {
    s4: { val: 4, l: 's1', r: 's2' },
    s1: { val: 1, l: null, r: null },
    s2: { val: 2, l: null, r: null },
  };

  // inorder index -> column, depth -> row
  function layout(tree, root, X0, XSTEP, Y0, YSTEP) {
    const pos = {};
    let col = 0;
    (function walk(id, depth) {
      if (id == null) return;
      walk(tree[id].l, depth + 1);
      pos[id] = { x: X0 + col * XSTEP, y: Y0 + depth * YSTEP };
      col += 1;
      walk(tree[id].r, depth + 1);
    })(root, 0);
    return pos;
  }

  // run the scan, snapshotting the chosen teaching steps
  function buildStates() {
    const states = [];
    let cand = null, cmp = null, matched = false;
    const okR = new Set(), okS = new Set(), fail = new Set();
    const push = (o) => states.push(Object.assign({
      cand, cmp: cmp ? { root: cmp.root, sub: cmp.sub } : null,
      okRoot: [...okR], okSub: [...okS], fail: [...fail], matched,
    }, o));

    push({ line: 14, caption: 'is_subtree scans root, trying sub as an anchor at each node.' });

    // ---- anchor node 3: fails fast on value ----
    cand = 'n3';
    push({ line: 15, caption: 'node 3 is not null, so test it as an anchor for sub.' });
    cmp = { root: 'n3', sub: 's4' };
    push({ line: 18, caption: "same_tree(node 3, sub): line up node 3 with sub's root 4." });
    push({ line: 7, caption: 'compare values: 3 differs from 4.' });
    push({ line: 8, caption: 'same_tree returns false at once, node 3 is not the anchor.' });
    fail.add('n3'); cand = null; cmp = null;
    push({ line: 21, caption: "no anchor here, recurse into node 3's left subtree." });

    // ---- anchor node 4 (left): value matches, structure fails ----
    cand = 'n4a';
    push({ line: 15, caption: 'node 4 on the left is not null, test it as an anchor.' });
    cmp = { root: 'n4a', sub: 's4' };
    push({ line: 18, caption: 'same_tree(node 4, sub): compare node 4 with sub root 4.' });
    push({ line: 7, caption: 'values match: 4 == 4, so check the shape below.' });
    okR.add('n4a'); okS.add('s4');
    cmp = { root: 'n1a', sub: 's1' };
    push({ line: 10, caption: 'left children: node 1 vs sub 1. 1 == 1, both leaves, left matches.' });
    okR.add('n1a'); okS.add('s1');
    cmp = { root: null, sub: 's2' };
    push({ line: 11, phase: 'mismatch', voidOf: 'n4a',
      caption: 'right children: sub needs a node 2, but node 4 has no right child.' });
    push({ line: 5, phase: 'mismatch', voidOf: 'n4a',
      caption: 'one side is null, the other is not, so same_tree returns false. a value hit was not enough.' });
    fail.add('n4a'); fail.add('n1a'); okR.clear(); okS.clear(); cand = null; cmp = null;
    push({ line: 22, caption: "anchor 4 fails, and node 1 below cannot match sub's 4 either, so recurse into node 3's right subtree." });

    // ---- anchor node 4 (right): true ----
    cand = 'n4b';
    push({ line: 15, caption: 'node 4 on the right is not null, test it as an anchor.' });
    cmp = { root: 'n4b', sub: 's4' };
    push({ line: 18, caption: 'same_tree(node 4, sub): compare node 4 with sub root 4.' });
    push({ line: 7, caption: 'values match: 4 == 4, check the shape below.' });
    okR.add('n4b'); okS.add('s4');
    cmp = { root: 'n1b', sub: 's1' };
    push({ line: 10, caption: 'left children match: 1 == 1, both leaves.' });
    okR.add('n1b'); okS.add('s1');
    cmp = { root: 'n2b', sub: 's2' };
    push({ line: 11, caption: 'right children match: 2 == 2, both leaves.' });
    okR.add('n2b'); okS.add('s2'); cmp = null;
    push({ line: 11, caption: 'left and right both returned true, so same_tree returns true.' });
    matched = true;
    push({ line: 19, caption: 'same_tree succeeded at node 4, so is_subtree returns true. sub is a subtree of root.' });

    return states;
  }

  function render(s) {
    const W = 730, H = 290, R = 20;
    const rp = layout(RT, 'n3', 44, 76, 66, 78);
    const sp = layout(ST, 's4', 548, 62, 104, 78);
    const cmp = s.cmp, matched = s.matched;
    const out = [];

    const rc = (id) => {
      if (matched && s.okRoot.includes(id)) return { c: 'var(--ok)', w: 3 };
      if (s.okRoot.includes(id)) return { c: 'var(--ok)', w: 2.6 };
      if (cmp && cmp.root === id) return { c: 'var(--accent)', w: 3 };
      if (s.cand === id) return { c: 'var(--accent)', w: 2.4 };
      if (s.fail.includes(id)) return { c: 'var(--muted)', w: 1.4, dim: true };
      return { c: 'var(--line)', w: 1.6 };
    };
    const sc = (id) => {
      if (matched && s.okSub.includes(id)) return { c: 'var(--ok)', w: 3 };
      if (s.okSub.includes(id)) return { c: 'var(--ok)', w: 2.6 };
      if (s.phase === 'mismatch' && cmp && cmp.sub === id) return { c: 'var(--bad)', w: 3 };
      if (cmp && cmp.sub === id) return { c: 'var(--accent)', w: 3 };
      return { c: 'var(--line)', w: 1.6 };
    };

    // legend
    const leg = [['comparing', 'var(--accent)'], ['matched', 'var(--ok)'], ['dead anchor', 'var(--muted)'], ['mismatch', 'var(--bad)']];
    let lx = 12;
    leg.forEach(([t, c]) => {
      out.push(svg('circle', { cx: lx, cy: 19, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 11, y: 23, style: LEG + ';fill:var(--muted)' }, t));
      lx += 148;
    });

    // sub region box + labels
    out.push(svg('rect', { x: 518, y: 74, width: 198, height: 150, rx: 8,
      style: 'fill:none;stroke:var(--line);stroke-width:1;stroke-dasharray:4 4' }));
    out.push(svg('text', { x: 528, y: 93, style: LEG + ';fill:var(--muted)' }, 'sub (pattern)'));
    out.push(svg('text', { x: 14, y: 52, style: LEG + ';fill:var(--muted)' }, 'root'));

    // cross-tree pairing link for the pair under comparison
    if (cmp && cmp.root && cmp.sub && rp[cmp.root] && sp[cmp.sub]) {
      out.push(svg('line', { x1: rp[cmp.root].x, y1: rp[cmp.root].y, x2: sp[cmp.sub].x, y2: sp[cmp.sub].y,
        style: 'stroke:var(--accent);stroke-width:1.3;stroke-dasharray:4 4;opacity:0.65' }));
    }

    // phantom null child at a structural mismatch, linked to the sub node it fails to match
    if (s.phase === 'mismatch' && s.voidOf && rp[s.voidOf]) {
      const p = rp[s.voidOf], vx = p.x + 42, vy = p.y + 62;
      if (cmp && cmp.sub && sp[cmp.sub]) {
        out.push(svg('line', { x1: vx, y1: vy, x2: sp[cmp.sub].x, y2: sp[cmp.sub].y,
          style: 'stroke:var(--bad);stroke-width:1.3;stroke-dasharray:4 4;opacity:0.7' }));
      }
      out.push(svg('line', { x1: p.x, y1: p.y, x2: vx, y2: vy, style: 'stroke:var(--bad);stroke-width:1.4;stroke-dasharray:3 3' }));
      out.push(svg('rect', { x: vx - 20, y: vy - 15, width: 40, height: 30, rx: 6,
        style: 'fill:var(--panel);stroke:var(--bad);stroke-width:1.4;stroke-dasharray:3 3' }));
      out.push(svg('text', { x: vx, y: vy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));
    }

    // edges, colored by the child's state
    const drawEdges = (tree, pos, colorFn) => {
      for (const id in tree) {
        if (!(id in pos)) continue;
        ['l', 'r'].forEach((side) => {
          const c = tree[id][side];
          if (c == null || !(c in pos)) return;
          const ci = colorFn(c);
          out.push(svg('line', { x1: pos[id].x, y1: pos[id].y, x2: pos[c].x, y2: pos[c].y,
            style: 'stroke:' + ci.c + ';stroke-width:' + Math.max(1.5, ci.w - 0.4) + (ci.dim ? ';opacity:0.5' : '') }));
        });
      }
    };
    drawEdges(RT, rp, rc);
    drawEdges(ST, sp, sc);

    // nodes
    const drawNodes = (tree, pos, colorFn) => {
      for (const id in pos) {
        const p = pos[id], ci = colorFn(id);
        const tcol = ci.c === 'var(--line)' ? 'var(--ink)' : ci.c;
        const op = ci.dim ? ';opacity:0.5' : '';
        out.push(svg('circle', { cx: p.x, cy: p.y, r: R, style: 'fill:var(--panel);stroke:' + ci.c + ';stroke-width:' + ci.w + op }));
        out.push(svg('text', { x: p.x, y: p.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol + op }, tree[id].val));
      }
    };
    drawNodes(RT, rp, rc);
    drawNodes(ST, sp, sc);

    // tag over the candidate anchor
    if (s.cand && rp[s.cand]) {
      const p = rp[s.cand];
      const done = matched && s.okRoot.includes(s.cand);
      out.push(svg('text', { x: p.x, y: p.y - 30, 'text-anchor': 'middle',
        style: TAG + ';fill:' + (done ? 'var(--ok)' : 'var(--accent)') }, done ? 'match' : 'anchor?'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
