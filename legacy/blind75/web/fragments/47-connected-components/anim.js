'use strict';

// Union-find countdown over 6 nodes. count badge starts at 6, one per node. Each edge
// resolves both endpoints' roots (line 16), the gate ra == rb decides (line 18): different
// roots -> union (line 19) and count drops (line 20), same root -> a dimmed no-op. The
// parent[] strip below mirrors the array the real code mutates, path compression included.
registerAnim('p47-count', () => {
  const N = 6;
  const EDGES = [[0, 1], [1, 2], [0, 2], [3, 4], [4, 5]];   // 0-2 is the redundant no-op
  const P = {                                               // hand-placed for two clear clusters
    0: [150, 150], 1: [262, 132], 2: [206, 238],            // left triangle {0,1,2}
    3: [402, 132], 4: [502, 186], 5: [432, 258],            // right path {3,4,5}
  };
  const R = 24;

  const tint = (v, p) => 'color-mix(in srgb, ' + v + ' ' + p + '%, var(--panel))';
  const rootOf = (par, x) => { let y = x; while (par[y] !== y) y = par[y]; return y; };

  const LBL = 'font:11px ui-monospace,monospace';
  const NUM = 'font:700 20px ui-monospace,monospace';
  const CHIP = 'font:600 12px ui-monospace,monospace';

  // run the real algorithm, one snapshot per code line executed
  function buildStates() {
    const states = [];
    const parent = [];
    for (let i = 0; i < N; ++i) parent[i] = i;
    const find = (x) => { while (parent[x] !== x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x; };
    let count = N;
    const status = EDGES.map(() => 'pending');   // pending | active | merged | noop
    const snap = (o) => Object.assign({ parent: parent.slice(), count, status: status.slice(), changed: [] }, o);

    states.push(snap({ line: 13, ei: null, active: null, ra: null, rb: null,
      caption: 'parent[i] = i. every node starts as its own root, six singleton groups.' }));
    states.push(snap({ line: 14, ei: null, active: null, ra: null, rb: null,
      caption: 'count starts at n = 6, one component per node. each true merge knocks it down.' }));

    for (let ei = 0; ei < EDGES.length; ++ei) {
      const a = EDGES[ei][0], b = EDGES[ei][1];
      status[ei] = 'active';
      const before = parent.slice();
      const ra = find(a), rb = find(b);
      const changed = [];
      for (let k = 0; k < N; ++k) if (parent[k] !== before[k]) changed.push(k);
      const flat = changed.length ? ' find flattens node ' + changed.join(', ') + ' onto the root as it climbs.' : '';
      states.push(snap({ line: 16, ei, active: [a, b], ra, rb, changed,
        caption: 'edge ' + a + '-' + b + ': find each root. find(' + a + ') = ' + ra + ', find(' + b + ') = ' + rb + '.' + flat }));
      if (ra === rb) {
        status[ei] = 'noop';
        states.push(snap({ line: 18, ei, active: [a, b], ra, rb,
          caption: 'both roots are ' + ra + '. ' + a + ' and ' + b + ' already share a group, so continue and the count holds at ' + count + '.' }));
      } else {
        states.push(snap({ line: 18, ei, active: [a, b], ra, rb,
          caption: 'roots ' + ra + ' and ' + rb + ' differ, so this edge really joins two groups.' }));
        parent[ra] = rb;
        status[ei] = 'merged';
        states.push(snap({ line: 19, ei, active: [a, b], ra, rb, changed: [ra],
          caption: 'union: parent[' + ra + '] = ' + rb + '. root ' + ra + ' now hangs under ' + rb + '.' }));
        count -= 1;
        states.push(snap({ line: 20, ei, active: [a, b], ra, rb,
          caption: 'two groups became one, so the count drops to ' + count + '.' }));
      }
    }
    states.push(snap({ line: 22, ei: null, active: null, ra: null, rb: null, done: true,
      caption: 'every edge processed. return count = ' + count + ', two components: {0,1,2} and {3,4,5}.' }));
    return states;
  }

  function render(s) {
    const W = 600, H = 372;
    const kids = [];

    // legend across the top
    const legend = [['current', 'var(--accent)'], ['merged', 'var(--ok)'], ['skipped', 'var(--muted)']];
    let lx = 18;
    legend.forEach(([txt, col]) => {
      kids.push(svg('line', { x1: lx, y1: 14, x2: lx + 18, y2: 14, style: 'stroke:' + col + ';stroke-width:3' }));
      kids.push(svg('text', { x: lx + 24, y: 18, style: LBL + ';fill:var(--muted)' }, txt));
      lx += txt.length * 7 + 58;
    });

    // count badge, top-left
    const badgeCol = s.done ? 'var(--ok)' : 'var(--accent)';
    kids.push(svg('rect', { x: 16, y: 40, width: 120, height: 54, rx: 9, style: 'fill:' + tint(badgeCol, 12) + ';stroke:' + badgeCol + ';stroke-width:1.8' }));
    kids.push(svg('text', { x: 30, y: 60, style: LBL + ';fill:var(--muted)' }, 'components'));
    kids.push(svg('text', { x: 30, y: 88, style: NUM + ';fill:' + badgeCol }, String(s.count)));

    // roots readout while an edge is being processed
    if (s.ei != null && !s.done && s.active) {
      const a = s.active[0], b = s.active[1];
      const same = s.ra === s.rb;
      const rc = same ? 'var(--muted)' : 'var(--accent)';
      kids.push(svg('text', { x: 156, y: 52, style: LBL + ';fill:var(--muted)' }, 'edge ' + a + '-' + b));
      const chip = (x, label) => {
        kids.push(svg('rect', { x, y: 58, width: 118, height: 26, rx: 6, style: 'fill:' + tint(rc, 12) + ';stroke:' + rc + ';stroke-width:1.5' }));
        kids.push(svg('text', { x: x + 59, y: 75, 'text-anchor': 'middle', style: CHIP + ';fill:' + rc }, label));
      };
      chip(156, 'root ' + a + ' = ' + s.ra);
      kids.push(svg('text', { x: 288, y: 78, 'text-anchor': 'middle', style: 'font:700 18px ui-monospace,monospace;fill:' + rc }, same ? '=' : '≠'));
      chip(302, 'root ' + b + ' = ' + s.rb);
      kids.push(svg('text', { x: 434, y: 75, style: CHIP + ';fill:' + rc }, same ? 'skip' : 'merge'));
    }

    // edges, drawn under the nodes
    EDGES.forEach((e, idx) => {
      const st = s.status[idx];
      let col = 'var(--line)', w = 1.4, dash = '';
      if (st === 'active') { col = 'var(--accent)'; w = 3; }
      else if (st === 'merged') { col = 'var(--ok)'; w = 2.6; }
      else if (st === 'noop') { col = 'var(--muted)'; w = 1.6; dash = '5 4'; }
      const p1 = P[e[0]], p2 = P[e[1]];
      const dx = p2[0] - p1[0], dy = p2[1] - p1[1], len = Math.hypot(dx, dy);
      const ux = dx / len, uy = dy / len, t = R + 2;
      kids.push(svg('line', { x1: p1[0] + ux * t, y1: p1[1] + uy * t, x2: p2[0] - ux * t, y2: p2[1] - uy * t,
        style: 'stroke:' + col + ';stroke-width:' + w + (dash ? ';stroke-dasharray:' + dash : '') }));
    });

    // nodes: active endpoints accent, settled (group size > 1) ok, lone node neutral
    for (let i = 0; i < N; ++i) {
      const isActive = s.active && (s.active[0] === i || s.active[1] === i);
      const r = rootOf(s.parent, i);
      let size = 0;
      for (let j = 0; j < N; ++j) if (rootOf(s.parent, j) === r) ++size;
      const settled = size > 1;
      const col = isActive ? 'var(--accent)' : settled ? 'var(--ok)' : 'var(--line)';
      const fill = isActive ? tint('var(--accent)', 16) : settled ? tint('var(--ok)', 12) : 'var(--panel)';
      const txtCol = isActive ? 'var(--accent)' : settled ? 'var(--ok)' : 'var(--ink)';
      kids.push(svg('circle', { cx: P[i][0], cy: P[i][1], r: R,
        style: 'fill:' + fill + ';stroke:' + col + ';stroke-width:' + (isActive ? 3 : settled ? 2.2 : 1.5) }));
      kids.push(svg('text', { x: P[i][0], y: P[i][1], 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: NUM + ';fill:' + txtCol }, String(i)));
    }

    if (s.done) {
      kids.push(svg('text', { x: 320, y: 292, 'text-anchor': 'middle', style: 'font:600 13px ui-monospace,monospace;fill:var(--ok)' }, '2 connected components'));
    }

    // parent[] strip along the bottom
    const stripY = 304, cellW = 60, pitch = 80, x0 = 100;
    kids.push(svg('text', { x: 18, y: stripY + 27, style: 'font:600 12px ui-monospace,monospace;fill:var(--muted)' }, 'parent'));
    for (let i = 0; i < N; ++i) {
      const cx = x0 + i * pitch, mid = cx + cellW / 2;
      const isRoot = s.parent[i] === i;
      const isChanged = s.changed && s.changed.indexOf(i) !== -1;
      const col = isChanged ? 'var(--accent)' : isRoot ? 'var(--ok)' : 'var(--line)';
      const fill = isChanged ? tint('var(--accent)', 14) : 'var(--panel)';
      kids.push(svg('text', { x: mid, y: stripY - 6, 'text-anchor': 'middle', style: LBL + ';fill:var(--muted)' }, String(i)));
      kids.push(svg('rect', { x: cx, y: stripY, width: cellW, height: 42, rx: 6,
        style: 'fill:' + fill + ';stroke:' + col + ';stroke-width:' + (isChanged || isRoot ? 2 : 1.2) }));
      kids.push(svg('text', { x: mid, y: stripY + 21, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: NUM + ';fill:' + (isChanged ? 'var(--accent)' : isRoot ? 'var(--ok)' : 'var(--ink)') }, String(s.parent[i])));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
