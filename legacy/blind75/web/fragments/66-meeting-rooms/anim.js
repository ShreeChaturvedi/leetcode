'use strict';

// Meeting Rooms: can one person attend every meeting? Sort by start, then any meeting that
// begins before its predecessor ends is an unavoidable overlap. Bars share one timeline;
// the accent bar is under test, the ok bar is its predecessor, the bad pair is the overlap.
registerAnim('p66-rooms', (ctx) => {
  const W = 680, H = 218;
  const PLOT_L = 44, PLOT_R = 648, PLOT_W = PLOT_R - PLOT_L;
  const TMAX = 30;                       // fixed scale so toggling inputs never rescales the axis
  const TICK = 5;
  const LANE_TOP = 40, LANE_STEP = 46, BAR_H = 28;
  const AXIS_Y = 184;
  const X = (t) => PLOT_L + (t / TMAX) * PLOT_W;
  const laneY = (r) => LANE_TOP + r * LANE_STEP;
  const fmt = (m) => '[' + m.s + ',' + m.e + ']';

  const INPUTS = {
    clean:    { label: 'clean calendar', order: [[5, 10], [15, 20], [0, 5]] },
    conflict: { label: 'conflict',       order: [[5, 10], [0, 30], [15, 20]] },
  };

  // run the real algorithm on one input, one snapshot per executed line
  function makeRun(which) {
    const src = INPUTS[which];
    const states = [];
    let meetings = src.order.map(([s, e]) => ({ s, e }));
    const snap = (o) => states.push(Object.assign(
      { meetings: meetings.map(m => ({ s: m.s, e: m.e })), cur: null, prev: null, kept: [], bad: [] }, o));

    snap({ line: 2, phase: 'input',
      caption: src.label + ': ' + meetings.length + ' meetings in arbitrary order. can one person attend all of them?' });

    snap({ line: 3, phase: 'sort',
      caption: 'sort by start time so the only pairs that can overlap are neighbors.' });
    meetings = meetings.slice().sort((a, b) => a.s - b.s || a.e - b.e);
    snap({ line: 3, phase: 'sorted',
      caption: 'sorted by start. now walk each meeting against the one before it.' });

    const kept = [];
    for (let i = 1; i < meetings.length; ++i) {
      snap({ line: 4, phase: 'iter', cur: i, prev: i - 1, kept: kept.slice(),
        caption: 'i = ' + i + ': test ' + fmt(meetings[i]) + ' against its predecessor ' + fmt(meetings[i - 1]) + '.' });
      const startI = meetings[i].s, endPrev = meetings[i - 1].e;
      snap({ line: 6, phase: 'cmp', cur: i, prev: i - 1, kept: kept.slice(),
        caption: 'does it start (' + startI + ') before the previous one ends (' + endPrev + ')?' });
      if (startI < endPrev) {
        snap({ line: 7, phase: 'conflict', cur: i, prev: i - 1, kept: kept.slice(), bad: [i - 1, i],
          caption: startI + ' < ' + endPrev + '. the meetings overlap, no single person fits both. return false.' });
        return states;
      }
      kept.push(i - 1);
      snap({ line: 4, phase: 'clear', cur: i, prev: i - 1, kept: kept.slice(),
        caption: startI + ' >= ' + endPrev + (startI === endPrev ? ', back to back is fine.' : ', a clean gap.') + ' keep scanning.' });
    }
    snap({ line: 10, phase: 'done', kept: meetings.map((_, i) => i),
      caption: 'every neighbor clears. one person can attend all of them. return true.' });
    return states;
  }

  const ACTIVE = { iter: 1, cmp: 1, conflict: 1, clear: 1 };

  function render(s) {
    const kids = [];
    const active = ACTIVE[s.phase] === 1;

    // legend
    let lx = PLOT_L;
    [['under test', 'var(--accent)'], ['cleared', 'var(--ok)'], ['overlap', 'var(--bad)']].forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 14, height: 9, rx: 2,
        style: 'fill:' + col + ';fill-opacity:0.25;stroke:' + col + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: lx + 20, y: 16, style: 'font:11px ui-monospace,monospace;fill:var(--muted)' }, txt));
      lx += 120;
    });

    // timeline axis with ticks + faint gridlines up through the lanes
    kids.push(svg('line', { x1: PLOT_L, y1: AXIS_Y, x2: PLOT_R, y2: AXIS_Y, style: 'stroke:var(--line);stroke-width:1.5' }));
    for (let t = 0; t <= TMAX; t += TICK) {
      const x = X(t);
      kids.push(svg('line', { x1: x, y1: LANE_TOP - 6, x2: x, y2: AXIS_Y,
        style: 'stroke:var(--line);stroke-width:1;stroke-opacity:0.45' }));
      kids.push(svg('line', { x1: x, y1: AXIS_Y - 4, x2: x, y2: AXIS_Y + 4, style: 'stroke:var(--muted);stroke-width:1' }));
      kids.push(svg('text', { x: x, y: AXIS_Y + 18, 'text-anchor': 'middle',
        style: 'font:12px ui-monospace,monospace;fill:var(--muted)' }, t));
    }

    // overlap shading (conflict only): band from cur.start to prev.end across the two lanes
    if (s.phase === 'conflict') {
      const x1 = X(s.meetings[s.cur].s), x2 = X(s.meetings[s.prev].e);
      const yTop = laneY(Math.min(s.prev, s.cur));
      const yBot = laneY(Math.max(s.prev, s.cur)) + BAR_H;
      kids.push(svg('rect', { x: x1, y: yTop, width: Math.max(2, x2 - x1), height: yBot - yTop, rx: 2,
        style: 'fill:var(--bad);fill-opacity:0.16' }));
    }

    // predecessor-end marker: the boundary the current start is measured against
    if (s.prev != null && (s.phase === 'cmp' || s.phase === 'conflict' || s.phase === 'clear')) {
      const pe = s.meetings[s.prev].e, x = X(pe);
      const mc = s.phase === 'conflict' ? 'var(--bad)' : 'var(--ok)';
      kids.push(svg('line', { x1: x, y1: LANE_TOP - 6, x2: x, y2: AXIS_Y,
        style: 'stroke:' + mc + ';stroke-width:1.5;stroke-dasharray:4 3' }));
      kids.push(svg('text', { x: x, y: LANE_TOP - 12, 'text-anchor': 'middle',
        style: 'font:11px ui-monospace,monospace;fill:' + mc }, 'prev ends ' + pe));
    }

    // meeting bars, one lane each
    s.meetings.forEach((m, i) => {
      const y = laneY(i), bx = X(m.s), bw = Math.max(3, X(m.e) - X(m.s));
      let col = 'var(--muted)';
      if (s.bad.includes(i)) col = 'var(--bad)';
      else if (active && s.cur === i) col = 'var(--accent)';
      else if (active && s.prev === i) col = 'var(--ok)';
      else if (s.kept.includes(i)) col = 'var(--ok)';
      kids.push(svg('rect', { x: bx, y: y, width: bw, height: BAR_H, rx: 5,
        style: 'fill:' + col + ';fill-opacity:0.2;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: bx + bw / 2, y: y + BAR_H / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: 'font:600 16px ui-monospace,monospace;fill:var(--ink)' }, fmt(m)));
      if (active && s.cur === i) {
        kids.push(svg('text', { x: bx, y: y - 6, style: 'font:700 11px ui-monospace,monospace;fill:' + col }, 'cur (i)'));
      } else if (active && s.prev === i) {
        kids.push(svg('text', { x: bx, y: y - 6, style: 'font:700 11px ui-monospace,monospace;fill:' + col }, 'prev (i-1)'));
      }
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play-with-it: swap between the clean calendar and the conflicting one
  const btns = {};
  const setActive = (which) => {
    Object.entries(btns).forEach(([k, b]) => {
      const on = k === which;
      b.style.borderColor = on ? 'var(--accent)' : '';
      b.style.color = on ? 'var(--accent)' : '';
    });
  };
  const mkBtn = (which, text) => {
    const b = h('button', { class: 'mini', type: 'button' }, text);
    b.addEventListener('click', () => { ctx.reset(makeRun(which)); setActive(which); });
    btns[which] = b;
    return b;
  };
  const controls = h('div', { style: 'display:flex;align-items:center;gap:8px' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'input:'),
    mkBtn('clean', 'clean'), mkBtn('conflict', 'conflict'));
  setActive('clean');

  return { states: makeRun('clean'), render, controls };
});
