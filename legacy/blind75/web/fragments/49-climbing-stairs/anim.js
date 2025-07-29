'use strict';

// Rolling-pair climb for a staircase of 6 steps. Steps 0..6 rise to the right, each showing
// its ways count once known. On every relaxation the two source steps (i-1 = cur, i-2 = prev)
// are outlined and the fresh count lands on step i as `next`. Then prev/cur climb one step.
// That climbing window is the lesson: no table, just two variables sliding up the stairs.
registerAnim('p49-stairs', (ctx) => {
  const N = 6;
  const WAYS = [1, 1, 2, 3, 5, 8, 13];   // ways(0..6), the whole point

  const W = 660, H = 348;
  const BW = 72, BH = 34, STEP_DX = 84, RISE = 38, X0 = 34, YBASE = 262;
  const stepX = (i) => X0 + i * STEP_DX;
  const midX = (i) => stepX(i) + BW / 2;
  const topY = (i) => YBASE - i * RISE;
  const botY = (i) => topY(i) + BH;

  const okTint = 'color-mix(in srgb, var(--ok) 15%, transparent)';
  const warnTint = 'color-mix(in srgb, var(--warn) 16%, transparent)';
  const accTint = 'color-mix(in srgb, var(--accent) 14%, transparent)';

  const LBL = 'font:11px ui-monospace,monospace';
  const IDXF = 'font:italic 11px ui-monospace,monospace';
  const VAL = 'font:600 19px ui-monospace,monospace';
  const PTR = 'font:700 11px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';

  // run the algorithm, one snapshot per executed line
  function buildStates() {
    const states = [];
    states.push({ line: 3, phase: 'seed', prevStep: 0, curStep: null, nextStep: null, filled: 0, i: null,
      caption: 'seed the base case. standing at the ground, step 0, is one way to be here, so prev = 1.' });
    states.push({ line: 4, phase: 'seed', prevStep: 0, curStep: 1, nextStep: null, filled: 1, i: null,
      caption: 'a single step reaches step 1, so cur = 1. these two seeds are the whole base case.' });
    for (let i = 2; i <= N; ++i) {
      const a = WAYS[i - 1], b = WAYS[i - 2], c = WAYS[i];
      const sumCap = i === 2
        ? 'step 2 is reached from step 1 with a 1-step or step 0 with a 2-step, so next = 1 + 1 = 2.'
        : 'step ' + i + ' = step ' + (i - 1) + ' + step ' + (i - 2) + ' = ' + a + ' + ' + b + ' = ' + c + '.';
      states.push({ line: 6, phase: 'sum', prevStep: i - 2, curStep: i - 1, nextStep: i, filled: i, i,
        caption: sumCap });
      states.push({ line: 7, phase: 'slideP', prevStep: i - 1, curStep: i - 1, nextStep: i, filled: i, i,
        caption: 'prev = cur, prev climbs to step ' + (i - 1) + '.' });
      states.push({ line: 8, phase: 'slideC', prevStep: i - 1, curStep: i, nextStep: null, filled: i, i,
        caption: 'cur = next, cur climbs to step ' + i + '. the window sits one step higher.' });
    }
    states.push({ line: 5, phase: 'exit', prevStep: N - 1, curStep: N, nextStep: null, filled: N, i: N + 1,
      caption: 'i reaches ' + (N + 1) + ', so i <= n is false and the loop stops.' });
    states.push({ line: 10, phase: 'return', prevStep: N - 1, curStep: N, nextStep: null, filled: N, i: null, answer: N,
      caption: 'return cur = ' + WAYS[N] + '. ' + WAYS[N] + ' distinct ways to climb a staircase of ' + N + ' steps.' });
    return states;
  }

  function render(s) {
    const kids = [];

    // legend: the three rolling pointers
    const leg = [['prev · i-2', 'var(--ok)'], ['cur · i-1', 'var(--accent)'], ['next · i', 'var(--warn)']];
    let lx = 14;
    leg.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 9, width: 13, height: 13, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 18, y: 20, style: LBL + ';fill:var(--muted)' }, t));
      lx += 18 + t.length * 7 + 20;
    });

    // steps, rising to the right. value inside the box, step index above it.
    for (let i = 0; i <= N; ++i) {
      const isNext = i === s.nextStep;
      const isCur = s.phase !== 'return' && i === s.curStep;
      const isPrev = s.phase !== 'return' && i === s.prevStep;
      const isAnswer = s.phase === 'return' && i === s.answer;
      const isSrc = s.phase === 'sum' && (isCur || isPrev);
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--ink)', sw = 1;
      if (isAnswer) { stroke = 'var(--ok)'; fill = okTint; tcol = 'var(--ok)'; sw = 2.6; }
      else if (isNext) { stroke = 'var(--warn)'; fill = warnTint; tcol = 'var(--warn)'; sw = 2.6; }
      else if (isCur) { stroke = 'var(--accent)'; fill = isSrc ? accTint : 'var(--panel)'; sw = 2.2; }
      else if (isPrev) { stroke = 'var(--ok)'; fill = isSrc ? okTint : 'var(--panel)'; sw = 2.2; }
      kids.push(svg('rect', { x: stepX(i), y: topY(i), width: BW, height: BH, rx: 7,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: midX(i), y: topY(i) - 7, 'text-anchor': 'middle', style: IDXF + ';fill:var(--muted)' }, 'step ' + i));
      if (i <= s.filled) {
        kids.push(svg('text', { x: midX(i), y: topY(i) + BH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: VAL + ';fill:' + tcol }, WAYS[i]));
      }
    }

    // prev / cur / next pointer arrows under the pointed steps
    const drawPtr = (idx, label, col, off) => {
      if (idx == null) return;
      const px = midX(idx) + off, by = botY(idx);
      kids.push(svg('polygon', { points: px + ',' + (by + 4) + ' ' + (px - 5) + ',' + (by + 12) + ' ' + (px + 5) + ',' + (by + 12), style: 'fill:' + col }));
      kids.push(svg('line', { x1: px, y1: by + 12, x2: px, y2: by + 22, style: 'stroke:' + col + ';stroke-width:1.6' }));
      kids.push(svg('text', { x: px, y: by + 34, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, label));
    };
    if (s.phase !== 'return') {
      const split = s.prevStep === s.curStep;      // both land on the same step during prev = cur
      drawPtr(s.prevStep, 'prev', 'var(--ok)', split ? -16 : 0);
      drawPtr(s.curStep, 'cur', 'var(--accent)', split ? 16 : 0);
      drawPtr(s.nextStep, 'next', 'var(--warn)', 0);
    } else {
      kids.push(svg('text', { x: midX(N), y: botY(N) + 20, 'text-anchor': 'middle', style: PTR + ';fill:var(--ok)' }, 'answer'));
    }

    // running formula / conclusion along the bottom
    let form = '', fcol = 'var(--muted)';
    if (s.phase === 'seed') form = 'base case: step 0 and step 1 each have exactly one way';
    else if (s.phase === 'exit') form = 'i = ' + s.i + ' > ' + N + ', the loop stops';
    else if (s.phase === 'return') { form = 'ways(' + N + ') = ' + WAYS[N]; fcol = 'var(--ok)'; }
    else { const i = s.i; form = 'ways(' + i + ') = ways(' + (i - 1) + ') + ways(' + (i - 2) + ') = ' + WAYS[i - 1] + ' + ' + WAYS[i - 2] + ' = ' + WAYS[i]; }
    kids.push(svg('text', { x: W / 2, y: H - 14, 'text-anchor': 'middle', style: FORM + ';fill:' + fcol }, form));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});
