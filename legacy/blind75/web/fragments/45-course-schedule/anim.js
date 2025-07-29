'use strict';

// Kahn's peel on 5 courses with prereqs [course, prereq]: an edge prereq -> course.
// Graph: 0 -> 1, 0 -> 2, 1 -> 3, 2 -> 3, 3 -> 4 (a DAG, so it finishes). Indegree badges
// ride each node, the ready queue is a strip, and each taken course peels off and drops
// its dependents' indegree. States are the real Kahn run, instrumented step by step.
registerAnim('p45-kahn', (ctx) => {
  const N = 5;
  const PRE = [[1, 0], [2, 0], [3, 1], [3, 2], [4, 3]];   // [course, prereq], LeetCode order
  const EDGES = [[0, 1], [0, 2], [1, 3], [2, 3], [3, 4]]; // drawn prereq -> course
  const POS = [[100, 168], [252, 100], [252, 236], [412, 168], [560, 168]];
  const R = 28;

  const TAKE_CAP = [
    'course 0 comes off the front and is taken. taken = 1.',
    'course 1 comes off the front and is taken. taken = 2.',
    'course 2 comes off the front and is taken. taken = 3.',
    'course 3 comes off the front and is taken. taken = 4.',
    'course 4, the last ready one, is taken. taken = 5.',
  ];
  const DROP_CAP = [
    'course 0 unlocks 1 and 2. each indegree drops to 0, so both join the ready queue.',
    'course 1 feeds course 3. indeg[3] falls 2 -> 1, still blocked, so 3 keeps waiting.',
    'course 2 also feeds course 3. indeg[3] falls 1 -> 0, so course 3 is now ready.',
    'course 3 unlocks course 4. indeg[4] falls to 0, so course 4 is now ready.',
    'course 4 unlocks nothing, so the loop over adj[4] finds no dependents to decrement.',
  ];

  function buildStates() {
    const adj = Array.from({ length: N }, () => []);
    const indeg = new Array(N).fill(0);
    const status = new Array(N).fill('wait');   // wait | ready | active | done
    let queue = [];
    let taken = 0;
    const states = [];
    const snap = (o) => states.push(Object.assign({
      indeg: indeg.slice(), status: status.slice(), queue: queue.slice(),
      taken, showBadges: true, activeEdges: [], pulse: [], done: false,
    }, o));

    // intro: structure only, badges hidden
    snap({ line: 2, showBadges: false,
      caption: '5 courses. a directed edge prereq -> course means the prereq must be taken first. finishable iff the graph has no cycle.' });

    // build adjacency, indegrees still 0 on screen
    snap({ line: 5,
      caption: 'walk every [course, prereq] pair. adj records which courses each prereq unlocks, and indeg starts at 0 for all.' });
    for (const [course, prereq] of PRE) {
      adj[prereq].push(course);
      ++indeg[course];
    }
    snap({ line: 7,
      caption: 'each pair also raises the target course indegree. course 3 needs two prereqs, courses 1, 2, 4 need one, course 0 needs none.' });

    // seed the queue with every zero-indegree course
    for (let c = 0; c < N; ++c) {
      if (indeg[c] === 0) { queue.push(c); status[c] = 'ready'; }
    }
    snap({ line: 11,
      caption: 'sweep for indegree 0. only course 0 is unblocked, so it seeds the ready queue.' });

    snap({ line: 13,
      caption: 'taken counts how many courses have been cleared. it starts at 0.' });

    // peel
    while (queue.length > 0) {
      const c = queue.shift();
      status[c] = 'active';
      ++taken;
      snap({ line: 17, caption: TAKE_CAP[c] });
      status[c] = 'done';
      const edges = [];
      for (const nxt of adj[c]) {
        --indeg[nxt];
        edges.push([c, nxt]);
        if (indeg[nxt] === 0) { queue.push(nxt); status[nxt] = 'ready'; }
      }
      if (adj[c].length === 0) {
        snap({ line: 18, caption: DROP_CAP[c] });
      } else {
        snap({ line: 19, activeEdges: edges, pulse: adj[c].slice(), caption: DROP_CAP[c] });
      }
    }

    snap({ line: 14, caption: 'the ready queue is empty, so the while loop ends.' });
    snap({ line: 22, done: true,
      caption: 'taken = 5 equals num_courses. every course was reachable in dependency order, so return true.' });
    return states;
  }

  const VAL = 'font:600 18px ui-monospace,monospace';
  const BADGE = 'font:600 12px ui-monospace,monospace';
  const LBL = 'font:11px ui-monospace,monospace';
  const QV = 'font:600 16px ui-monospace,monospace';
  const CNT = 'font:700 15px ui-monospace,monospace';

  function nodeStyle(st) {
    if (st === 'done') return { stroke: 'var(--ok)', sw: 2.6, fill: 'color-mix(in srgb, var(--ok) 15%, transparent)', tcol: 'var(--ok)' };
    if (st === 'active') return { stroke: 'var(--accent)', sw: 3, fill: 'color-mix(in srgb, var(--accent) 16%, transparent)', tcol: 'var(--ink)' };
    if (st === 'ready') return { stroke: 'var(--accent)', sw: 2, fill: 'var(--panel)', tcol: 'var(--ink)' };
    return { stroke: 'var(--line)', sw: 1.5, fill: 'var(--panel)', tcol: 'var(--muted)' };
  }

  function render(s) {
    const W = 660, H = 372;
    const kids = [];

    // legend
    const leg = [['waiting', 'var(--muted)'], ['ready', 'var(--accent)'], ['taken', 'var(--ok)']];
    let lx = 12;
    leg.forEach(([t, col]) => {
      kids.push(svg('circle', { cx: lx + 7, cy: 18, r: 7, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 19, y: 22, style: LBL + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 6.6;
    });

    // taken count badge, top-right
    const cntCol = s.done ? 'var(--ok)' : 'var(--muted)';
    kids.push(svg('text', { x: W - 12, y: 22, 'text-anchor': 'end', style: CNT + ';fill:' + cntCol },
      'taken ' + s.taken + ' / ' + N));

    // edges under the nodes, directed with arrowheads
    EDGES.forEach(([f, t]) => {
      const active = s.activeEdges.some(([a, b]) => a === f && b === t);
      let col = 'var(--muted)', w = 1.6;
      if (active) { col = 'var(--accent)'; w = 3; }
      else if (s.status[f] === 'done') { col = 'var(--ok)'; w = 1.8; }
      const [x1, y1] = POS[f], [x2, y2] = POS[t];
      const dx = x2 - x1, dy = y2 - y1, len = Math.hypot(dx, dy);
      const ux = dx / len, uy = dy / len;
      const sx = x1 + ux * R, sy = y1 + uy * R;
      const tipx = x2 - ux * R, tipy = y2 - uy * R;         // arrowhead tip at target boundary
      const backx = tipx - ux * 11, backy = tipy - uy * 11; // base of the arrowhead
      const px = -uy, py = ux;                              // perpendicular unit
      kids.push(svg('line', { x1: sx, y1: sy, x2: backx, y2: backy, style: 'stroke:' + col + ';stroke-width:' + w }));
      kids.push(svg('polygon', {
        points: tipx + ',' + tipy + ' ' + (backx + px * 5.5) + ',' + (backy + py * 5.5) + ' ' + (backx - px * 5.5) + ',' + (backy - py * 5.5),
        style: 'fill:' + col,
      }));
    });

    // nodes with value + indegree badge
    POS.forEach(([x, y], i) => {
      const st = s.status[i];
      const ns = nodeStyle(st);
      kids.push(svg('circle', { cx: x, cy: y, r: R, style: 'fill:' + ns.fill + ';stroke:' + ns.stroke + ';stroke-width:' + ns.sw }));
      kids.push(svg('text', { x, y, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + ns.tcol }, i));
      if (st === 'active') {
        kids.push(svg('text', { x, y: y + R + 15, 'text-anchor': 'middle', style: LBL + ';fill:var(--accent)' }, 'taking'));
      }
      if (s.showBadges) {
        const val = s.indeg[i];
        let bcol = 'var(--muted)';
        if (st === 'done') bcol = 'var(--ok)';
        else if (val === 0) bcol = 'var(--accent)';
        const pulsed = s.pulse.includes(i);
        const bx = x + 21, by = y - 21;
        kids.push(svg('circle', { cx: bx, cy: by, r: 11,
          style: 'fill:var(--panel);stroke:' + bcol + ';stroke-width:' + (pulsed ? 2.6 : 1.4) }));
        kids.push(svg('text', { x: bx, y: by, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: BADGE + ';fill:' + bcol }, val));
      }
    });

    // indegree badge legend hint (once, small)
    kids.push(svg('text', { x: W - 12, y: 40, 'text-anchor': 'end', style: LBL + ';fill:var(--muted)' }, 'badge = indegree'));

    // ready queue strip
    const QY = 312, QBW = 42, QBH = 38, QGAP = 10, QX0 = 108;
    kids.push(svg('text', { x: 12, y: QY + QBH / 2 + 5, style: LBL + ';fill:var(--muted)' }, 'ready'));
    if (s.queue.length === 0) {
      kids.push(svg('text', { x: QX0, y: QY + QBH / 2 + 5, style: QV + ';fill:var(--muted)' }, '(empty)'));
    } else {
      s.queue.forEach((c, k) => {
        const bx = QX0 + k * (QBW + QGAP);
        const front = k === 0;
        kids.push(svg('rect', { x: bx, y: QY, width: QBW, height: QBH, rx: 7,
          style: 'fill:var(--panel);stroke:var(--accent);stroke-width:' + (front ? 2.4 : 1.6) }));
        kids.push(svg('text', { x: bx + QBW / 2, y: QY + QBH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: QV + ';fill:var(--accent)' }, c));
        if (front) {
          kids.push(svg('text', { x: bx + QBW / 2, y: QY + QBH + 15, 'text-anchor': 'middle', style: LBL + ';fill:var(--muted)' }, 'front'));
        }
      });
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
