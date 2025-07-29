'use strict';

// Clone the 4-node cycle 1-2-3-4 with DFS + a done map. The ORIGINAL sits on the
// left, the CLONE materializes on the right, and the old->new map fills in the
// middle. The lesson is line 7 (record BEFORE recursing) and line 5 (a back-edge
// finds the node already in the map and reuses its copy, no re-clone, no loop).
registerAnim('p43-clone', (ctx) => {
  const R = 22;
  const OPOS = { 1: [90, 130], 2: [250, 130], 3: [250, 290], 4: [90, 290] };   // original
  const CPOS = { 1: [470, 130], 2: [630, 130], 3: [630, 290], 4: [470, 290] }; // clone
  const OEDGES = [[1, 2], [2, 3], [3, 4], [1, 4]];   // undirected input edges
  const MAPX = 300, MAPW = 122, MAPY = 118, RH = 30;

  const VAL = 'font:600 18px ui-monospace,monospace';
  const LBL = 'font:600 12px ui-monospace,monospace;fill:var(--muted)';
  const LEG = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const MAP = 'font:600 13px ui-monospace,monospace';
  const prime = (v) => v + '′';

  // faithful trace of dfs(1) on adj 1:[2,4] 2:[1,3] 3:[2,4] 4:[1,3]
  function buildStates() {
    const S = [];
    const created = [], mapRows = [], cedges = [], settled = [];
    const push = (o) => S.push(Object.assign({
      created: created.slice(), mapRows: mapRows.slice(),
      cedges: cedges.map((e) => e.slice()), settled: settled.slice(),
      active: null, trav: null, hitRows: [], flashEdges: [], phase: '',
    }, o));

    push({ line: 15, active: 1, caption: 'clone_graph(node 1): the entry is not null, so we clone it.' });
    push({ line: 16, caption: 'make an empty done map, old node to new copy. it doubles as the visited set.' });
    push({ line: 17, active: 1, caption: 'kick off the recursion: dfs(node 1).' });

    // dfs(1)
    push({ line: 5, active: 1, phase: 'look', caption: 'dfs(node 1): the map has no entry for node 1, so we do not return early.' });
    created.push(1);
    push({ line: 6, active: 1, phase: 'create', caption: "allocate copy 1′, a fresh node holding val 1 with an empty neighbor list." });
    mapRows.push(1);
    push({ line: 7, active: 1, phase: 'record', hitRows: [1], caption: 'record done[node 1] = 1′ now, BEFORE touching neighbors. this turns any cycle back to node 1 into a lookup.' });
    push({ line: 8, active: 1, caption: "walk node 1's neighbors: 2, then 4." });

    // neighbor 2 -> recurse (tree edge)
    push({ line: 9, active: 2, trav: [1, 2], caption: 'first neighbor is 2, not cloned yet. recurse: dfs(node 2).' });
    created.push(2);
    push({ line: 6, active: 2, phase: 'create', caption: 'node 2 misses the map, so allocate copy 2′.' });
    mapRows.push(2);
    push({ line: 7, active: 2, phase: 'record', hitRows: [2], caption: 'record done[node 2] = 2′ before recursing.' });

    // neighbor 1 of 2 -> HIT (the money moment)
    cedges.push([2, 1]);
    push({ line: 5, active: 2, phase: 'hit', trav: [2, 1], hitRows: [1], flashEdges: [[2, 1]],
      caption: "node 2's neighbor 1 IS in the map: return copy 1′, no new node. the back-edge became a lookup, not an infinite descent. wire 2′ to 1′." });

    // neighbor 3 of 2 -> recurse (tree edge)
    push({ line: 9, active: 3, trav: [2, 3], caption: "node 2's next neighbor is 3. recurse: dfs(node 3)." });
    created.push(3);
    push({ line: 6, active: 3, phase: 'create', caption: 'node 3 misses, allocate copy 3′.' });
    mapRows.push(3);
    push({ line: 7, active: 3, phase: 'record', hitRows: [3], caption: 'record done[node 3] = 3′.' });

    // neighbor 2 of 3 -> HIT
    cedges.push([3, 2]);
    push({ line: 5, active: 3, phase: 'hit', trav: [3, 2], hitRows: [2], flashEdges: [[3, 2]],
      caption: "node 3's neighbor 2 is already in the map: return 2′, wire 3′ to 2′, no clone." });

    // neighbor 4 of 3 -> recurse (tree edge)
    push({ line: 9, active: 4, trav: [3, 4], caption: "node 3's next neighbor is 4. recurse: dfs(node 4)." });
    created.push(4);
    push({ line: 6, active: 4, phase: 'create', caption: 'node 4 misses, allocate copy 4′.' });
    mapRows.push(4);
    push({ line: 7, active: 4, phase: 'record', hitRows: [4], caption: 'record done[node 4] = 4′. the map now holds all four nodes.' });

    // neighbors 1 and 3 of 4 -> both HIT
    cedges.push([4, 1]); cedges.push([4, 3]);
    push({ line: 5, active: 4, phase: 'hit', hitRows: [1, 3], flashEdges: [[4, 1], [4, 3]],
      caption: "node 4's neighbors 1 and 3 are both in the map: return 1′ and 3′, wire 4′ to each, no new nodes." });

    // return 4, node 3 wires the forward edge 3'->4'
    settled.push(4); cedges.push([3, 4]);
    push({ line: 11, active: 3, phase: 'return', flashEdges: [[3, 4]], caption: "node 4 is done, return 4′. node 3 resumes and wires 3′ to 4′." });

    // unwind: node 3 returns 3', node 2 wires 2'->3' and returns 2'
    settled.push(3); cedges.push([2, 3]);
    settled.push(2); cedges.push([1, 2]);
    push({ line: 11, active: 1, phase: 'return', flashEdges: [[2, 3], [1, 2]],
      caption: "node 3 returns 3′ (node 2 wires 2′ to 3′). node 2 returns 2′ (node 1 wires 1′ to 2′)." });

    // neighbor 4 of 1 -> HIT
    cedges.push([1, 4]);
    push({ line: 5, active: 1, phase: 'hit', trav: [1, 4], hitRows: [4], flashEdges: [[1, 4]],
      caption: "back in node 1's loop, neighbor 4 is in the map: return 4′, wire 1′ to 4′. the clone's edges now mirror the original." });

    // return 1, done
    settled.push(1);
    push({ line: 11, phase: 'done', caption: 'node 1 returns 1′. clone_graph hands back a deep copy: four new nodes, every edge rebuilt.' });

    return S;
  }

  // directed clone edge with an arrowhead, offset to one side so the two
  // opposing directions between a pair sit as parallel arrows.
  function cloneArrow(a, b, color, w) {
    const [ax, ay] = CPOS[a], [bx, by] = CPOS[b];
    let dx = bx - ax, dy = by - ay;
    const len = Math.hypot(dx, dy); dx /= len; dy /= len;
    const px = -dy, py = dx, off = 6;                 // perpendicular shift
    const sx = ax + dx * R + px * off, sy = ay + dy * R + py * off;
    const ex = bx - dx * R + px * off, ey = by - dy * R + py * off;
    const ah = 9, aw = 4.5;
    const h1x = ex - dx * ah - px * aw, h1y = ey - dy * ah - py * aw;
    const h2x = ex - dx * ah + px * aw, h2y = ey - dy * ah + py * aw;
    return [
      svg('line', { x1: sx, y1: sy, x2: ex, y2: ey, style: 'stroke:' + color + ';stroke-width:' + w }),
      svg('polygon', { points: ex + ',' + ey + ' ' + h1x + ',' + h1y + ' ' + h2x + ',' + h2y, style: 'fill:' + color }),
    ];
  }

  function render(s) {
    const W = 720, H = 360;
    const out = [];
    const has = (arr, v) => arr.indexOf(v) !== -1;
    const flashKeys = new Set(s.flashEdges.map((e) => e[0] + '-' + e[1]));

    // legend
    const leg = [['active', 'var(--accent)'], ['cloned / done', 'var(--ok)'], ['map hit, no re-clone', 'var(--warn)']];
    let lx = 16;
    leg.forEach(([txt, c]) => {
      out.push(svg('circle', { cx: lx, cy: 22, r: 6, style: 'fill:var(--panel);stroke:' + c + ';stroke-width:2.5' }));
      out.push(svg('text', { x: lx + 12, y: 26, style: LEG }, txt));
      lx += txt.length * 7 + 42;
    });

    // cluster captions
    out.push(svg('text', { x: 170, y: 78, 'text-anchor': 'middle', style: LBL }, 'original'));
    out.push(svg('text', { x: 550, y: 78, 'text-anchor': 'middle', style: LBL }, 'clone'));

    // original edges (undirected, plain lines), highlight the traversed one
    const travKey = s.trav ? [s.trav[0], s.trav[1]].sort().join('-') : null;
    OEDGES.forEach(([a, b]) => {
      const on = travKey === [a, b].sort().join('-');
      const [ax, ay] = OPOS[a], [bx, by] = OPOS[b];
      let dx = bx - ax, dy = by - ay; const len = Math.hypot(dx, dy); dx /= len; dy /= len;
      out.push(svg('line', { x1: ax + dx * R, y1: ay + dy * R, x2: bx - dx * R, y2: by - dy * R,
        style: 'stroke:' + (on ? 'var(--accent)' : 'var(--line)') + ';stroke-width:' + (on ? 3 : 1.6) }));
    });

    // clone edges (directed arrows), added as push_back happens
    s.cedges.forEach(([a, b]) => {
      const flash = flashKeys.has(a + '-' + b);
      cloneArrow(a, b, flash ? 'var(--warn)' : 'var(--ok)', flash ? 3.2 : 2).forEach((n) => out.push(n));
    });

    // node stroke/text color by role
    const strokeFor = (v, isClone) => {
      if (s.phase === 'hit' && has(s.hitRows, v)) return 'var(--warn)';
      if (has(s.settled, v)) return 'var(--ok)';
      if (s.active === v) return 'var(--accent)';
      return isClone ? 'var(--line)' : 'var(--line)';
    };

    // original nodes
    [1, 2, 3, 4].forEach((v) => {
      const [x, y] = OPOS[v], col = strokeFor(v, false);
      const solid = col !== 'var(--line)';
      out.push(svg('circle', { cx: x, cy: y, r: R, style: 'fill:var(--panel);stroke:' + col + ';stroke-width:' + (solid ? 3 : 1.6) }));
      out.push(svg('text', { x, y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + (solid ? col : 'var(--ink)') }, v));
    });

    // clone nodes (only the ones created so far)
    s.created.forEach((v) => {
      const [x, y] = CPOS[v], col = strokeFor(v, true);
      const solid = col !== 'var(--line)';
      out.push(svg('circle', { cx: x, cy: y, r: R, style: 'fill:var(--panel);stroke:' + col + ';stroke-width:' + (solid ? 3 : 1.6) }));
      out.push(svg('text', { x, y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + (solid ? col : 'var(--ink)') }, prime(v)));
    });

    // the done map, filling in the middle
    const rows = s.mapRows.length;
    out.push(svg('rect', { x: MAPX, y: MAPY, width: MAPW, height: 30 + Math.max(rows, 1) * RH, rx: 6,
      style: 'fill:var(--panel);stroke:var(--line);stroke-width:1.4' }));
    out.push(svg('text', { x: MAPX + MAPW / 2, y: MAPY + 20, 'text-anchor': 'middle', style: 'font:600 11px ui-monospace,monospace;fill:var(--muted)' }, 'done  ·  old → new'));
    out.push(svg('line', { x1: MAPX, y1: MAPY + 30, x2: MAPX + MAPW, y2: MAPY + 30, style: 'stroke:var(--line);stroke-width:1' }));
    if (rows === 0) {
      out.push(svg('text', { x: MAPX + MAPW / 2, y: MAPY + 30 + RH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: 'font:italic 11px ui-monospace,monospace;fill:var(--muted)' }, 'empty'));
    }
    s.mapRows.forEach((v, i) => {
      const ry = MAPY + 30 + i * RH;
      const flash = has(s.hitRows, v);
      if (flash) {
        out.push(svg('rect', { x: MAPX + 1, y: ry, width: MAPW - 2, height: RH,
          style: 'fill:color-mix(in srgb, var(--warn) 22%, var(--panel))' }));
      }
      const col = flash ? 'var(--warn)' : 'var(--ink)';
      out.push(svg('text', { x: MAPX + 34, y: ry + RH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: MAP + ';fill:' + col }, v));
      out.push(svg('text', { x: MAPX + MAPW / 2, y: ry + RH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: 'font:12px ui-monospace,monospace;fill:var(--muted)' }, '→'));
      out.push(svg('text', { x: MAPX + MAPW - 34, y: ry + RH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: MAP + ';fill:' + col }, prime(v)));
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, out);
  }

  return { states: buildStates(), render };
});
