'use strict';

// Ordered walk down a BST to the lowest common ancestor. The tree is fixed; each
// step compares both targets (p, q) to the current node and steers left or right,
// until they fall on opposite sides (the split point) or the walk lands on p or q
// itself. cur is --accent, the two targets are --warn, the LCA settles to --ok.
// Presets let you replay other p/q pairs, including p as an ancestor of q.
registerAnim('p29-lca', (ctx) => {
  const VAL = 'font:600 17px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const TAG = 'font:700 13px ui-monospace,monospace';
  const LCA = 'font:600 12px ui-monospace,monospace';

  // the BST:            6
  //                   /   \
  //                  2     8
  //                 / \   / \
  //                0   4 7   9
  //                   / \
  //                  3   5
  const KIDS = {
    6: { l: 2, r: 8 }, 2: { l: 0, r: 4 }, 8: { l: 7, r: 9 },
    4: { l: 3, r: 5 },
    0: { l: null, r: null }, 3: { l: null, r: null }, 5: { l: null, r: null },
    7: { l: null, r: null }, 9: { l: null, r: null },
  };
  const ROOT = 6;

  const desc = (v, c, name) => name + '=' + v + (v < c ? ' < ' : v > c ? ' > ' : ' = ') + c;
  const splitL6 = (pv, qv, c) => {
    if (pv === c) return 'node ' + c + ': p is node ' + c + ' itself, so p < ' + c + ' is false, not both smaller.';
    if (qv === c) return 'node ' + c + ': q is node ' + c + ' itself, so q < ' + c + ' is false, not both smaller.';
    return 'node ' + c + ': ' + desc(pv, c, 'p') + ' and ' + desc(qv, c, 'q') + ', not both smaller.';
  };
  const splitL8 = (pv, qv, c) => {
    if (pv === c) return 'node ' + c + ': p is not greater than ' + c + ' either, not both larger.';
    if (qv === c) return 'node ' + c + ': q is not greater than ' + c + ' either, not both larger.';
    return 'node ' + c + ': not both greater than ' + c + ' either.';
  };
  const answerCap = (pv, qv, c) => {
    if (pv === c) return 'the walk reached p, node ' + c + ', so it is the LCA. p is an ancestor of q.';
    if (qv === c) return 'the walk reached q, node ' + c + ', so it is the LCA. q is an ancestor of p.';
    return 'p and q split at node ' + c + ', so node ' + c + ' is their lowest common ancestor.';
  };

  // run the real algorithm, one snapshot per line executed
  function runLca(pv, qv) {
    const states = [];
    const path = [ROOT];
    let cur = ROOT, answer = null;
    const push = (o) => states.push(Object.assign(
      { cur, p: pv, q: qv, path: path.slice(), answer }, o));

    push({ line: 4, caption: 'cur starts at the root, node ' + cur + '. p = ' + pv + ', q = ' + qv + '.' });
    while (cur !== null) {
      push({ line: 5, caption: 'cur = node ' + cur + ' is not null, run the ordered compare.' });
      const bothLess = pv < cur && qv < cur;
      const bothGreater = pv > cur && qv > cur;
      if (bothLess) {
        push({ line: 6, caption: 'node ' + cur + ': ' + desc(pv, cur, 'p') + ' and ' + desc(qv, cur, 'q') + ', both smaller.' });
        cur = KIDS[cur].l; path.push(cur);
        push({ line: 7, caption: 'both live in the left subtree, move cur to node ' + cur + '.' });
      } else if (bothGreater) {
        push({ line: 6, caption: 'node ' + cur + ': ' + desc(pv, cur, 'p') + ' and ' + desc(qv, cur, 'q') + ', not both smaller.' });
        push({ line: 8, caption: 'node ' + cur + ': both greater than ' + cur + ', both larger.' });
        cur = KIDS[cur].r; path.push(cur);
        push({ line: 9, caption: 'both live in the right subtree, move cur to node ' + cur + '.' });
      } else {
        push({ line: 6, caption: splitL6(pv, qv, cur) });
        push({ line: 8, caption: splitL8(pv, qv, cur) });
        answer = cur;
        push({ line: 11, caption: answerCap(pv, qv, cur) });
        break;
      }
    }
    return states;
  }

  function render(s) {
    const W = 700, H = 300, R = 20;
    const X0 = 44, XSTEP = 76, Y0 = 58, YSTEP = 66;
    const out = [];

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

    // traversed edges from the path so far
    const trav = new Set();
    for (let i = 0; i + 1 < s.path.length; ++i) trav.add(s.path[i] + '>' + s.path[i + 1]);

    // legend
    const leg = [['current', 'var(--accent)'], ['p / q target', 'var(--warn)'], ['LCA', 'var(--ok)']];
    let lx = 14;
    leg.forEach(([txt, c]) => {
      out.push(svg('circle', { cx: lx, cy: 20, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 12, y: 24, style: LEG + ';fill:var(--muted)' }, txt));
      lx += 156;
    });

    // edges parent -> child, drawn under the nodes
    for (const id in pos) {
      const p = Number(id);
      ['l', 'r'].forEach((side) => {
        const c = KIDS[p][side];
        if (c == null) return;
        const on = trav.has(p + '>' + c);
        out.push(svg('line', { x1: pos[p].x, y1: pos[p].y, x2: pos[c].x, y2: pos[c].y,
          style: 'stroke:' + (on ? 'var(--accent)' : 'var(--line)') + ';stroke-width:' + (on ? 3 : 1.6) }));
      });
    }

    // nodes on top
    for (const id in pos) {
      const nid = Number(id), pt = pos[nid];
      const isCur = nid === s.cur, isAns = nid === s.answer;
      const isTarget = nid === s.p || nid === s.q;
      const onPath = s.path.includes(nid);
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.6;
      if (isAns) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 3.2; }
      else if (isCur) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 3.2; }
      else if (isTarget) { stroke = 'var(--warn)'; w = 2.6; }
      else if (onPath) { stroke = 'var(--muted)'; tcol = 'var(--muted)'; w = 2; }
      out.push(svg('circle', { cx: pt.x, cy: pt.y, r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      out.push(svg('text', { x: pt.x, y: pt.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, nid));

      // target tag below the node, LCA label above
      if (isTarget) {
        out.push(svg('text', { x: pt.x, y: pt.y + R + 15, 'text-anchor': 'middle',
          style: TAG + ';fill:' + (isAns ? 'var(--ok)' : 'var(--warn)') }, nid === s.p ? 'p' : 'q'));
      }
      if (isAns) {
        out.push(svg('text', { x: pt.x, y: pt.y - R - 9, 'text-anchor': 'middle', style: LCA + ';fill:var(--ok)' }, 'LCA'));
      }
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  // play-with-it: replay other p / q pairs, including p as an ancestor of q
  const controls = h('div', { style: 'display:flex;align-items:center;gap:6px;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'try p, q:'));
  const mk = (label, pv, qv) => {
    const b = h('button', { class: 'mini', type: 'button' }, label);
    b.addEventListener('click', () => ctx.reset(runLca(pv, qv)));
    return b;
  };
  controls.append(mk('3, 5', 3, 5), mk('2, 4 ancestor', 2, 4), mk('7, 9', 7, 9));

  return { states: runLca(3, 5), render, controls };
});
