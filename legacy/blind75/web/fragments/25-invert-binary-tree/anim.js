'use strict';

// Recursive invert of the tree [4,2,7,1,3,6,9]. Each state carries the whole tree
// structure; layout is recomputed from a live inorder walk, so a swap physically
// flips the two subtrees across the center. The wave moves down: the node in
// --accent is being processed, its just-swapped children flash --warn, and a
// subtree that has fully inverted settles to --ok.
registerAnim('p25-invert', (ctx) => {
  const VAL = 'font:600 17px ui-monospace,monospace';
  const NUL = 'font:italic 11px ui-monospace,monospace;fill:var(--muted)';
  const LEG = 'font:11px ui-monospace,monospace';

  // run the recursion in order, snapshotting the chosen teaching steps
  function buildStates() {
    const states = [];
    const kids = {
      4: { l: 2, r: 7 }, 2: { l: 1, r: 3 }, 7: { l: 6, r: 9 },
      1: { l: null, r: null }, 3: { l: null, r: null },
      6: { l: null, r: null }, 9: { l: null, r: null },
    };
    const root = 4;
    const done = new Set();
    let active = null, flash = null;
    const clone = () => { const c = {}; for (const k in kids) c[k] = { l: kids[k].l, r: kids[k].r }; return c; };
    const swap = (id) => { const t = kids[id].l; kids[id].l = kids[id].r; kids[id].r = t; };
    const push = (o) => states.push(Object.assign(
      { kids: clone(), root, active, flash: flash && flash.slice(), done: new Set(done) }, o));

    active = 4; flash = null;
    push({ phase: 'enter', line: 4, caption: 'invert(node 4): root is not null, so we work on it.' });
    swap(4); flash = [7, 2];
    push({ phase: 'swap', line: 7, caption: "std::swap flips node 4's children. subtree 7 swings to the left, subtree 2 to the right." });

    active = 7; flash = null;
    push({ phase: 'descend', line: 8, caption: 'line 8 recurses on the new left child, node 7.' });
    push({ phase: 'enter', line: 4, caption: 'invert(node 7): not null.' });
    swap(7); flash = [9, 6];
    push({ phase: 'swap', line: 7, caption: "swap node 7's children. 6 and 9 trade sides." });

    active = 9; flash = null;
    push({ phase: 'descend', line: 8, caption: "recurse on node 7's new left, node 9." });
    push({ phase: 'enter', line: 4, caption: 'invert(node 9): not null, but it is a leaf.' });
    push({ phase: 'swap', line: 7, caption: "swap node 9's children. both are null, so nothing moves." });
    push({ phase: 'base', line: 5, caption: 'each recursive call on node 9 hits root == nullptr and returns at the base case.' });
    done.add(9);
    push({ phase: 'settle', line: 10, caption: 'return node 9. a single node is already inverted, so it settles done.' });

    active = 6; flash = null;
    push({ phase: 'descend', line: 9, caption: "line 9 recurses on node 7's new right, node 6." });
    done.add(6);
    push({ phase: 'settle', line: 10, caption: 'node 6 is a leaf, invert returns it unchanged. settle done.' });

    active = 7;
    done.add(7);
    push({ phase: 'settle', line: 10, caption: "both of node 7's subtrees are inverted, so node 7's subtree is done." });

    active = 2; flash = null;
    push({ phase: 'descend', line: 9, caption: "back at the root, line 9 recurses on node 4's new right, node 2." });
    push({ phase: 'enter', line: 4, caption: 'invert(node 2): not null.' });
    swap(2); flash = [3, 1];
    push({ phase: 'swap', line: 7, caption: "swap node 2's children. 1 and 3 trade sides." });

    active = 3; flash = null;
    done.add(3);
    push({ phase: 'settle', line: 10, caption: "node 3, node 2's new left, is a leaf. settle done." });
    active = 1;
    done.add(1);
    push({ phase: 'settle', line: 10, caption: "node 1, node 2's new right, is a leaf. settle done." });
    active = 2;
    done.add(2);
    push({ phase: 'settle', line: 10, caption: "both of node 2's subtrees are inverted, so node 2's subtree is done." });

    active = 4;
    done.add(4);
    push({ phase: 'final', line: 10, caption: "return the root. every node's children are swapped, the tree is mirrored." });

    return states;
  }

  function render(s) {
    const W = 640, H = 300, R = 22;
    const X0 = 52, XSTEP = 89, Y0 = 66, YSTEP = 78;
    const kids = s.kids, done = s.done;
    const flash = s.flash || [];
    const out = [];

    // layout: inorder index -> column, depth -> row
    const pos = {};
    let col = 0;
    (function walk(id, depth) {
      if (id == null) return;
      walk(kids[id].l, depth + 1);
      pos[id] = { x: X0 + col * XSTEP, y: Y0 + depth * YSTEP };
      col += 1;
      walk(kids[id].r, depth + 1);
    })(s.root, 0);

    // legend
    const leg = [['processing', 'var(--accent)'], ['just swapped', 'var(--warn)'], ['inverted', 'var(--ok)']];
    let lx = 14;
    leg.forEach(([txt, c]) => {
      out.push(svg('circle', { cx: lx, cy: 20, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 12, y: 24, style: LEG + ';fill:var(--muted)' }, txt));
      lx += 160;
    });

    // edges parent -> child, drawn under the nodes
    for (const id in kids) {
      if (!(id in pos)) continue;
      const p = Number(id);
      ['l', 'r'].forEach((side) => {
        const c = kids[id][side];
        if (c == null || !(c in pos)) return;
        let col2 = 'var(--line)', w = 1.6;
        if (done.has(c)) { col2 = 'var(--ok)'; w = 2.6; }
        else if (s.phase === 'swap' && s.active === p && flash.includes(c)) { col2 = 'var(--warn)'; w = 3; }
        else if (s.phase === 'descend' && s.active === c) { col2 = 'var(--accent)'; w = 3; }
        out.push(svg('line', { x1: pos[id].x, y1: pos[id].y, x2: pos[c].x, y2: pos[c].y, style: 'stroke:' + col2 + ';stroke-width:' + w }));
      });
    }

    // base case: draw the two null children the recursion falls into
    if (s.phase === 'base' && s.active != null && s.active in pos) {
      const p = pos[s.active];
      [-1, 1].forEach((d) => {
        const sx = p.x + d * 34, sy = p.y + 50;
        out.push(svg('line', { x1: p.x, y1: p.y, x2: sx, y2: sy, style: 'stroke:var(--line);stroke-width:1.4;stroke-dasharray:3 3' }));
        out.push(svg('rect', { x: sx - 16, y: sy - 11, width: 32, height: 22, rx: 5, style: 'fill:none;stroke:var(--line);stroke-width:1.2;stroke-dasharray:3 3' }));
        out.push(svg('text', { x: sx, y: sy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));
      });
    }

    // nodes on top
    for (const id in pos) {
      const p = pos[id], nid = Number(id);
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.6;
      if (done.has(nid)) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 3; }
      else if (s.active === nid) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 3; }
      else if (flash.includes(nid)) { stroke = 'var(--warn)'; w = 3; }
      out.push(svg('circle', { cx: p.x, cy: p.y, r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: p.x, y: p.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, nid));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
