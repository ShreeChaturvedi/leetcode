'use strict';

// Build the tree from preorder [3,9,20,15,7] and inorder [9,3,15,20,7]. The preorder
// cursor names each root (accent). Finding that root in inorder splits its range into a
// left half (ok) and a right half (warn), which recurse. The tree grows node by node
// below, each node's x fixed at its inorder index so the strip and the tree line up.
registerAnim('p33-build', (ctx) => {
  const PRE = [3, 9, 20, 15, 7];
  const IN = [9, 3, 15, 20, 7];
  const IO = { 3: 1, 9: 0, 20: 3, 15: 2, 7: 4 };     // inorder index = tree column
  const DEPTH = { 3: 0, 9: 1, 20: 1, 15: 2, 7: 2 };
  const PARENT = { 9: 3, 20: 3, 15: 20, 7: 20 };     // node 3 has no parent
  const ORDER = [3, 9, 20, 15, 7];                   // creation order

  const W = 560, H = 360;
  const X0 = 100, XSTEP = 82, CW = 56, HALF = 28;
  const cellX = (i) => X0 + i * XSTEP;
  const LEG_Y = 16;
  const PRE_TOP = 40, CH = 34, preCy = PRE_TOP + CH / 2;
  const IN_TOP = 104, inCy = IN_TOP + CH / 2;
  const IDX_Y = 150, BRK_Y = 166, BRK_LAB_Y = 180;
  const TREE_Y0 = 214, YSTEP = 56, R = 20;

  const CELLV = 'font:600 16px ui-monospace,monospace';
  const NODEV = 'font:600 16px ui-monospace,monospace';
  const ROWL = 'font:11px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const CUR = 'font:700 10px ui-monospace,monospace';

  const nx = (v) => cellX(IO[v]);
  const ny = (v) => TREE_Y0 + DEPTH[v] * YSTEP;
  const mix = (c, pct) => 'color-mix(in srgb, ' + c + ' ' + pct + '%, transparent)';

  // 24 snapshots authored in execution order, values pulled from the tables above
  const states = [
    { line: 3, cursor: 0, built: 0, showCursor: false, active: null, range: null, split: null, picked: null,
      caption: 'index every inorder value to its slot: pos = {9:0, 3:1, 15:2, 20:3, 7:4}. locating any root is now one lookup.' },
    { line: 4, cursor: 0, built: 0, showCursor: true, active: null, range: null, split: null, picked: null,
      caption: 'cursor starts at preorder[0]. preorder lists roots top down, so it must be read strictly left to right.' },
    { line: 7, cursor: 0, built: 0, showCursor: true, active: null, range: { lo: 0, hi: 5 }, split: null, picked: null,
      caption: 'solve(0, 5) owns the whole inorder range. lo != hi, so this range holds a root.' },
    { line: 10, cursor: 1, built: 0, showCursor: true, active: null, range: { lo: 0, hi: 5 }, split: null, picked: { pre: 0, in: null },
      caption: 'take preorder[0] = 3 as the root of [0, 5), then advance cursor to 1.' },
    { line: 11, cursor: 1, built: 0, showCursor: true, active: null, range: { lo: 0, hi: 5 }, split: { lo: 0, mid: 1, hi: 5 }, picked: { pre: 0, in: 1 },
      caption: 'find 3 in inorder at index 1, so [0, 1) is its left subtree and [2, 5) its right.' },
    { line: 12, cursor: 1, built: 1, showCursor: true, active: 3, range: { lo: 0, hi: 5 }, split: { lo: 0, mid: 1, hi: 5 }, picked: { pre: 0, in: 1 },
      caption: 'create node 3 and place it at inorder x = 1, depth 0.' },
    { line: 13, cursor: 1, built: 1, showCursor: true, active: 3, range: { lo: 0, hi: 1 }, split: null, picked: null,
      caption: 'recurse into the left half [0, 1) first. building left before right keeps the shared cursor in order.' },
    { line: 10, cursor: 2, built: 1, showCursor: true, active: 3, range: { lo: 0, hi: 1 }, split: null, picked: { pre: 1, in: null },
      caption: '[0, 1) is non-empty. take preorder[1] = 9 as its root, cursor advances to 2.' },
    { line: 11, cursor: 2, built: 1, showCursor: true, active: 3, range: { lo: 0, hi: 1 }, split: { lo: 0, mid: 0, hi: 1 }, picked: { pre: 1, in: 0 },
      caption: '9 sits at inorder index 0, and both halves [0, 0) and [1, 1) are empty.' },
    { line: 12, cursor: 2, built: 2, showCursor: true, active: 9, range: { lo: 0, hi: 1 }, split: { lo: 0, mid: 0, hi: 1 }, picked: { pre: 1, in: 0 },
      caption: "create node 9 as 3's left child, at inorder x = 0." },
    { line: 8, cursor: 2, built: 2, showCursor: true, active: 9, range: null, split: { lo: 0, mid: 0, hi: 1 }, picked: null,
      caption: 'solve(0, 0) and solve(1, 1) both hit lo == hi and return null, so 9 is a leaf.' },
    { line: 15, cursor: 2, built: 2, showCursor: true, active: 9, range: null, split: null, picked: null,
      caption: "9 is finished. return it as 3's left child." },
    { line: 14, cursor: 2, built: 2, showCursor: true, active: 3, range: { lo: 2, hi: 5 }, split: null, picked: null,
      caption: 'back in solve(0, 5), recurse right into [2, 5). cursor is at 2, right where 20 waits, because the left subtree already took 9.' },
    { line: 10, cursor: 3, built: 2, showCursor: true, active: 3, range: { lo: 2, hi: 5 }, split: null, picked: { pre: 2, in: null },
      caption: 'take preorder[2] = 20 as the root of [2, 5), cursor advances to 3.' },
    { line: 11, cursor: 3, built: 2, showCursor: true, active: 3, range: { lo: 2, hi: 5 }, split: { lo: 2, mid: 3, hi: 5 }, picked: { pre: 2, in: 3 },
      caption: '20 sits at inorder index 3, so [2, 3) is its left subtree and [4, 5) its right.' },
    { line: 12, cursor: 3, built: 3, showCursor: true, active: 20, range: { lo: 2, hi: 5 }, split: { lo: 2, mid: 3, hi: 5 }, picked: { pre: 2, in: 3 },
      caption: "create node 20 as 3's right child, at inorder x = 3." },
    { line: 13, cursor: 3, built: 3, showCursor: true, active: 20, range: { lo: 2, hi: 3 }, split: null, picked: null,
      caption: 'recurse left into [2, 3), a single cell.' },
    { line: 10, cursor: 4, built: 3, showCursor: true, active: 20, range: { lo: 2, hi: 3 }, split: null, picked: { pre: 3, in: null },
      caption: 'take preorder[3] = 15, cursor advances to 4.' },
    { line: 12, cursor: 4, built: 4, showCursor: true, active: 15, range: { lo: 2, hi: 3 }, split: { lo: 2, mid: 2, hi: 3 }, picked: { pre: 3, in: 2 },
      caption: "create node 15 as 20's left child at inorder x = 2, a leaf with two empty halves." },
    { line: 14, cursor: 4, built: 4, showCursor: true, active: 20, range: { lo: 4, hi: 5 }, split: null, picked: null,
      caption: 'then recurse right into [4, 5).' },
    { line: 10, cursor: 5, built: 4, showCursor: true, active: 20, range: { lo: 4, hi: 5 }, split: null, picked: { pre: 4, in: null },
      caption: 'take preorder[4] = 7, the last root. cursor advances to 5 and preorder is fully consumed.' },
    { line: 12, cursor: 5, built: 5, showCursor: true, active: 7, range: { lo: 4, hi: 5 }, split: { lo: 4, mid: 4, hi: 5 }, picked: { pre: 4, in: 4 },
      caption: "create node 7 as 20's right child at inorder x = 4, another leaf." },
    { line: 15, cursor: 5, built: 5, showCursor: true, active: 20, range: null, split: null, picked: null,
      caption: "20 has both children now. return it as 3's right child." },
    { line: 15, cursor: 5, built: 5, showCursor: true, active: null, range: null, split: null, picked: null, doneRoot: true,
      caption: 'solve(0, 5) returns node 3. preorder named every root and inorder sized every split, so the tree is exact.' },
  ];

  // inorder cell colouring from the active split or range
  function inCellStyle(i, s) {
    if (s.split) {
      const sp = s.split;
      if (i === sp.mid) return { fill: mix('var(--accent)', 20), stroke: 'var(--accent)', w: 2.4, tcol: 'var(--accent)' };
      if (i >= sp.lo && i < sp.mid) return { fill: mix('var(--ok)', 18), stroke: 'var(--ok)', w: 1.8, tcol: 'var(--ink)' };
      if (i > sp.mid && i < sp.hi) return { fill: mix('var(--warn)', 18), stroke: 'var(--warn)', w: 1.8, tcol: 'var(--ink)' };
    } else if (s.range) {
      if (i >= s.range.lo && i < s.range.hi) return { fill: mix('var(--accent)', 10), stroke: 'var(--accent)', w: 1.8, tcol: 'var(--ink)' };
    }
    return { fill: 'var(--panel)', stroke: 'var(--line)', w: 1, tcol: 'var(--muted)' };
  }

  // a labelled bracket under inorder cells lo..hi-1, or an empty-set mark when hi <= lo
  function drawBracket(kids, lo, hi, col, label) {
    if (hi <= lo) {
      const bx = cellX(lo) - HALF;
      kids.push(svg('text', { x: bx, y: BRK_LAB_Y, 'text-anchor': 'middle', style: IDX + ';fill:' + col }, '∅'));
      return;
    }
    const x1 = cellX(lo) - HALF + 3, x2 = cellX(hi - 1) + HALF - 3;
    kids.push(svg('line', { x1: x1, y1: BRK_Y, x2: x2, y2: BRK_Y, style: 'stroke:' + col + ';stroke-width:2' }));
    kids.push(svg('line', { x1: x1, y1: BRK_Y - 4, x2: x1, y2: BRK_Y, style: 'stroke:' + col + ';stroke-width:2' }));
    kids.push(svg('line', { x1: x2, y1: BRK_Y - 4, x2: x2, y2: BRK_Y, style: 'stroke:' + col + ';stroke-width:2' }));
    kids.push(svg('text', { x: (x1 + x2) / 2, y: BRK_LAB_Y, 'text-anchor': 'middle', style: IDX + ';fill:' + col }, label));
  }

  function render(s) {
    const kids = [];
    const placed = ORDER.slice(0, s.built);

    // legend
    const leg = [['root / cursor', 'var(--accent)'], ['left range', 'var(--ok)'], ['right range', 'var(--warn)']];
    let lx = 12;
    leg.forEach(([t, c]) => {
      kids.push(svg('rect', { x: lx, y: LEG_Y - 8, width: 12, height: 12, rx: 2, style: 'fill:' + mix(c, 22) + ';stroke:' + c + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: lx + 18, y: LEG_Y + 2, style: LEG + ';fill:var(--muted)' }, t));
      lx += 150;
    });

    // row labels
    kids.push(svg('text', { x: 12, y: preCy + 4, style: ROWL + ';fill:var(--muted)' }, 'preorder'));
    kids.push(svg('text', { x: 12, y: inCy + 4, style: ROWL + ';fill:var(--muted)' }, 'inorder'));

    // preorder strip
    PRE.forEach((v, i) => {
      const cx = cellX(i), used = i < s.cursor;
      const picked = s.picked && s.picked.pre === i;
      const stroke = picked ? 'var(--accent)' : 'var(--line)';
      const fill = picked ? mix('var(--accent)', 20) : 'var(--panel)';
      const w = picked ? 2.4 : 1;
      const tcol = picked ? 'var(--accent)' : (used ? 'var(--muted)' : 'var(--ink)');
      kids.push(svg('rect', { x: cx - HALF, y: PRE_TOP, width: CW, height: CH, rx: 6, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + w }));
      kids.push(svg('text', { x: cx, y: preCy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CELLV + ';fill:' + tcol }, v));
    });

    // cursor marker above the preorder strip
    if (s.showCursor) {
      const cx = cellX(s.cursor);
      kids.push(svg('polygon', { points: (cx - 6) + ',28 ' + (cx + 6) + ',28 ' + cx + ',38', style: 'fill:var(--accent)' }));
      kids.push(svg('text', { x: cx, y: 24, 'text-anchor': 'middle', style: CUR + ';fill:var(--accent)' }, 'cursor'));
    }

    // dashed link from the picked preorder value down to its inorder location
    if (s.picked && s.picked.in != null) {
      const px = cellX(s.picked.pre), ix = cellX(s.picked.in);
      kids.push(svg('line', { x1: px, y1: PRE_TOP + CH, x2: ix, y2: IN_TOP, style: 'stroke:var(--accent);stroke-width:1.5;stroke-dasharray:3 3' }));
    }

    // inorder strip with index labels
    IN.forEach((v, i) => {
      const cx = cellX(i), st = inCellStyle(i, s);
      kids.push(svg('rect', { x: cx - HALF, y: IN_TOP, width: CW, height: CH, rx: 6, style: 'fill:' + st.fill + ';stroke:' + st.stroke + ';stroke-width:' + st.w }));
      kids.push(svg('text', { x: cx, y: inCy, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CELLV + ';fill:' + st.tcol }, v));
      kids.push(svg('text', { x: cx, y: IDX_Y, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, i));
    });

    // range or split brackets under the inorder strip
    if (s.split) {
      drawBracket(kids, s.split.lo, s.split.mid, 'var(--ok)', '[' + s.split.lo + ', ' + s.split.mid + ')');
      drawBracket(kids, s.split.mid + 1, s.split.hi, 'var(--warn)', '[' + (s.split.mid + 1) + ', ' + s.split.hi + ')');
    } else if (s.range) {
      drawBracket(kids, s.range.lo, s.range.hi, 'var(--accent)', '[' + s.range.lo + ', ' + s.range.hi + ')');
    }

    // tree edges parent -> child
    placed.forEach((v) => {
      const p = PARENT[v];
      if (p == null || !placed.includes(p)) return;
      let col = 'var(--muted)', w = 1.6;
      if (s.doneRoot) { col = 'var(--ok)'; w = 2.2; }
      else if (v === s.active) { col = 'var(--accent)'; w = 2.6; }
      kids.push(svg('line', { x1: nx(p), y1: ny(p), x2: nx(v), y2: ny(v), style: 'stroke:' + col + ';stroke-width:' + w }));
    });

    // tree nodes
    placed.forEach((v) => {
      let stroke = 'var(--line)', tcol = 'var(--ink)', w = 1.8;
      if (s.doneRoot) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; w = 2.4; }
      else if (v === s.active) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; w = 2.8; }
      kids.push(svg('circle', { cx: nx(v), cy: ny(v), r: R, style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + w }));
      kids.push(svg('text', { x: nx(v), y: ny(v), 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NODEV + ';fill:' + tcol }, v));
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
