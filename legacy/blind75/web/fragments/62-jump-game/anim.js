'use strict';

// Greedy furthest-reach on two inputs, back to back: [2,3,1,1,4] reaches the end, then
// [3,2,1,0,4] fails. reach is drawn as a shaded prefix of standable cells that extends on each
// jump. When an index i lands past the shaded prefix, it flashes --bad: that gap is the lesson.
registerAnim('p62-reach', (ctx) => {
  const W = 480, H = 232;
  const CW = 66, CH = 52, GAP = 8, X0 = 48, CT = 94;   // cell width/height/gap, left origin, cell top
  const cellX = (i) => X0 + i * (CW + GAP);
  const cx = (i) => cellX(i) + CW / 2;

  const okTint = 'color-mix(in srgb, var(--ok) 16%, transparent)';
  const badTint = 'color-mix(in srgb, var(--bad) 16%, transparent)';

  const LBL = 'font:11px ui-monospace,monospace';
  const IDXF = 'font:italic 12px ui-monospace,monospace';
  const VAL = 'font:600 20px ui-monospace,monospace';
  const PTR = 'font:700 12px ui-monospace,monospace';
  const STAT = 'font:600 14px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';

  // run the real greedy pass on one input, one snapshot per executed line
  function runStates(nums, run) {
    const out = [];
    const last = nums.length - 1;
    let reach = 0;
    const push = (o) => out.push(Object.assign(
      { nums, run, last, reach, i: null, phase: 'init', ok: null, span: null, prev: null, result: null }, o));

    push({ line: 3, phase: 'init',
      caption: run === 'A'
        ? 'input [' + nums.join(', ') + ']. reach starts at 0, index 0 is the only cell you can stand on.'
        : 'second input [' + nums.join(', ') + '], note the 0 at index 3. reach resets to 0.' });

    for (let i = 0; i < nums.length; ++i) {
      const okCheck = i <= reach;
      push({ i, line: 5, phase: 'check', ok: okCheck,
        caption: okCheck
          ? 'i = ' + i + ': is ' + i + ' past reach ' + reach + '? no, so index ' + i + ' is standable.'
          : 'i = ' + i + ': is ' + i + ' past reach ' + reach + '? yes, index ' + i + ' is stranded.' });
      if (!okCheck) {
        push({ i, line: 6, phase: 'stranded', ok: false, result: false,
          caption: 'return false. reach stalled at ' + reach + ', so the last index ' + last + ' can never be landed on.' });
        return out;
      }
      const span = i + nums[i];
      const prev = reach;
      reach = Math.max(reach, span);
      let tail;
      if (nums[i] === 0) tail = ' nums[' + i + '] is 0, the frontier cannot move.';
      else if (reach > prev) tail = ' the frontier now covers index ' + Math.min(reach, last) + (reach > last ? ' and past the end' : '') + '.';
      else tail = ' no gain, ' + prev + ' already reaches further.';
      push({ i, line: 8, phase: 'extend', ok: true, span, prev,
        caption: 'extend: reach = max(' + prev + ', ' + i + '+' + nums[i] + '=' + span + ') = ' + reach + '.' + tail });
    }
    push({ line: 10, phase: 'done', result: true,
      caption: 'the loop finished, i never outran reach. return true, the last index is reachable.' });
    return out;
  }

  const states = runStates([2, 3, 1, 1, 4], 'A').concat(runStates([3, 2, 1, 0, 4], 'B'));

  function render(s) {
    const nums = s.nums, n = nums.length, last = s.last;
    const bad = s.phase === 'stranded' || (s.phase === 'check' && !s.ok);
    const kids = [];

    // legend
    const leg = [['reachable', 'var(--ok)'], ['current i', 'var(--accent)'], ['stranded', 'var(--bad)']];
    let lx = 12;
    leg.forEach(([t, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 12, height: 12, rx: 3, style: 'fill:none;stroke:' + col + ';stroke-width:2' }));
      kids.push(svg('text', { x: lx + 17, y: 18, style: LBL + ';fill:var(--muted)' }, t));
      lx += 17 + t.length * 6.6 + 20;
    });

    // reach value (left) and which input is running (right)
    const rcol = bad ? 'var(--bad)' : s.reach >= last ? 'var(--ok)' : 'var(--accent)';
    kids.push(svg('text', { x: 12, y: 46, style: STAT + ';fill:' + rcol },
      'reach = ' + s.reach + (s.reach >= last ? '  (>= last index ' + last + ')' : '')));
    kids.push(svg('text', { x: W - 12, y: 46, 'text-anchor': 'end', style: STAT + ';fill:var(--muted)' },
      'nums = [' + nums.join(',') + ']'));

    // cells: shaded prefix = every index within reach, current index outlined
    for (let i = 0; i < n; ++i) {
      const within = i <= s.reach;
      const isStranded = bad && i === s.i;
      const isCur = (s.phase === 'check' || s.phase === 'extend') && i === s.i && !isStranded;
      let stroke = 'var(--line)', sw = 1, fill = within ? okTint : 'var(--panel)';
      if (s.phase === 'done' && within) { stroke = 'var(--ok)'; sw = 1.6; }
      if (isCur) { stroke = 'var(--accent)'; sw = 2.4; }
      if (isStranded) { stroke = 'var(--bad)'; sw = 2.6; fill = badTint; }
      kids.push(svg('rect', { x: cellX(i), y: CT, width: CW, height: CH, rx: 8,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: cx(i), y: CT + CH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: VAL + ';fill:var(--ink)' }, nums[i]));
      kids.push(svg('text', { x: cx(i), y: CT + CH + 16, 'text-anchor': 'middle', style: IDXF + ';fill:var(--muted)' }, i));
    }

    // frontier marker at the right edge of the furthest standable cell
    const fx = cellX(Math.min(s.reach, last)) + CW + 3;
    const fcol = bad ? 'var(--bad)' : 'var(--ok)';
    kids.push(svg('line', { x1: fx, y1: CT - 6, x2: fx, y2: CT + CH + 6, style: 'stroke:' + fcol + ';stroke-width:2.5;stroke-dasharray:4 3' }));
    kids.push(svg('text', { x: fx + 4, y: CT - 9, style: PTR + ';fill:' + fcol }, 'reach'));

    // jump arc while extending: how far index i throws you
    if (s.phase === 'extend') {
      if (s.span === s.i) {
        kids.push(svg('text', { x: cx(s.i), y: CT - 14, 'text-anchor': 'middle', style: PTR + ';fill:var(--warn)' }, '+0'));
      } else {
        const x1 = cx(s.i), x2 = cx(Math.min(s.span, last)), midx = (x1 + x2) / 2, apex = 46;
        kids.push(svg('path', { d: 'M ' + x1 + ' ' + (CT - 6) + ' Q ' + midx + ' ' + apex + ' ' + x2 + ' ' + (CT - 6),
          style: 'fill:none;stroke:var(--accent);stroke-width:2' }));
        kids.push(svg('polygon', { points: x2 + ',' + (CT - 2) + ' ' + (x2 - 4) + ',' + (CT - 9) + ' ' + (x2 + 4) + ',' + (CT - 9), style: 'fill:var(--accent)' }));
        kids.push(svg('text', { x: midx, y: apex - 3, 'text-anchor': 'middle', style: PTR + ';fill:var(--accent)' }, '+' + nums[s.i]));
      }
    }

    // i pointer below the index labels
    if (s.i != null) {
      const px = cx(s.i), col = bad ? 'var(--bad)' : 'var(--accent)', py = CT + CH + 26;
      kids.push(svg('polygon', { points: px + ',' + py + ' ' + (px - 5) + ',' + (py + 8) + ' ' + (px + 5) + ',' + (py + 8), style: 'fill:' + col }));
      kids.push(svg('line', { x1: px, y1: py + 8, x2: px, y2: py + 16, style: 'stroke:' + col + ';stroke-width:1.6' }));
      kids.push(svg('text', { x: px, y: py + 28, 'text-anchor': 'middle', style: PTR + ';fill:' + col }, 'i'));
    }

    // bottom line: the comparison or the verdict
    let f = '', fc = 'var(--muted)';
    if (s.phase === 'init') f = 'reach starts at 0, only index 0 is standable';
    else if (s.phase === 'check') { f = 'is i=' + s.i + ' > reach=' + s.reach + ' ?  ' + (s.ok ? 'no' : 'yes'); fc = s.ok ? 'var(--muted)' : 'var(--bad)'; }
    else if (s.phase === 'extend') f = 'reach = max(' + s.prev + ', ' + s.i + '+' + nums[s.i] + ') = ' + s.reach;
    else if (s.phase === 'stranded') { f = 'index ' + s.i + ' > reach ' + s.reach + '  ->  return false'; fc = 'var(--bad)'; }
    else if (s.phase === 'done') { f = 'reach ' + s.reach + ' >= last index ' + last + '  ->  return true'; fc = 'var(--ok)'; }
    kids.push(svg('text', { x: W / 2, y: H - 10, 'text-anchor': 'middle', style: FORM + ';fill:' + fc }, f));

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});
