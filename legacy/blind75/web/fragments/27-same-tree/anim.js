'use strict';

// Parallel DFS over two trees. The current pair is joined by a dashed comparison
// edge (--accent) routed up over a top rail; matched pairs settle to --ok, and a
// value mismatch flashes --bad and short-circuits. Two inputs run back to back:
// identical trees returning true, then a right-leaf mismatch returning false.
// Layout is the usual inorder walk: x from inorder index, y from depth.
registerAnim('p27-same', (ctx) => {
  const TREES = {
    A: {
      p: { P1: { v: 1, l: 'P2', r: 'P3' }, P2: { v: 2, l: null, r: null }, P3: { v: 3, l: null, r: null } },
      q: { Q1: { v: 1, l: 'Q2', r: 'Q3' }, Q2: { v: 2, l: null, r: null }, Q3: { v: 3, l: null, r: null } },
    },
    B: {
      p: { P1: { v: 1, l: 'P2', r: 'P3' }, P2: { v: 2, l: null, r: null }, P3: { v: 3, l: null, r: null } },
      q: { Q1: { v: 1, l: 'Q2', r: 'Q3' }, Q2: { v: 2, l: null, r: null }, Q3: { v: 4, l: null, r: null } },
    },
  };
  const PROOT = 'P1', QROOT = 'Q1';

  const R = 24, XSTEP = 68, Y0 = 126, YSTEP = 68;
  const PX0 = 64, QX0 = 416, RAIL = 70, W = 700, H = 350;

  const VAL = 'font:600 17px ui-monospace,monospace';
  const NUL = 'font:italic 11px ui-monospace,monospace;fill:var(--muted)';
  const LEG = 'font:11px ui-monospace,monospace';
  const TREELAB = 'font:600 12px ui-monospace,monospace;fill:var(--muted)';

  const isBad = (ph) => ph === 'mismatch' || ph === 'result-bad';
  const isOk = (ph) => ph === 'settle' || ph === 'result-ok';
  const edgeColor = (ph) => isBad(ph) ? 'var(--bad)' : isOk(ph) ? 'var(--ok)' : 'var(--accent)';
  const edgeLabel = (ph) => isBad(ph) ? '≠' : isOk(ph) ? '=' : '?';

  // inorder index -> column x, depth -> row y, per tree band
  function layout(input) {
    const t = TREES[input], pos = {};
    const place = (tree, root, x0) => {
      let col = 0;
      (function walk(key, depth) {
        if (key == null) return;
        const nd = tree[key];
        walk(nd.l, depth + 1);
        pos[key] = { x: x0 + col * XSTEP, y: Y0 + depth * YSTEP, v: nd.v };
        col += 1;
        walk(nd.r, depth + 1);
      })(root, 0);
    };
    place(t.p, PROOT, PX0);
    place(t.q, QROOT, QX0);
    return pos;
  }

  // one snapshot per executed line of the displayed snippet
  function buildStates() {
    const states = [];
    let input = 'A', status = {}, pk = null, qk = null, phase = 'chk';
    const push = (o) => states.push(Object.assign(
      { input, status: Object.assign({}, status), pk, qk, phase }, o));

    // ---- INPUT A: identical trees, returns true ----
    input = 'A'; status = {}; pk = 'P1'; qk = 'Q1'; phase = 'chk';
    push({ line: 4, caption: 'is_same(1, 1): are both nodes null? no, both roots exist, so skip the true branch.' });
    push({ line: 7, caption: 'is exactly one of them null? no, both are real nodes, keep going.' });
    push({ line: 10, caption: 'compare values: 1 == 1, equal. now descend into the children.' });

    pk = 'P2'; qk = 'Q2';
    push({ line: 13, caption: 'recurse left: line up the two left children, node 2 and node 2.' });
    push({ line: 10, caption: 'node 2 vs node 2: neither is null, values 2 == 2 equal.' });
    phase = 'bothnull';
    push({ line: 4, caption: "node 2's children are null on both sides, so is_same(null, null) hits the true branch." });
    phase = 'settle';
    push({ line: 5, caption: "each null pair returns true, so both of node 2's subtrees match." });
    status.P2 = 'ok'; status.Q2 = 'ok';
    push({ line: 13, caption: 'node 2 had equal values and both subtrees true, so node 2 matches. settle it.' });

    pk = 'P3'; qk = 'Q3'; phase = 'chk';
    push({ line: 14, caption: 'back at the root, recurse right: compare node 3 and node 3.' });
    push({ line: 10, caption: 'node 3 vs node 3: values 3 == 3 equal.' });
    phase = 'settle'; status.P3 = 'ok'; status.Q3 = 'ok';
    push({ line: 5, caption: "node 3's children are null on both sides too, they return true, so node 3 matches." });

    phase = 'result-ok'; status.P1 = 'ok'; status.Q1 = 'ok';
    push({ line: 13, caption: 'the root matched and both subtrees returned true, so is_same returns true. identical trees.' });

    // ---- INPUT B: right leaf differs, returns false ----
    input = 'B'; status = {}; pk = 'P1'; qk = 'Q1'; phase = 'chk';
    push({ line: 4, caption: 'new pair of trees. is_same(1, 1): both roots exist, skip the true branch.' });
    push({ line: 10, caption: 'values 1 == 1 equal, recurse into the children.' });

    pk = 'P2'; qk = 'Q2';
    push({ line: 13, caption: 'left children first: node 2 vs node 2, equal, leaves line up.' });
    phase = 'settle'; status.P2 = 'ok'; status.Q2 = 'ok';
    push({ line: 5, caption: 'node 2 matches on both trees, its null children return true. settle it.' });

    pk = 'P3'; qk = 'Q3'; phase = 'chk';
    push({ line: 14, caption: 'now the right children: node 3 on tree p, node 4 on tree q.' });
    phase = 'mismatch';
    push({ line: 10, caption: 'compare values: 3 != 4, the values disagree.' });
    status.P3 = 'bad'; status.Q3 = 'bad';
    push({ line: 11, caption: 'take the false branch and return. this pair flashes red, the trees differ here.' });
    phase = 'result-bad';
    push({ line: 13, caption: "the right subtree came back false, so the root's && is false and is_same returns false. not the same." });

    return states;
  }

  function render(s) {
    const pos = layout(s.input);
    const tree = TREES[s.input];
    const out = [];

    // legend
    const leg = [['comparing', 'var(--accent)'], ['matched', 'var(--ok)'], ['differs', 'var(--bad)']];
    let lx = 16;
    leg.forEach(([txt, c]) => {
      out.push(svg('circle', { cx: lx, cy: 18, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 12, y: 22, style: LEG + ';fill:var(--muted)' }, txt));
      lx += 150;
    });

    // tree labels centered over each band
    out.push(svg('text', { x: PX0 + XSTEP, y: 48, 'text-anchor': 'middle', style: TREELAB }, 'tree p'));
    out.push(svg('text', { x: QX0 + XSTEP, y: 48, 'text-anchor': 'middle', style: TREELAB }, 'tree q'));

    // parent -> child edges, under the nodes
    [tree.p, tree.q].forEach((sub) => {
      for (const key in sub) {
        ['l', 'r'].forEach((side) => {
          const c = sub[key][side];
          if (c == null || !(c in pos)) return;
          let col = 'var(--line)', w = 1.7;
          if (s.status[c] === 'ok') { col = 'var(--ok)'; w = 2.6; }
          else if (s.status[c] === 'bad') { col = 'var(--bad)'; w = 2.6; }
          out.push(svg('line', { x1: pos[key].x, y1: pos[key].y, x2: pos[c].x, y2: pos[c].y, style: 'stroke:' + col + ';stroke-width:' + w }));
        });
      }
    });

    // base case: the active leaf pair's null children, each returning true
    if (s.phase === 'bothnull') {
      [s.pk, s.qk].forEach((key) => {
        const P = pos[key];
        if (!P) return;
        [-1, 1].forEach((dir) => {
          const sx = P.x + dir * 30, sy = P.y + 54;
          out.push(svg('line', { x1: P.x, y1: P.y + R - 4, x2: sx, y2: sy - 10, style: 'stroke:var(--line);stroke-width:1.3;stroke-dasharray:3 3' }));
          out.push(svg('rect', { x: sx - 16, y: sy - 11, width: 32, height: 22, rx: 5, style: 'fill:none;stroke:var(--line);stroke-width:1.2;stroke-dasharray:3 3' }));
          out.push(svg('text', { x: sx, y: sy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));
        });
      });
    }

    // comparison edge for the current pair: up to the rail, across, back down
    const cp = pos[s.pk], cq = pos[s.qk];
    if (cp && cq) {
      const col = edgeColor(s.phase);
      const d = 'M ' + cp.x + ' ' + (cp.y - R) + ' L ' + cp.x + ' ' + RAIL +
        ' L ' + cq.x + ' ' + RAIL + ' L ' + cq.x + ' ' + (cq.y - R);
      out.push(svg('path', { d, style: 'fill:none;stroke:' + col + ';stroke-width:2.4;stroke-dasharray:5 4' }));
      const mx = (cp.x + cq.x) / 2;
      out.push(svg('rect', { x: mx - 15, y: RAIL - 12, width: 30, height: 24, rx: 6, style: 'fill:var(--panel);stroke:' + col + ';stroke-width:2' }));
      out.push(svg('text', { x: mx, y: RAIL, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: 'font:700 15px ui-monospace,monospace;fill:' + col }, edgeLabel(s.phase)));
    }

    // nodes on top
    for (const key in pos) {
      const P = pos[key];
      const st = s.status[key];
      const active = key === s.pk || key === s.qk;
      let col = 'var(--line)', tcol = 'var(--ink)', w = 1.8;
      if (st === 'ok') { col = 'var(--ok)'; w = 2.6; }
      else if (st === 'bad') { col = 'var(--bad)'; tcol = 'var(--bad)'; w = 3; }
      else if (active && isBad(s.phase)) { col = 'var(--bad)'; tcol = 'var(--bad)'; w = 3; }
      else if (active) { col = 'var(--accent)'; tcol = 'var(--accent)'; w = 3; }
      out.push(svg('circle', { cx: P.x, cy: P.y, r: R, style: 'fill:var(--panel);stroke:' + col + ';stroke-width:' + w }));
      out.push(svg('text', { x: P.x, y: P.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, P.v));
    }

    // result banner
    if (s.phase === 'result-ok') {
      out.push(svg('text', { x: W / 2, y: H - 16, 'text-anchor': 'middle', style: 'font:600 14px ui-monospace,monospace;fill:var(--ok)' }, 'same tree  =>  true'));
    } else if (s.phase === 'result-bad') {
      out.push(svg('text', { x: W / 2, y: H - 16, 'text-anchor': 'middle', style: 'font:600 14px ui-monospace,monospace;fill:var(--bad)' }, 'not the same  =>  false'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
