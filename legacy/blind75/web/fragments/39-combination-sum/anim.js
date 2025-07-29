'use strict';

// Combination Sum decision tree for candidates [2, 3, 7], target 7. Each node is a
// subproblem holding its REMAINING target, each edge is a candidate added (+2 / +3 / +7).
// The tree grows in DFS order: take-again descends from the same index (reuse), moving on
// advances the loop. Overshoot branches are pruned in --bad, the two paths that reach
// remaining 0 lock in as solutions in --ok, and the path strip up top tracks the walk.
registerAnim('p39-tree', (ctx) => {
  const NODES = {
    R: { x: 320, y: 110, rem: 7 },
    A: { x: 189, y: 182, rem: 5 }, F: { x: 355, y: 182, rem: 4 }, H: { x: 450, y: 182, rem: 0 },
    B: { x: 118, y: 254, rem: 3 }, E: { x: 260, y: 254, rem: 2 }, G: { x: 355, y: 254, rem: 1 },
    C: { x: 70, y: 326, rem: 1 }, D: { x: 165, y: 326, rem: 0 },
  };
  const EDGE = { A: ['R', 2], F: ['R', 3], H: ['R', 7], B: ['A', 2], E: ['A', 3], G: ['F', 3], C: ['B', 2], D: ['B', 3] };
  const SOL_PATH = { D: [2, 2, 3], H: [7] };

  const LEG = 'font:11px ui-monospace,monospace';
  const NVAL = 'font:600 17px ui-monospace,monospace';
  const EDG = 'font:11px ui-monospace,monospace';
  const STUB = 'font:600 11px ui-monospace,monospace';
  const SLAB = 'font:11px ui-monospace,monospace';
  const CELL = 'font:600 16px ui-monospace,monospace';
  const TAG = 'font:600 10px ui-monospace,monospace';

  const mix = (c, p) => 'color-mix(in srgb, ' + c + ' ' + p + '%, transparent)';

  // grown = nodes revealed so far (DFS prefix); dead / sol are cumulative; stubs are the
  // overshoot branches pruned in this step; each state names the line it just executed.
  const RABCD = ['R', 'A', 'B', 'C', 'D'];
  const states = [
    { line: 8, active: 'R', path: [], grown: ['R'], dead: [], sol: [], stubs: [],
      caption: 'search starts at index 0. loop the candidates from there: i = 0 is 2, and 2 is not greater than the target 7.' },
    { line: 12, active: 'R', path: [2], grown: ['R'], dead: [], sol: [], stubs: [],
      caption: '2 fits, so push it onto the path. path [2].' },
    { line: 13, active: 'A', path: [2], grown: ['R', 'A'], dead: [], sol: [], stubs: [],
      caption: 'recurse into target 5 with the start index still 0. keeping the index is exactly what lets 2 be reused.' },
    { line: 13, active: 'B', path: [2, 2], grown: ['R', 'A', 'B'], dead: [], sol: [], stubs: [],
      caption: 'at target 5, take 2 again: path [2, 2], remaining 3.' },
    { line: 13, active: 'C', path: [2, 2, 2], grown: RABCD.slice(0, 4), dead: [], sol: [], stubs: [],
      caption: 'take a third 2: path [2, 2, 2], remaining 1.' },
    { line: 9, active: 'C', path: [2, 2, 2], grown: RABCD.slice(0, 4), dead: ['C'], sol: [],
      stubs: [{ at: 'C', val: 2 }, { at: 'C', val: 3 }, { at: 'C', val: 7 }],
      caption: 'at remaining 1 every candidate is larger, so all three branches overshoot. C is a dead end.' },
    { line: 14, active: 'B', path: [2, 2], grown: RABCD.slice(0, 4), dead: ['C'], sol: [], stubs: [],
      caption: 'pop the third 2, back at [2, 2]. the loop advances to i = 1, candidate 3.' },
    { line: 13, active: 'D', path: [2, 2, 3], grown: RABCD, dead: ['C'], sol: [], stubs: [],
      caption: '3 fits under remaining 3: path [2, 2, 3], remaining 0.' },
    { line: 4, active: 'D', path: [2, 2, 3], grown: RABCD, dead: ['C'], sol: [], stubs: [],
      caption: 'remaining is 0, so this path already sums to the target 7.' },
    { line: 5, active: 'D', path: [2, 2, 3], grown: RABCD, dead: ['C'], sol: ['D'], stubs: [],
      caption: 'record [2, 2, 3]. first combination locked in.' },
    { line: 14, active: 'B', path: [2, 2], grown: RABCD, dead: ['C'], sol: ['D'], stubs: [],
      caption: 'pop 3, back at [2, 2]. the last candidate is i = 2, which is 7.' },
    { line: 9, active: 'B', path: [2, 2], grown: RABCD, dead: ['C'], sol: ['D'], stubs: [{ at: 'B', val: 7 }],
      caption: '7 is greater than remaining 3, pruned. B has no candidates left, so it returns.' },
    { line: 14, active: 'A', path: [2], grown: RABCD, dead: ['C'], sol: ['D'], stubs: [],
      caption: 'pop back to [2], remaining 5. advance to i = 1, candidate 3.' },
    { line: 13, active: 'E', path: [2, 3], grown: RABCD.concat('E'), dead: ['C'], sol: ['D'], stubs: [],
      caption: 'take 3: path [2, 3], remaining 2.' },
    { line: 9, active: 'E', path: [2, 3], grown: RABCD.concat('E'), dead: ['C', 'E'], sol: ['D'],
      stubs: [{ at: 'E', val: 3 }, { at: 'E', val: 7 }],
      caption: 'remaining 2, but 3 and 7 both overshoot. E is a dead end.' },
    { line: 9, active: 'A', path: [2], grown: RABCD.concat('E'), dead: ['C', 'E'], sol: ['D'], stubs: [{ at: 'A', val: 7 }],
      caption: 'back at [2], the last candidate 7 overshoots 5, pruned. A returns.' },
    { line: 14, active: 'R', path: [], grown: RABCD.concat('E'), dead: ['C', 'E'], sol: ['D'], stubs: [],
      caption: 'pop back to the root, remaining 7. advance to i = 1, candidate 3. start is now 1, so 2 is skipped, and that is what blocks permutations like [3, 2, 2].' },
    { line: 13, active: 'F', path: [3], grown: RABCD.concat('E', 'F'), dead: ['C', 'E'], sol: ['D'], stubs: [],
      caption: 'take 3: path [3], remaining 4.' },
    { line: 13, active: 'G', path: [3, 3], grown: RABCD.concat('E', 'F', 'G'), dead: ['C', 'E'], sol: ['D'], stubs: [],
      caption: 'take 3 again: path [3, 3], remaining 1.' },
    { line: 9, active: 'G', path: [3, 3], grown: RABCD.concat('E', 'F', 'G'), dead: ['C', 'E', 'G'], sol: ['D'],
      stubs: [{ at: 'G', val: 3 }, { at: 'G', val: 7 }],
      caption: 'remaining 1, both 3 and 7 overshoot. G is a dead end.' },
    { line: 9, active: 'F', path: [3], grown: RABCD.concat('E', 'F', 'G'), dead: ['C', 'E', 'G'], sol: ['D'], stubs: [{ at: 'F', val: 7 }],
      caption: 'back at [3], candidate 7 overshoots 4, pruned. F returns.' },
    { line: 13, active: 'H', path: [7], grown: RABCD.concat('E', 'F', 'G', 'H'), dead: ['C', 'E', 'G'], sol: ['D'], stubs: [],
      caption: 'pop back to the root, then i = 2: take 7. path [7], remaining 0.' },
    { line: 4, active: 'H', path: [7], grown: RABCD.concat('E', 'F', 'G', 'H'), dead: ['C', 'E', 'G'], sol: ['D'], stubs: [],
      caption: 'remaining is 0 again.' },
    { line: 5, active: 'H', path: [7], grown: RABCD.concat('E', 'F', 'G', 'H'), dead: ['C', 'E', 'G'], sol: ['D', 'H'], stubs: [],
      caption: 'record [7]. both combinations are found: [2, 2, 3] and [7].' },
  ];

  const NSTYLE = {
    sol: { fill: mix('var(--ok)', 16), stroke: 'var(--ok)', tcol: 'var(--ok)', w: 2.6 },
    dead: { fill: mix('var(--bad)', 10), stroke: 'var(--bad)', tcol: 'var(--muted)', w: 2 },
    active: { fill: 'var(--panel)', stroke: 'var(--accent)', tcol: 'var(--accent)', w: 2.8 },
    norm: { fill: 'var(--panel)', stroke: 'var(--line)', tcol: 'var(--ink)', w: 1.6 },
  };
  const nstat = (id, s) => s.sol.includes(id) ? 'sol' : s.dead.includes(id) ? 'dead' : s.active === id ? 'active' : 'norm';

  function render(s) {
    const W = 560, H = 412;
    const kids = [];

    // legend across the top
    const leg = [['exploring', 'var(--accent)', 16], ['solution', 'var(--ok)', 150], ['overshoot pruned', 'var(--bad)', 260]];
    leg.forEach(([t, c, x]) => {
      kids.push(svg('circle', { cx: x + 5, cy: 14, r: 5, style: 'fill:none;stroke:' + c + ';stroke-width:2' }));
      kids.push(svg('text', { x: x + 15, y: 18, style: LEG + ';fill:var(--muted)' }, t));
    });

    // path strip: the combination being built, with its running sum against target 7
    const SY = 40, CW = 30, GAP = 6, cy = SY + 14;
    kids.push(svg('text', { x: 16, y: cy + 4, style: SLAB + ';fill:var(--muted)' }, 'path'));
    let px = 52;
    if (s.path.length === 0) {
      kids.push(svg('rect', { x: px, y: SY + 4, width: CW, height: 20, rx: 5, style: 'fill:none;stroke:var(--line);stroke-dasharray:3 3' }));
      kids.push(svg('text', { x: px + CW / 2, y: cy + 5, 'text-anchor': 'middle', style: CELL + ';fill:var(--muted)' }, '·'));
      px += CW + GAP;
    } else {
      s.path.forEach((v) => {
        kids.push(svg('rect', { x: px, y: SY + 4, width: CW, height: 20, rx: 5, style: 'fill:' + mix('var(--accent)', 12) + ';stroke:var(--accent)' }));
        kids.push(svg('text', { x: px + CW / 2, y: cy + 5, 'text-anchor': 'middle', style: CELL + ';fill:var(--ink)' }, v));
        px += CW + GAP;
      });
    }
    const sum = s.path.reduce((a, b) => a + b, 0);
    const scol = sum === 7 ? 'var(--ok)' : 'var(--muted)';
    kids.push(svg('text', { x: px + 6, y: cy + 4, style: SLAB + ';fill:' + scol }, 'sum ' + sum + ' / 7'));

    // solutions collected so far
    const found = s.sol.map((id) => '[' + SOL_PATH[id].join(',') + ']');
    kids.push(svg('text', { x: 372, y: cy + 4, style: SLAB + ';fill:' + (found.length ? 'var(--ok)' : 'var(--muted)') },
      'found  ' + (found.length ? found.join('   ') : '—')));

    // tree edges (parent -> child), labelled with the candidate added
    s.grown.forEach((id) => {
      if (id === 'R') return;
      const [p, val] = EDGE[id];
      const pn = NODES[p], cn = NODES[id], st = nstat(id, s);
      let col = 'var(--line)', w = 1.6;
      if (st === 'sol') { col = 'var(--ok)'; w = 2.4; }
      else if (st === 'active') { col = 'var(--accent)'; w = 2.6; }
      else if (st === 'dead') { col = mix('var(--bad)', 45); }
      kids.push(svg('line', { x1: pn.x, y1: pn.y + 20, x2: cn.x, y2: cn.y - 20, style: 'stroke:' + col + ';stroke-width:' + w }));
      const mxp = (pn.x + cn.x) / 2, myp = (pn.y + cn.y) / 2;
      kids.push(svg('rect', { x: mxp - 10, y: myp - 8, width: 20, height: 15, rx: 3, style: 'fill:var(--panel)' }));
      kids.push(svg('text', { x: mxp, y: myp + 3, 'text-anchor': 'middle', style: EDG + ';fill:' + (st === 'norm' ? 'var(--muted)' : col) }, '+' + val));
    });

    // tree nodes, each showing its remaining target
    s.grown.forEach((id) => {
      const n = NODES[id], st = nstat(id, s), sty = NSTYLE[st];
      kids.push(svg('circle', { cx: n.x, cy: n.y, r: 20, style: 'fill:' + sty.fill + ';stroke:' + sty.stroke + ';stroke-width:' + sty.w }));
      kids.push(svg('text', { x: n.x, y: n.y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NVAL + ';fill:' + sty.tcol }, n.rem));
      if (id === 'R') kids.push(svg('text', { x: n.x, y: n.y - 27, 'text-anchor': 'middle', style: TAG + ';fill:var(--muted)' }, 'target'));
      if (st === 'sol') kids.push(svg('text', { x: n.x, y: n.y - 26, 'text-anchor': 'middle', style: TAG + ';fill:var(--ok)' }, '✓ solution'));
    });

    // overshoot stubs: dead leaves fan downward, an internal prune points right
    const grp = {};
    s.stubs.forEach((st) => { (grp[st.at] = grp[st.at] || []).push(st.val); });
    Object.keys(grp).forEach((at) => {
      const n = NODES[at], vals = grp[at], down = s.dead.includes(at);
      if (down) {
        const k = vals.length;
        vals.forEach((v, idx) => {
          const ex = n.x + (idx - (k - 1) / 2) * 30, ey = n.y + 50;
          kids.push(svg('line', { x1: n.x, y1: n.y + 20, x2: ex, y2: ey, style: 'stroke:var(--bad);stroke-width:2;stroke-dasharray:3 3' }));
          kids.push(svg('text', { x: ex, y: ey + 5, 'text-anchor': 'middle', style: STUB + ';fill:var(--bad)' }, '×'));
          kids.push(svg('text', { x: ex, y: ey + 17, 'text-anchor': 'middle', style: STUB + ';fill:var(--bad)' }, '+' + v));
        });
      } else {
        vals.forEach((v) => {
          const sx = n.x + 20, ex = sx + 34;
          kids.push(svg('line', { x1: sx, y1: n.y, x2: ex, y2: n.y, style: 'stroke:var(--bad);stroke-width:2;stroke-dasharray:3 3' }));
          kids.push(svg('text', { x: ex + 9, y: n.y + 4, 'text-anchor': 'middle', style: STUB + ';fill:var(--bad)' }, '×'));
          kids.push(svg('text', { x: (sx + ex) / 2, y: n.y - 6, 'text-anchor': 'middle', style: STUB + ';fill:var(--bad)' }, '+' + v));
        });
      }
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
