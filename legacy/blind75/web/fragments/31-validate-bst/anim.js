'use strict';

// Bounds DFS on the classic trap tree [5,4,6,null,null,3,7]. Every node carries an
// open interval (lo, hi) inherited from its ancestors: step left and the parent
// becomes the new ceiling, step right and it becomes the new floor. Node 3 sits
// legally under its parent 6 (3 < 6) but breaks node 5's floor (3 <= 5), the bug a
// parent-only check misses. Line sync tracks the recursion state by state.
registerAnim('p31-bounds', (ctx) => {
  const KIDS = {
    5: { l: 4, r: 6 }, 4: { l: null, r: null }, 6: { l: 3, r: 7 },
    3: { l: null, r: null }, 7: { l: null, r: null },
  };
  const ROOT = 5;
  const VAL = 'font:600 17px ui-monospace,monospace';
  const IVL = 'font:12px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';

  // walk the recursion in execution order, one snapshot per relevant line
  function buildStates() {
    const states = [];
    const boundsMap = {};
    const passed = new Set();
    let active = null, bad = null;
    const push = (o) => states.push(Object.assign({
      active, bad,
      bounds: Object.assign({}, boundsMap),
      passed: new Set(passed),
    }, o));

    // node 5, the root, inherits no bounds
    active = 5; boundsMap[5] = { lo: null, hi: null };
    push({ line: 4, caption: 'valid(node 5), bounds (-∞, ∞). node 5 is not null, so we test it.' });
    push({ line: 7, caption: 'lo is null, so node 5 has no floor to fail. it clears line 7.' });
    passed.add(5);
    push({ line: 10, caption: 'hi is null too, node 5 clears its ceiling. the root is in range.' });

    // recurse left: node 4 inherits node 5 as its upper bound
    active = 4; boundsMap[4] = { lo: null, hi: 5 };
    push({ line: 13, caption: 'recurse left: node 4 inherits node 5 as its upper bound. bounds (-∞, 5).' });
    push({ line: 4, caption: 'valid(node 4): not null.' });
    push({ line: 7, caption: 'lo is still null, node 4 clears the lower bound.' });
    passed.add(4);
    push({ line: 10, caption: '4 < 5, node 4 sits under its ceiling. it passes.' });
    push({ line: 5, caption: "node 4's children are null, valid(nullptr) returns true. node 4's subtree checks out." });

    // recurse right: node 6 inherits node 5 as its lower bound
    active = 6; boundsMap[6] = { lo: 5, hi: null };
    push({ line: 14, caption: 'back at node 5, recurse right: node 6 inherits node 5 as its lower bound. bounds (5, ∞).' });
    push({ line: 7, caption: '6 > 5, node 6 is above its floor. it clears line 7.' });
    passed.add(6);
    push({ line: 10, caption: 'hi is null, node 6 has no ceiling. node 6 passes.' });

    // recurse left of node 6: node 3 takes 6 as ceiling but keeps 5 as floor. the trap.
    active = 3; boundsMap[3] = { lo: 5, hi: 6 };
    push({ line: 13, caption: 'recurse left of node 6: node 3 takes node 6 as its ceiling but keeps node 5 as its floor. bounds (5, 6).' });
    push({ line: 4, caption: 'valid(node 3): not null. this is where a parent-only check goes wrong.' });
    bad = 3;
    push({ line: 8, caption: 'is 3 <= 5? yes. node 3 fails its lower bound and returns false, even though 3 < 6 pleased its parent.' });
    push({ line: 13, caption: "node 6's return takes valid(left) first, gets false, and short-circuits. node 7 is never visited." });
    push({ line: 17, caption: "false ripples up to is_valid_bst. not a BST. node 3 broke node 5's bound while hiding under node 6." });

    return states;
  }

  function render(s) {
    const W = 560, H = 320, R = 22;
    const X0 = 60, XSTEP = 110, Y0 = 66, YSTEP = 84;
    const out = [];
    const passed = s.passed, bounds = s.bounds;

    // layout: inorder index -> column, depth -> row
    const pos = {};
    let col = 0;
    (function walk(id, depth) {
      if (id == null) return;
      walk(KIDS[id].l, depth + 1);
      pos[id] = { x: X0 + col * XSTEP, y: Y0 + depth * YSTEP };
      col += 1;
      walk(KIDS[id].r, depth + 1);
    })(ROOT, 0);

    // legend
    const leg = [['visiting', 'var(--accent)'], ['in range', 'var(--ok)'], ['out of range', 'var(--bad)']];
    let lx = 14;
    leg.forEach(([txt, c]) => {
      out.push(svg('circle', { cx: lx, cy: 20, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 12, y: 24, style: LEG + ';fill:var(--muted)' }, txt));
      lx += 150;
    });

    // edges parent -> child, drawn under the nodes
    for (const id in KIDS) {
      if (!(id in pos)) continue;
      ['l', 'r'].forEach((side) => {
        const c = KIDS[id][side];
        if (c == null || !(c in pos)) return;
        let col2 = 'var(--line)', w = 1.6;
        if (s.bad === c) { col2 = 'var(--bad)'; w = 3; }
        else if (passed.has(c)) { col2 = 'var(--ok)'; w = 2.6; }
        else if (s.active === c) { col2 = 'var(--accent)'; w = 3; }
        out.push(svg('line', { x1: pos[id].x, y1: pos[id].y, x2: pos[c].x, y2: pos[c].y, style: 'stroke:' + col2 + ';stroke-width:' + w }));
      });
    }

    // nodes with their inherited interval below
    for (const id in pos) {
      const p = pos[id], nid = Number(id);
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.6;
      if (s.bad === nid) { stroke = 'var(--bad)'; tcol = 'var(--bad)'; w = 3; }
      else if (s.active === nid) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 3; }
      else if (passed.has(nid)) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 3; }
      out.push(svg('circle', { cx: p.x, cy: p.y, r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: p.x, y: p.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, nid));

      const b = bounds[id];
      if (b) {
        const loStr = b.lo == null ? '-∞' : b.lo;
        const hiStr = b.hi == null ? '∞' : b.hi;
        let lcol = 'var(--muted)';
        if (s.bad === nid) lcol = 'var(--bad)';
        else if (s.active === nid) lcol = 'var(--accent)';
        else if (passed.has(nid)) lcol = 'var(--ok)';
        out.push(svg('text', { x: p.x, y: p.y + R + 15, 'text-anchor': 'middle', style: IVL + ';fill:' + lcol }, '(' + loStr + ', ' + hiStr + ')'));
      }
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
