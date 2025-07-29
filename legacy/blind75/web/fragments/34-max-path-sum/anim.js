'use strict';

// Gain DFS for Binary Tree Maximum Path Sum on a tree that carries negatives.
// Post-order: each node returns its best single-arm gain (negative arms clamped
// to 0), while a global best tracks the largest sum bending through any one node
// using both arms. Layout is a live inorder walk: x from inorder index, y from
// depth. Every state is line-synced to the displayed snippet.
registerAnim('p34-gain', (ctx) => {
  const TREE = {
    '-10': { l: -4, r: 20 },
    '-4': { l: null, r: null },
    '20': { l: 15, r: 7 },
    '15': { l: -6, r: null },
    '7': { l: null, r: null },
    '-6': { l: null, r: null },
  };
  const ROOT = -10;
  const PATH_EDGES = { '20|15': 1, '20|7': 1 };   // the answer path 15 -> 20 -> 7

  const VAL = 'font:600 16px ui-monospace,monospace';
  const BADGE = 'font:700 12px ui-monospace,monospace';
  const PILL = 'font:600 11.5px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const BEST = 'font:700 14px ui-monospace,monospace';

  // run the real recursion in post order, snapshotting one state per executed line
  function buildStates() {
    const states = [];
    let arms = {};                 // val -> returned single-arm gain (resolved nodes)
    let best = ROOT;               // seeded with the root value
    let rawL, rawR, lg, rg, through;   // active node readout, reset per node
    const clear = () => { rawL = rawR = lg = rg = through = undefined; };
    clear();
    const push = (o) => states.push(Object.assign(
      { arms: Object.assign({}, arms), best, rawL, rawR, lg, rg, through,
        clampL: false, clampChild: null, pathHi: false, bestUpdated: false,
        active: null, phase: null }, o));

    // seed
    push({ line: 15, phase: 'seed',
      caption: 'seed best with the root value, -10. not 0: an all-negative tree must be free to answer negative.' });

    // node -4, a leaf, best rises -10 -> -4
    clear(); rawL = 0; rawR = 0; lg = 0; rg = 0; through = -4;
    push({ line: 10, phase: 'through', active: -4,
      caption: 'gain(-4): a leaf, both arms clamp to 0, so through = -4 + 0 + 0 = -4.' });
    best = -4;
    push({ line: 11, phase: 'best', active: -4, bestUpdated: true,
      caption: 'best = max(-10, -4) = -4.' });
    arms['-4'] = -4;
    push({ line: 12, phase: 'ret', active: -4,
      caption: "return -4, node -4's one-arm gain, up to its parent." });

    // node -6, a leaf, best unchanged
    clear(); rawL = 0; rawR = 0; lg = 0; rg = 0; through = -6;
    push({ line: 11, phase: 'best', active: -6,
      caption: 'gain(-6): a leaf, through = -6. best = max(-4, -6) stays -4.' });
    arms['-6'] = -6;
    push({ line: 12, phase: 'ret', active: -6,
      caption: 'return -6 up to node 15.' });

    // node 15, left child -6 clamped away, best rises -4 -> 15
    clear();
    rawL = -6; lg = 0;
    push({ line: 8, phase: 'left', active: 15, clampL: true, clampChild: -6,
      caption: 'gain(15): left = max(gain(-6) = -6, 0) = 0. the -6 branch only subtracts, so drop it.' });
    rawR = 0; rg = 0;
    push({ line: 9, phase: 'right', active: 15,
      caption: 'right child is null, so right = 0.' });
    through = 15;
    push({ line: 10, phase: 'through', active: 15,
      caption: 'through = 15 + 0 + 0 = 15.' });
    best = 15;
    push({ line: 11, phase: 'best', active: 15, bestUpdated: true,
      caption: 'best = max(-4, 15) = 15.' });
    arms['15'] = 15;
    push({ line: 12, phase: 'ret', active: 15,
      caption: 'return 15 up to node 20.' });

    // node 7, a leaf, best unchanged
    clear(); rawL = 0; rawR = 0; lg = 0; rg = 0; through = 7;
    push({ line: 11, phase: 'best', active: 7,
      caption: 'gain(7): a leaf, through = 7. best = max(15, 7) stays 15.' });
    arms['7'] = 7;
    push({ line: 12, phase: 'ret', active: 7,
      caption: 'return 7 up to node 20.' });

    // node 20, the fork, best rises 15 -> 42
    clear();
    rawL = 15; lg = 15;
    push({ line: 8, phase: 'left', active: 20,
      caption: 'gain(20): left = max(gain(15) = 15, 0) = 15.' });
    rawR = 7; rg = 7;
    push({ line: 9, phase: 'right', active: 20,
      caption: 'right = max(gain(7) = 7, 0) = 7.' });
    through = 42;
    push({ line: 10, phase: 'through', active: 20, pathHi: true,
      caption: 'through = 20 + 15 + 7 = 42. both arms join and bend through node 20.' });
    best = 42;
    push({ line: 11, phase: 'best', active: 20, bestUpdated: true, pathHi: true,
      caption: 'best = max(15, 42) = 42. this bent path takes the lead.' });
    arms['20'] = 35;
    push({ line: 12, phase: 'ret', active: 20,
      caption: 'return 20 + max(15, 7) = 35, one arm only. a path cannot fork twice, so 42 stays behind.' });

    // node -10, the root, left child -4 clamped, best unchanged
    clear();
    rawL = -4; lg = 0;
    push({ line: 8, phase: 'left', active: -10, clampL: true, clampChild: -4,
      caption: 'gain(-10): left = max(gain(-4) = -4, 0) = 0. clamp the losing branch to 0.' });
    rawR = 35; rg = 35;
    push({ line: 9, phase: 'right', active: -10,
      caption: 'right = max(gain(20) = 35, 0) = 35.' });
    through = 25;
    push({ line: 11, phase: 'best', active: -10,
      caption: 'through = -10 + 0 + 35 = 25. best = max(42, 25) stays 42.' });
    arms['-10'] = 25;
    push({ line: 12, phase: 'ret', active: -10,
      caption: 'return -10 + 35 = 25. the recursion unwinds to the top.' });

    // final
    clear();
    push({ line: 17, phase: 'final', pathHi: true,
      caption: 'max_path_sum returns best = 42, the bent path 15 -> 20 -> 7.' });

    return states;
  }

  function render(s) {
    const W = 700, H = 372, R = 23;
    const X0 = 64, XSTEP = 112, Y0 = 56, YSTEP = 76;
    const out = [];

    // inorder layout: x from inorder index, y from depth
    const pos = {};
    let col = 0;
    (function walk(id, d) {
      if (id == null) return;
      const k = String(id);
      walk(TREE[k].l, d + 1);
      pos[k] = { x: X0 + col * XSTEP, y: Y0 + d * YSTEP };
      col += 1;
      walk(TREE[k].r, d + 1);
    })(ROOT, 0);

    const arms = s.arms || {};
    const active = s.active;
    const isFinal = s.phase === 'final';

    // legend (top-left)
    const leg = [['computing', 'var(--accent)'], ['returned', 'var(--ok)'], ['clamped', 'var(--warn)']];
    let lx = 12;
    leg.forEach(([t, c]) => {
      out.push(svg('circle', { cx: lx, cy: 18, r: 5.5, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 11, y: 22, style: LEG + ';fill:var(--muted)' }, t));
      lx += 108;
    });

    // best pill (top-right), flashes on update
    out.push(svg('rect', { x: W - 150, y: 6, width: 138, height: 28, rx: 8,
      style: 'fill:var(--panel);stroke:var(--ok);stroke-width:' + (s.bestUpdated ? 3 : 1.6) }));
    out.push(svg('text', { x: W - 81, y: 20, 'text-anchor': 'middle', 'dominant-baseline': 'central',
      style: BEST + ';fill:var(--ok)' }, 'best = ' + s.best));

    // edges parent -> child, under the nodes
    for (const k in pos) {
      const idNum = Number(k);
      ['l', 'r'].forEach((side) => {
        const c = TREE[k][side];
        if (c == null) return;
        const ck = String(c);
        if (!(ck in pos)) return;
        let col2 = 'var(--line)', w = 1.6, dash = false;
        if (arms[ck] != null) { col2 = 'var(--ok)'; w = 2.4; }
        if ((s.phase === 'left' || s.phase === 'right') && active === idNum && s.clampChild === c) {
          col2 = 'var(--warn)'; w = 3; dash = true;
        }
        if (s.pathHi && (k + '|' + ck) in PATH_EDGES) {
          col2 = isFinal ? 'var(--ok)' : 'var(--accent)'; w = 4; dash = false;
        }
        out.push(svg('line', { x1: pos[k].x, y1: pos[k].y, x2: pos[ck].x, y2: pos[ck].y,
          style: 'stroke:' + col2 + ';stroke-width:' + w + (dash ? ';stroke-dasharray:5 4' : '') }));
      });
    }

    // nodes on top
    for (const k in pos) {
      const idNum = Number(k), p = pos[k];
      const resolved = arms[k] != null;
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.6;
      if (isFinal && (idNum === 20 || idNum === 15 || idNum === 7)) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 3; }
      else if (s.clampChild === idNum && (s.phase === 'left' || s.phase === 'right')) { stroke = 'var(--warn)'; tcol = 'var(--warn)'; w = 3; }
      else if (active === idNum) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 3; }
      else if (resolved) { stroke = 'var(--ok)'; tcol = 'var(--ink)'; w = 2; }
      out.push(svg('circle', { cx: p.x, cy: p.y, r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: p.x, y: p.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, idNum));
    }

    // returned-arm badges at the top-right of resolved nodes
    for (const k in arms) {
      if (!(k in pos)) continue;
      const p = pos[k], idNum = Number(k);
      const just = active === idNum && s.phase === 'ret';
      const c = just ? 'var(--accent)' : 'var(--ok)';
      const bx = p.x + R - 1, by = p.y - R + 1;
      out.push(svg('circle', { cx: bx, cy: by, r: 12, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:' + (just ? 3 : 2) }));
      out.push(svg('text', { x: bx, y: by, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: BADGE + ';fill:' + c }, arms[k]));
    }

    // active-node readout pills: left arm, right arm, through
    if (active != null && !isFinal && s.phase !== 'ret' && String(active) in pos) {
      const p = pos[String(active)];
      const pill = (cx, cy, txt, colr) => {
        const wpx = Math.max(30, txt.length * 8 + 12);
        out.push(svg('rect', { x: cx - wpx / 2, y: cy - 11, width: wpx, height: 22, rx: 6,
          style: 'fill:var(--panel);stroke:' + colr + ';stroke-width:1.6' }));
        out.push(svg('text', { x: cx, y: cy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: PILL + ';fill:' + colr }, txt));
      };
      const py = p.y + R + 18;
      if (s.lg !== undefined) {
        pill(p.x - 46, py, s.clampL ? ('L ' + s.rawL + '→0') : ('L=' + s.lg),
          s.clampL ? 'var(--warn)' : (s.lg > 0 ? 'var(--ok)' : 'var(--muted)'));
      }
      if (s.rg !== undefined) {
        pill(p.x + 46, py, 'R=' + s.rg, s.rg > 0 ? 'var(--ok)' : 'var(--muted)');
      }
      if (s.through !== undefined) {
        pill(p.x, py + 26, 'through=' + s.through, 'var(--accent)');
      }
    }

    // final banner
    if (isFinal) {
      out.push(svg('text', { x: W / 2, y: H - 10, 'text-anchor': 'middle',
        style: 'font:700 14px ui-monospace,monospace;fill:var(--ok)' }, 'max path sum = 42  (15 → 20 → 7)'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
