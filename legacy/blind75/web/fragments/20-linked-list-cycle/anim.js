'use strict';

// Floyd on 3 -> 2 -> 0 -> -4 -> 5, whose tail (5) links back to node 0, drawn as a loop
// arcing over the row. slow (+1) and fast (+2) walk until fast laps slow and they collide,
// the meeting node flashing red. Toggle to an acyclic list to see the guard stop fast at null.
registerAnim('p20-floyd', (ctx) => {
  const VALS = [3, 2, 0, -4, 5];
  const CX = [96, 216, 336, 456, 576];     // node center x by index (pitch 120)
  const NW = 64, NH = 42, NY = 72;         // node box width / height / top
  const MID = NY + NH / 2;                 // link + value vertical center = 93
  const BOT = NY + NH;                     // node bottom = 114
  const PEAK = 24, NULLX = 650;            // cycle-arc apex y, null token center x

  const LBL = 'font:10px ui-monospace,monospace';
  const VAL = 'font:600 17px ui-monospace,monospace;fill:var(--ink)';
  const VALM = 'font:600 17px ui-monospace,monospace;fill:var(--bad)';
  const NUL = 'font:italic 12px ui-monospace,monospace;fill:var(--muted)';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const OFF = { slow: -14, fast: 14 };     // lanes so coincident arrows stay apart

  // node's next index: number = node, 'N' = null. tail (index 4) loops back to node 2 mid-list.
  const NEXT = { cycle: [1, 2, 3, 4, 2], acyclic: [1, 2, 3, 4, 'N'] };
  const nm = (i) => 'node ' + VALS[i];

  // run the real algorithm, one snapshot per line of the displayed floyd snippet
  function buildStates(mode) {
    const nx = NEXT[mode];
    const states = [];
    let slow = 0, fast = 0, iter = 0;
    const push = (o) => states.push(Object.assign({ mode, slow, fast, met: false }, o));

    push({ fast: undefined, line: 4, caption: 'slow starts at the head, ' + nm(0) + '.' });
    push({ line: 5, caption: 'fast starts at the head too. both sit on ' + nm(0) + '.' });

    while (true) {
      ++iter;
      if (nx[fast] === 'N') {                         // guard fails: fast->next is null
        push({ line: 6, caption: 'fast->next is null, the tail has no successor. the guard stops here before dereferencing null.' });
        push({ line: 13, caption: 'fast ran off the end without meeting slow, so there is no cycle. return false.' });
        break;
      }
      push({ line: 6, caption: fast === 4
        ? nm(4) + "'s next wraps back to " + nm(2) + ', so the guard holds. both pointers are inside the cycle now.'
        : 'fast and fast->next are non-null, so run the loop body.' });

      const oldFast = fast;
      slow = nx[slow];                                // line 7: slow += 1
      push({ line: 7, caption: slow === fast
        ? 'slow steps to ' + nm(slow) + ', where fast currently sits. fast has not moved yet this round.'
        : 'slow takes one step to ' + nm(slow) + '.' });

      fast = nx[nx[fast]];                            // line 8: fast += 2
      push({ line: 8, caption: oldFast === 4
        ? 'fast takes two steps, wrapping through the cycle to ' + nm(fast) + '. it gains one node on slow every loop.'
        : 'fast takes two steps to ' + nm(fast) + '.' });

      if (slow === fast) {                            // line 9: collision
        push({ line: 9, met: true, caption: 'slow == fast, both on ' + nm(slow) + '. the shrinking gap hit zero, so they collide.' });
        push({ line: 10, met: true, caption: 'two pointers landing on one node can only happen inside a cycle. return true.' });
        break;
      }
      push({ line: 9, caption: iter === 1
        ? 'slow on ' + nm(slow) + ', fast on ' + nm(fast) + '. compare the node pointers, not the values. different, keep going.'
        : 'slow on ' + nm(slow) + ', fast on ' + nm(fast) + '. different nodes, keep going.' });
    }
    return states;
  }

  function render(s) {
    const W = 700, H = 200;
    const kids = [];

    // legend: pointer color key
    let lx = 14;
    [['slow', 'var(--ok)'], ['fast', 'var(--accent)']].forEach(([txt, col]) => {
      kids.push(svg('line', { x1: lx, y1: 18, x2: lx + 16, y2: 18, style: 'stroke:' + col + ';stroke-width:3' }));
      kids.push(svg('text', { x: lx + 22, y: 22, style: LBL + ';fill:var(--muted)' }, txt));
      lx += 74;
    });

    // forward next links between adjacent nodes, at the vertical middle in the gaps
    for (let i = 0; i < VALS.length - 1; ++i) {
      const sx = CX[i] + NW / 2, ex = CX[i + 1] - NW / 2;
      kids.push(svg('line', { x1: sx, y1: MID, x2: ex - 8, y2: MID, style: 'stroke:var(--muted);stroke-width:1.5' }));
      kids.push(svg('polygon', { points: (ex - 8) + ',' + (MID - 4) + ' ' + ex + ',' + MID + ' ' + (ex - 8) + ',' + (MID + 4), style: 'fill:var(--muted)' }));
    }

    if (s.mode === 'cycle') {
      // back edge: tail (node 4) arcs over the row and re-enters node 2 mid-list, the cycle
      const x4 = CX[4], x2 = CX[2];
      const d = 'M ' + x4 + ' ' + NY + ' C ' + x4 + ' ' + PEAK + ', ' + x2 + ' ' + PEAK + ', ' + x2 + ' ' + NY;
      kids.push(svg('path', { d: d, style: 'fill:none;stroke:var(--ink);stroke-width:2' }));
      kids.push(svg('polygon', { points: x2 + ',' + NY + ' ' + (x2 - 5) + ',' + (NY - 8) + ' ' + (x2 + 5) + ',' + (NY - 8), style: 'fill:var(--ink)' }));
      kids.push(svg('text', { x: (x2 + x4) / 2, y: PEAK - 6, 'text-anchor': 'middle', style: LBL + ';fill:var(--muted)' }, 'cycle: tail links back'));
    } else {
      // tail -> null token on the right
      const sx = CX[4] + NW / 2, ex = NULLX - 20;
      kids.push(svg('line', { x1: sx, y1: MID, x2: ex - 8, y2: MID, style: 'stroke:var(--muted);stroke-width:1.5' }));
      kids.push(svg('polygon', { points: (ex - 8) + ',' + (MID - 4) + ' ' + ex + ',' + MID + ' ' + (ex - 8) + ',' + (MID + 4), style: 'fill:var(--muted)' }));
      kids.push(svg('rect', { x: NULLX - 20, y: NY + 4, width: 40, height: NH - 8, rx: 6, style: 'fill:none;stroke:var(--line);stroke-width:1;stroke-dasharray:3 3' }));
      kids.push(svg('text', { x: NULLX, y: MID, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: NUL }, 'null'));
    }

    // nodes
    VALS.forEach((v, i) => {
      const isMeet = s.met && s.slow === i;
      kids.push(svg('rect', { x: CX[i] - NW / 2, y: NY, width: NW, height: NH, rx: 7,
        style: 'fill:var(--panel);stroke:' + (isMeet ? 'var(--bad)' : 'var(--line)') + ';stroke-width:' + (isMeet ? 2.5 : 1) }));
      kids.push(svg('text', { x: CX[i], y: MID, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: isMeet ? VALM : VAL }, v));
    });

    // meeting flag above the collision node
    if (s.met && typeof s.slow === 'number') {
      kids.push(svg('text', { x: CX[s.slow], y: NY - 14, 'text-anchor': 'middle', style: 'font:700 11px ui-monospace,monospace;fill:var(--bad)' }, 'they meet'));
    }

    // slow / fast pointer arrows under the nodes, pointing up
    const drawPtr = (label, idx, col, laneBot, labelY) => {
      if (idx === undefined || idx === null) return;
      const px = CX[idx] + OFF[label];
      kids.push(svg('polygon', { points: px + ',' + BOT + ' ' + (px - 5) + ',' + (BOT + 8) + ' ' + (px + 5) + ',' + (BOT + 8), style: 'fill:' + col }));
      kids.push(svg('line', { x1: px, y1: BOT + 8, x2: px, y2: laneBot, style: 'stroke:' + col + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: px, y: labelY, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, label));
    };
    drawPtr('slow', s.slow, 'var(--ok)', 142, 154);
    drawPtr('fast', s.fast, 'var(--accent)', 164, 176);

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // let the viewer flip between a cyclic and an acyclic list
  let mode = 'cycle';
  const toggle = h('button', { class: 'mini', type: 'button' }, 'list: cyclic');
  toggle.addEventListener('click', () => {
    mode = mode === 'cycle' ? 'acyclic' : 'cycle';
    toggle.textContent = 'list: ' + mode;
    ctx.reset(buildStates(mode));
  });
  const controls = h('span', { style: 'display:inline-flex;gap:6px;align-items:center' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'toggle:'), toggle);

  return { states: buildStates('cycle'), render, controls };
});
