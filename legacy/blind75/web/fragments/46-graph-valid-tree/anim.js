'use strict';

// Union-find on 5 nodes for Graph Valid Tree. Edges arrive one at a time and get
// fed into a disjoint set: each union merges two colored components, and the parent[]
// strip below mirrors the forest. Four edges build a path that becomes one set (true),
// then a hypothetical fifth edge (0,4) finds both ends already sharing root 4, closing
// a cycle that flashes --bad. Node color = component; --accent = endpoints under test.
registerAnim('p46-dsu', (ctx) => {
  const NODES = [0, 1, 2, 3, 4];
  const POS = { 0: [240, 58], 1: [316, 113], 2: [287, 203], 3: [193, 203], 4: [164, 113] };
  const EDGES = [[0, 1], [2, 3], [1, 2], [3, 4]];   // real edges, in arrival order
  const HYPO = [0, 4];                              // the hypothetical cycle-closing edge

  const LEG = 'font:11px ui-monospace,monospace';
  const VAL = 'font:600 18px ui-monospace,monospace';
  const CELLV = 'font:600 17px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const SMALL = 'font:10px ui-monospace,monospace';
  const BANNER = 'font:600 13px ui-monospace,monospace';
  const COMP = ['var(--ok)', 'var(--warn)', 'var(--accent)'];   // component tints by formation order

  // authored in execution order; parent is the post-operation snapshot for each state.
  // solid = placed edges, dashed = edge under test, walk = strip cells find is climbing,
  // changed = parent cell just rewritten, active = graph nodes to highlight.
  const states = [
    { line: 12, parent: [0, 1, 2, 3, 4], joined: 0, solid: [], dashed: null, active: [],
      caption: 'parent[i] = i: each of the five nodes starts as its own root, five separate sets.' },
    { line: 13, parent: [0, 1, 2, 3, 4], joined: 0, solid: [], dashed: null, active: [],
      caption: 'joined counts the edges that actually merge two sets. it starts at 0.' },

    { line: 15, parent: [0, 1, 2, 3, 4], joined: 0, solid: [], dashed: 0, active: [0, 1],
      caption: 'edge (0,1): find(0) = 0, and find(1) = 1 too, two different roots.' },
    { line: 17, parent: [0, 1, 2, 3, 4], joined: 0, solid: [], dashed: 0, active: [0, 1],
      caption: '0 does not equal 1, so this edge joins two separate sets. no cycle.' },
    { line: 18, parent: [1, 1, 2, 3, 4], joined: 1, solid: [0], dashed: null, active: [0, 1], changed: 0,
      caption: 'union: parent[0] = 1. nodes 0 and 1 are one set now, in green. joined = 1.' },

    { line: 15, parent: [1, 1, 2, 3, 4], joined: 1, solid: [0], dashed: 1, active: [2, 3],
      caption: 'edge (2,3): find(2) = 2, find(3) = 3, both roots of themselves.' },
    { line: 17, parent: [1, 1, 2, 3, 4], joined: 1, solid: [0], dashed: 1, active: [2, 3],
      caption: '2 and 3 differ, no cycle. this forms a second, separate set.' },
    { line: 18, parent: [1, 1, 3, 3, 4], joined: 2, solid: [0, 1], dashed: null, active: [2, 3], changed: 2,
      caption: 'union: parent[2] = 3. {2, 3} is a second component, shown in orange. joined = 2.' },

    { line: 15, parent: [1, 1, 3, 3, 4], joined: 2, solid: [0, 1], dashed: 2, active: [1],
      caption: 'edge (1,2): find(1) = 1, node 1 is its own root.' },
    { line: 16, parent: [1, 1, 3, 3, 4], joined: 2, solid: [0, 1], dashed: 2, active: [2], walk: [2, 3],
      caption: 'find(2) climbs its parent pointer 2 -> 3 and lands on root 3.' },
    { line: 17, parent: [1, 1, 3, 3, 4], joined: 2, solid: [0, 1], dashed: 2, active: [1, 2],
      caption: 'roots 1 and 3 differ: the green {0,1} and orange {2,3} are two distinct sets about to merge.' },
    { line: 18, parent: [1, 3, 3, 3, 4], joined: 3, solid: [0, 1, 2], dashed: null, active: [1, 2], changed: 1,
      caption: 'union: parent[1] = 3. the two groups fuse into one set {0,1,2,3}. joined = 3.' },

    { line: 15, parent: [1, 3, 3, 3, 4], joined: 3, solid: [0, 1, 2], dashed: 3, active: [3, 4],
      caption: 'edge (3,4): find(3) = 3, and find(4) = 4, the last loose node.' },
    { line: 17, parent: [1, 3, 3, 3, 4], joined: 3, solid: [0, 1, 2], dashed: 3, active: [3, 4],
      caption: '3 and 4 differ, no cycle. node 4 is about to attach.' },
    { line: 18, parent: [1, 3, 3, 4, 4], joined: 4, solid: [0, 1, 2, 3], dashed: null, active: [3, 4], changed: 3,
      caption: 'union: parent[3] = 4. node 4 joins, and all five nodes are one component. joined = 4.' },

    { line: 21, parent: [1, 3, 3, 4, 4], joined: 4, solid: [0, 1, 2, 3], dashed: null, active: [], done: true,
      caption: 'joined = 4 equals n - 1 = 4, and no edge ever closed a cycle: one connected component. return true.' },

    { line: 15, parent: [1, 3, 3, 4, 4], joined: 4, solid: [0, 1, 2, 3], dashed: null, active: [0], hypo: true, walk: [0],
      caption: 'now watch the cycle check. suppose a fifth edge (0,4) arrives, and call find(0).' },
    { line: 3, parent: [1, 3, 3, 4, 4], joined: 4, solid: [0, 1, 2, 3], dashed: null, active: [0], hypo: true, walk: [0, 1],
      caption: 'parent[0] = 1, not a root, so climb the parent chain.' },
    { line: 4, parent: [3, 3, 3, 4, 4], joined: 4, solid: [0, 1, 2, 3], dashed: null, active: [0], hypo: true, walk: [0, 3], changed: 0,
      caption: 'path halving: parent[0] = parent[parent[0]] = parent[1] = 3, hopping node 0 to its grandparent.' },
    { line: 7, parent: [3, 3, 3, 4, 4], joined: 4, solid: [0, 1, 2, 3], dashed: null, active: [0, 4], hypo: true, walk: [0, 3, 4],
      caption: 'climb once more, 3 -> 4, a root. find(0) returns 4.' },
    { line: 16, parent: [3, 3, 3, 4, 4], joined: 4, solid: [0, 1, 2, 3], dashed: null, active: [4], hypo: true,
      caption: 'find(4) = 4, already a root.' },
    { line: 17, parent: [3, 3, 3, 4, 4], joined: 4, solid: [0, 1, 2, 3], dashed: null, active: [0, 4], hypo: true, cycle: true,
      caption: 'both ends share root 4, so edge (0,4) closes a cycle. return false. a tree cannot have n edges.' },
  ];

  const W = 480, H = 336;
  const CW = 44, CH = 40, GAP = 10;
  const SX = 240 - (5 * CW + 4 * GAP) / 2;   // strip start x = 110
  const SY = 250;
  const cellX = (i) => SX + i * (CW + GAP);

  function render(s) {
    const kids = [];
    const par = s.parent;

    // derive each node's component root by following parent pointers (read only)
    const rootOf = (x) => { let g = 0; while (par[x] !== x && g < 12) { x = par[x]; ++g; } return x; };
    const roots = NODES.map(rootOf);
    const size = {}, minMember = {};
    NODES.forEach((id, i) => {
      const r = roots[i];
      size[r] = (size[r] || 0) + 1;
      if (minMember[r] === undefined || id < minMember[r]) minMember[r] = id;
    });
    const multi = [...new Set(roots)].filter((r) => size[r] >= 2).sort((a, b) => minMember[a] - minMember[b]);
    const colorOfRoot = {};
    multi.forEach((r, k) => { colorOfRoot[r] = COMP[k % COMP.length]; });
    const compColor = (id) => { const r = roots[id]; return size[r] >= 2 ? colorOfRoot[r] : null; };

    // legend
    kids.push(svg('rect', { x: 12, y: 8, width: 13, height: 13, rx: 3,
      style: 'fill:color-mix(in srgb, var(--ok) 16%, var(--panel));stroke:var(--ok);stroke-width:1.8' }));
    kids.push(svg('text', { x: 30, y: 19, style: LEG + ';fill:var(--muted)' }, 'one set'));
    kids.push(svg('rect', { x: 86, y: 8, width: 13, height: 13, rx: 3,
      style: 'fill:color-mix(in srgb, var(--warn) 16%, var(--panel));stroke:var(--warn);stroke-width:1.8' }));
    kids.push(svg('text', { x: 104, y: 19, style: LEG + ';fill:var(--muted)' }, 'another set'));
    kids.push(svg('line', { x1: 190, y1: 15, x2: 212, y2: 15, style: 'stroke:var(--accent);stroke-width:2.4;stroke-dasharray:6 5' }));
    kids.push(svg('text', { x: 217, y: 19, style: LEG + ';fill:var(--muted)' }, 'under test'));
    kids.push(svg('line', { x1: 300, y1: 15, x2: 322, y2: 15, style: 'stroke:var(--bad);stroke-width:3' }));
    kids.push(svg('text', { x: 327, y: 19, style: LEG + ';fill:var(--muted)' }, 'cycle'));

    // edges (drawn under the nodes)
    const edge = (a, b, col, w, dash) => kids.push(svg('line', {
      x1: POS[a][0], y1: POS[a][1], x2: POS[b][0], y2: POS[b][1],
      style: 'stroke:' + col + ';stroke-width:' + w + (dash ? ';stroke-dasharray:6 5' : '') }));
    EDGES.forEach((e, idx) => {
      if (s.dashed === idx) { edge(e[0], e[1], 'var(--accent)', 2.6, true); return; }
      if (!s.solid.includes(idx)) return;
      edge(e[0], e[1], s.done ? 'var(--ok)' : (compColor(e[0]) || 'var(--muted)'), 2.4, false);
    });
    if (s.hypo) edge(HYPO[0], HYPO[1], s.cycle ? 'var(--bad)' : 'var(--accent)', s.cycle ? 3.2 : 2.6, !s.cycle);

    // nodes
    NODES.forEach((id) => {
      const [x, y] = POS[id];
      const cc = compColor(id);
      let fill = cc ? 'color-mix(in srgb, ' + cc + ' 16%, var(--panel))' : 'var(--panel)';
      let stroke = cc || 'var(--line)', tcol = 'var(--ink)', sw = cc ? 1.8 : 1.6;
      if (s.done) { stroke = 'var(--ok)'; tcol = 'var(--ok)'; sw = 2.6; }
      else if (s.active && s.active.includes(id)) { stroke = 'var(--accent)'; tcol = 'var(--accent)'; sw = 3; }
      if (s.cycle && (id === HYPO[0] || id === HYPO[1])) { stroke = 'var(--bad)'; tcol = 'var(--bad)'; sw = 3; }
      kids.push(svg('circle', { cx: x, cy: y, r: 22, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x, y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, id));
    });

    // parent[] strip label + root-marker key
    kids.push(svg('text', { x: SX - 12, y: SY + CH / 2 + 5, 'text-anchor': 'end', style: LEG + ';fill:var(--muted)' }, 'parent'));
    kids.push(svg('text', { x: 466, y: SY - 6, 'text-anchor': 'end', style: SMALL + ';fill:var(--muted)' }, 'dot = set root'));

    // parent[] cells
    par.forEach((pv, i) => {
      const cx = cellX(i);
      const cc = compColor(i);
      let fill = cc ? 'color-mix(in srgb, ' + cc + ' 13%, var(--panel))' : 'var(--panel)';
      let stroke = 'var(--line)', sw = 1.4;
      if (s.walk && s.walk.includes(i)) { stroke = 'var(--accent)'; sw = 2; }
      if (s.changed === i) { stroke = 'var(--accent)'; sw = 2.6; fill = 'color-mix(in srgb, var(--accent) 16%, var(--panel))'; }
      kids.push(svg('rect', { x: cx, y: SY, width: CW, height: CH, rx: 6, style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cx + CW / 2, y: SY + CH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CELLV + ';fill:var(--ink)' }, pv));
      if (par[i] === i) kids.push(svg('circle', { cx: cx + CW / 2, cy: SY - 6, r: 3, style: 'fill:var(--muted)' }));
      kids.push(svg('text', { x: cx + CW / 2, y: SY + CH + 15, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, i));
    });

    // bottom row: running counters (left) and verdict (center)
    kids.push(svg('text', { x: 14, y: 326, style: LEG + ';fill:var(--muted)' }, 'n = 5   joined = ' + s.joined));
    if (s.done) kids.push(svg('text', { x: 240, y: 326, 'text-anchor': 'middle', style: BANNER + ';fill:var(--ok)' }, 'valid tree'));
    else if (s.cycle) kids.push(svg('text', { x: 240, y: 326, 'text-anchor': 'middle', style: BANNER + ';fill:var(--bad)' }, 'not a tree: cycle'));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
